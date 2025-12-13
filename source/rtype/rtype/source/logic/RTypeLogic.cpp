/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeLogic.cpp
*/

#include "logic/RTypeLogic.hpp"

namespace rtype::logic
{
    auto onSpawnEntity(game::core::GameEngine &engine, rtype::events::SpawnEvent event) -> void
    {
        try {
            std::string templateName = engine.getTemplateName(event.getID());

            auto entity = engine.spawnEntity(templateName);

            auto &registry = engine.getEngine()->getRegistry();

            registry.addComponent(entity, game::components::NetworkID(event.getNetworkId()));

            auto &posArray = registry.getComponents<rtype::components::Position>();

            if (posArray.size() > (size_t)entity && posArray[entity]) {
                posArray[entity]->setX(event.getPosition().getX());
                posArray[entity]->setY(event.getPosition().getY());
            }

            engine::logger::Logger::debug("Logic: Spawn " + templateName + " (ID: " + std::to_string(event.getID()) + ")");

        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }

    auto onMoveEntity(game::core::GameEngine &engine, rtype::events::MoveEntityEvent event) -> void
    {
        try {
            auto &registry = engine.getEngine()->getRegistry();

            auto &velocities = registry.getComponents<rtype::components::Velocity>();
            auto &netIds = registry.getComponents<game::components::NetworkID>();

            for (auto &&[_, vel, netId] : engine::ecs::Zipper(velocities, netIds)) {
                if (netId.getID() == event.getNetworkId()) {
                    vel.setVx(event.getVelocity().getX());
                    vel.setVy(event.getVelocity().getY());
                }
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }

    auto onInput(game::core::GameEngine &engine, const rtype::events::InputEvent &event) -> void
    {
        try {
            auto &registry = engine.getEngine()->getRegistry();
            auto &velocities = registry.getComponents<rtype::components::Velocity>();
            auto &netIds = registry.getComponents<game::components::NetworkID>();
            auto &controllables = registry.getComponents<rtype::components::Controllable>();

            for (auto &&[i, vel, netId, ctrl] : engine::ecs::Zipper(velocities, netIds, controllables)) {
                if (netId.getID() == event.getNetworkId()) {
                    if (ctrl.isFrozen()) {
                        continue;
                    }

                    float newX = vel.getVx();
                    float newY = vel.getVy();
                    float speed = ctrl.getSpeed();

                    switch (event.getAction()) {
                        case rtype::enums::GameAction::MOVE_UP:
                            newY = -speed;
                            break;
                        case rtype::enums::GameAction::MOVE_DOWN:
                            newY = speed;
                            break;
                        case rtype::enums::GameAction::MOVE_LEFT:
                            newX = -speed;
                            break;
                        case rtype::enums::GameAction::MOVE_RIGHT:
                            newX = speed;
                            break;
                        default:
                            break;
                    }

                    engine.getEngine()->publish<rtype::events::MoveEntityEvent>({rtype::events::EventOrigin::LOCAL, netId.getID(), newX, newY});
                    break;
                }
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }

    auto onCollision(game::core::GameEngine &engine, const rtype::events::CollisionEvent &event) -> void
    {
        try {
            auto &registry = engine.getEngine()->getRegistry();
            auto &netIds = registry.getComponents<game::components::NetworkID>();

            auto makeCollide = [&](const engine::ecs::Entity &entity) -> void {
                if (!registry.isValidEntity(entity)) {
                    return;
                }

                auto &velocities = registry.getComponents<rtype::components::Velocity>();
                auto &positions = registry.getComponents<rtype::components::Position>();

                if ((netIds.size() > static_cast<size_t>(entity)) && netIds[entity].has_value()) {
                    auto &netId = netIds[entity].value();
                    engine::logger::Logger::debug("Collision logic for NetworkID: " + std::to_string(netId.getID()));
                }

                if ((velocities.size() > static_cast<size_t>(entity)) && (velocities[entity].has_value())) {
                    auto &vel = velocities[entity].value();

                    if ((positions.size() > static_cast<size_t>(entity)) && (positions[entity].has_value())) {
                        auto &pos = positions[entity].value();
                        pos.setX(pos.getX() - vel.getVx());
                        pos.setY(pos.getY() - vel.getVy());
                    }

                    vel.setVx(0.0F);
                    vel.setVy(0.0F);

                    engine::logger::Logger::debug("Logic: Stopped entity " + std::to_string(static_cast<size_t>(entity)));
                }
            };

            makeCollide(event.getEntityA());
            makeCollide(event.getEntityB());

        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error in Collisions: " + std::string(e.what()));
        }
    }
}
