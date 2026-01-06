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
            auto &velocities = registry.getComponents<game::components::Velocity>();
            auto &netIds = registry.getComponents<game::components::NetworkID>();
            auto &controllables = registry.getComponents<rtype::components::Controllable>();

            for (auto &&[_, vel, netId, ctrl] : engine::ecs::Zipper(velocities, netIds, controllables)) {
                if (netId.getID() == event.getNetworkId()) {

                    float speed = ctrl.getSpeed();
                    float targetVx = vel.getVx();
                    float targetVy = vel.getVy();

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

                    if (targetVx != vel.getVx() || targetVy != vel.getVy()) {
                        engine->getEngine()->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, event.getNetworkId(), targetVx, targetVy));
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

    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> void
    {
        auto &registry = engine->getEngine()->getRegistry();
        auto entA = rtype::logic::findEntityByNetworkID(registry, event.getNetworkIdA());
        auto entB = rtype::logic::findEntityByNetworkID(registry, event.getNetworkIdB());

        auto &colliders = registry.getComponents<rtype::components::Collider>();

        HITBOX_TYPE typeA = colliders[entA]->getType();
        HITBOX_TYPE typeB = colliders[entB]->getType();

        if ((typeA == ALLY_BULLET && typeB == ENEMY) || (typeA == ENEMY && typeB == ALLY_BULLET) || (typeA == ALLY && typeB == ENEMY)) {
            tryApplyDamage(registry, entA, entB);
            tryApplyDamage(registry, entB, entA);
        }
    }

    auto tryApplyDamage(engine::ecs::Registry &r, std::size_t attacker, std::size_t victim) -> void
    {
        auto &lifes = r.getComponents<rtype::components::Life>();
        auto &damages = r.getComponents<rtype::components::Damage>();

        if (attacker < damages.size() && damages[attacker] &&
            victim < lifes.size() && lifes[victim]) {

            int damage = damages[attacker]->getDamageAmount();
            int newHealth = lifes[victim]->getHealth() - damage;

            lifes[victim]->setHealth(newHealth);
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

            if (entity < positions.size() && positions[entity]) {
                positions[entity]->setX(event.getPosition().getX());
                positions[entity]->setY(event.getPosition().getY());
            }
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

            if (entity < velocities.size() && velocities[entity]) {
                velocities[entity]->setVx(event.getVelocity().getX());
                velocities[entity]->setVy(event.getVelocity().getY());
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Logic: Failed to update velocity: " + std::string(e.what()));
        }
    }
}
