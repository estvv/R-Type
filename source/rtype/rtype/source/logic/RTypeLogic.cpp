/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeLogic.cpp
*/

#include "logic/RTypeLogic.hpp"

namespace rtype::logic
{
    auto findEntityByNetworkID(engine::ecs::Registry &registry, uint32_t targetNetID) -> engine::ecs::Entity
    {
        auto &netIds = registry.getComponents<game::components::NetworkID>();

        for (std::size_t i = 0; i < netIds.size(); i++) {
            if (netIds[i] && netIds[i]->getID() == targetNetID) {
                return engine::ecs::Entity(i);
            }
        }
        throw std::runtime_error("Entity not found for NetworkID: " + std::to_string(targetNetID));
    }

    auto onMoveClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto &netIds = registry.getComponents<game::components::NetworkID>();
            auto &controllables = registry.getComponents<rtype::components::Controllable>();
            auto &speeds = registry.getComponents<rtype::components::Speed>();
            auto &positions = registry.getComponents<engine::components::Position>();

            for (auto &&[i, netId, ctrl, pos] : engine::ecs::Zipper(netIds, controllables, positions)) {
                if (netId.getID() == event.getNetworkId()) {

                    float speed = 0.0F;
                    if (registry.entityHasComponent<rtype::components::Speed>(speeds, i)) {
                        speed = speeds[i]->getSpeed();
                    }

                    float targetVx = 0;
                    float targetVy = 0;

                    switch (event.getAction()) {
                        case rtype::enums::GameAction::MOVE_UP:
                            targetVy = -speed;
                            break;
                        case rtype::enums::GameAction::MOVE_DOWN:
                            targetVy = speed;
                            break;
                        case rtype::enums::GameAction::MOVE_LEFT:
                            targetVx = -speed;
                            break;
                        case rtype::enums::GameAction::MOVE_RIGHT:
                            targetVx = speed;
                            break;
                        case rtype::enums::GameAction::IDLE:
                            targetVx = 0;
                            targetVy = 0;
                            break;
                        default:
                            break;
                    }

                    if (targetVx != 0 || targetVy != 0) {
                        float dx = targetVx * event.getDt();
                        float dy = targetVy * event.getDt();

                        pos.setX(static_cast<int16_t>(static_cast<float>(pos.getX()) + dx));
                        pos.setY(static_cast<int16_t>(static_cast<float>(pos.getY()) + dy));
                    }
                    break;
                }
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error in onMoveClientAction: " + std::string(e.what()));
        }
    }

    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntitySpawnEvent &event) -> void
    {
        try {
            std::string templateName = engine->getTemplateName(event.getRef());
            auto entity = engine->spawnEntity(templateName);
            auto &netIds = engine->getEngine()->getRegistry().getComponents<game::components::NetworkID>();

            if (entity.getID() < netIds.size() && netIds[entity]) {
                netIds[entity]->setID(event.getNetworkId());
            }

        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error in onEntitySpawn: " + std::string(e.what()));
        }
    }

    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> bool
    {
        auto &registry = engine->getEngine()->getRegistry();

        try {
            auto entA = rtype::logic::findEntityByNetworkID(registry, event.getNetworkIdA());
            auto entB = rtype::logic::findEntityByNetworkID(registry, event.getNetworkIdB());

            auto &hitboxes = registry.getComponents<rtype::components::Hitbox>();
            auto &rectangles = registry.getComponents<engine::components::Rectangle>();
            auto &positions = registry.getComponents<engine::components::Position>();
            auto &velocities = registry.getComponents<game::components::Velocity>();
            auto &scales = registry.getComponents<engine::components::Scale>();

            if (!hitboxes[entA] || !hitboxes[entB] || !positions[entA] || !positions[entB] || !rectangles[entA] || !rectangles[entB])
                return false;

            rtype::components::HitboxType typeA = hitboxes[entA]->getType();
            rtype::components::HitboxType typeB = hitboxes[entB]->getType();

            if (typeA == rtype::components::HitboxType::NONE || typeB == rtype::components::HitboxType::NONE) {
                return false;
            }

            auto isSolid = [](rtype::components::HitboxType type) -> bool {
                return type == rtype::components::HitboxType::ALLY || type == rtype::components::HitboxType::ENEMY || type == rtype::components::HitboxType::WALL;
            };

            if (isSolid(typeA) && isSolid(typeB)) {
                engine::ecs::Entity toPush = entA;
                uint32_t toPushNetId = event.getNetworkIdA();
                engine::ecs::Entity against = entB;
                uint32_t againstNetId = event.getNetworkIdB();

                if (typeA == rtype::components::HitboxType::WALL && typeB != rtype::components::HitboxType::WALL) {
                    std::swap(toPush, against);
                    std::swap(toPushNetId, againstNetId);
                }

                float scalePush = 1.0F;
                if (registry.entityHasComponent<engine::components::Scale>(scales, toPush))
                    scalePush = scales[toPush]->getFactor();

                float scaleAgainst = 1.0F;
                if (registry.entityHasComponent<engine::components::Scale>(scales, against))
                    scaleAgainst = scales[against]->getFactor();

                float pushLeft = static_cast<float>(positions[toPush]->getX()) + (hitboxes[toPush]->getLeftMargin() * scalePush);
                float pushRight = pushLeft + ((rectangles[toPush]->getWidth() - hitboxes[toPush]->getLeftMargin() - hitboxes[toPush]->getRightMargin()) * scalePush);
                float pushTop = static_cast<float>(positions[toPush]->getY()) + (hitboxes[toPush]->getTopMargin() * scalePush);
                float pushBottom = pushTop + ((rectangles[toPush]->getHeight() - hitboxes[toPush]->getTopMargin() - hitboxes[toPush]->getBottomMargin()) * scalePush);

                float againstLeft = static_cast<float>(positions[against]->getX()) + (hitboxes[against]->getLeftMargin() * scaleAgainst);
                float againstRight = againstLeft + ((rectangles[against]->getWidth() - hitboxes[against]->getLeftMargin() - hitboxes[against]->getRightMargin()) * scaleAgainst);
                float againstTop = static_cast<float>(positions[against]->getY()) + (hitboxes[against]->getTopMargin() * scaleAgainst);
                float againstBottom = againstTop + ((rectangles[against]->getHeight() - hitboxes[against]->getTopMargin() - hitboxes[against]->getBottomMargin()) * scaleAgainst);

                float overlapLeft = pushRight - againstLeft;
                float overlapRight = againstRight - pushLeft;
                float overlapTop = pushBottom - againstTop;
                float overlapBottom = againstBottom - pushTop;

                float minOverlapX = std::min(overlapLeft, overlapRight);
                float minOverlapY = std::min(overlapTop, overlapBottom);

                if (minOverlapX < minOverlapY) {
                    if (overlapLeft < overlapRight)
                        positions[toPush]->setX(static_cast<int16_t>(positions[toPush]->getX() - static_cast<int16_t>(overlapLeft)));
                    else
                        positions[toPush]->setX(static_cast<int16_t>(positions[toPush]->getX() + static_cast<int16_t>(overlapRight)));
                } else {
                    if (overlapTop < overlapBottom)
                        positions[toPush]->setY(static_cast<int16_t>(positions[toPush]->getY() - static_cast<int16_t>(overlapTop)));
                    else
                        positions[toPush]->setY(static_cast<int16_t>(positions[toPush]->getY() + static_cast<int16_t>(overlapBottom)));
                }

                auto stopEntity = [&](engine::ecs::Entity ent, uint32_t netId) -> void {
                    velocities[ent]->setVx(0);
                    velocities[ent]->setVy(0);
                    engine->getEngine()->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netId, 0, 0));
                };
                stopEntity(entA, event.getNetworkIdA());
                stopEntity(entB, event.getNetworkIdB());

                return true;
            }

            return true;

        } catch (const std::exception &) {
            return false;
        }
    }

    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityKillEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = findEntityByNetworkID(registry, event.getNetworkId());

            engine->killEntity(entity);

            engine::logger::Logger::debug("Logic: Kill entity with NetworkID: " + std::to_string(event.getNetworkId()));
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }

    auto onEntityUpdatePosition(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdatePositionEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = findEntityByNetworkID(registry, event.getNetworkId());
            auto &positions = registry.getComponents<engine::components::Position>();

            positions[entity]->setX(event.getPosition().getX());
            positions[entity]->setY(event.getPosition().getY());
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Logic: Failed to update position: " + std::string(e.what()));
        }
    }

    auto onEntityUpdateVelocity(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateVelocityEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = findEntityByNetworkID(registry, event.getNetworkId());
            auto &velocities = registry.getComponents<game::components::Velocity>();

            velocities[entity]->setVx(event.getVelocity().getX());
            velocities[entity]->setVy(event.getVelocity().getY());
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Logic: Failed to update velocity: " + std::string(e.what()));
        }
    }

    auto onEntityUpdateRectangle(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateRectangleEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = findEntityByNetworkID(registry, event.getNetworkId());
            auto &rectangles = registry.getComponents<engine::components::Rectangle>();

            rectangles[entity]->setWidth(static_cast<float>(event.getSize().getX()));
            rectangles[entity]->setHeight(static_cast<float>(event.getSize().getY()));
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Logic: Failed to update rectangle: " + std::string(e.what()));
        }
    }

    auto onEntityUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateScrollEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = findEntityByNetworkID(registry, event.getNetworkId());
            auto &scrolls = registry.getComponents<engine::components::Scroll>();

            scrolls[entity]->setSpeed(event.getSpeed());
            scrolls[entity]->setOffset(event.getOffset());
            scrolls[entity]->setStopX(event.getStopX());
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Logic: Failed to update scroll: " + std::string(e.what()));
        }
    }

    auto onEntityUpdateState(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateStateEvent &event) -> void
    {
        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = findEntityByNetworkID(registry, event.getNetworkId());
            auto &states = registry.getComponents<engine::components::State>();

            states[entity]->setNewState(event.getState());
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Logic: Failed to update state: " + std::string(e.what()));
        }
    }
}
