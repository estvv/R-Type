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
                posArray[entity]->setX(static_cast<float>(event.getPosition().getX()));
                posArray[entity]->setY(static_cast<float>(event.getPosition().getY()));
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

            auto &positions = registry.getComponents<rtype::components::Position>();
            auto &netIds = registry.getComponents<game::components::NetworkID>();

            for (auto &&[_, pos, netId] : engine::ecs::Zipper(positions, netIds)) {
                if (netId.getID() == event.getNetworkId()) {
                    pos.setX(static_cast<float>(event.getPosition().getX()));
                    pos.setY(static_cast<float>(event.getPosition().getY()));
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
            auto &positions = registry.getComponents<rtype::components::Position>();
            auto &netIds = registry.getComponents<game::components::NetworkID>();
            auto &controllables = registry.getComponents<rtype::components::Controllable>();

            for (auto &&[i, pos, netId, ctrl] : engine::ecs::Zipper(positions, netIds, controllables)) {
                if (netId.getID() == event.getNetworkId()) {
                    if (ctrl.isFrozen()) {
                        continue;
                    }

                    float newX = pos.getX();
                    float newY = pos.getY();
                    float speed = ctrl.getSpeed();

                    switch (event.getAction()) {
                        case rtype::enums::GameAction::MOVE_UP:
                            newY -= speed;
                            break;
                        case rtype::enums::GameAction::MOVE_DOWN:
                            newY += speed;
                            break;
                        case rtype::enums::GameAction::MOVE_LEFT:
                            newX -= speed;
                            break;
                        case rtype::enums::GameAction::MOVE_RIGHT:
                            newX += speed;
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
}
