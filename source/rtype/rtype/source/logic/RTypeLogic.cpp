/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeLogic.cpp
*/

#include "logic/RTypeLogic.hpp"

namespace rtype::logic
{
    auto logicSpawnEntity(game::core::GameEngine &engine, rtype::events::SpawnEvent event) -> void
    {
        try {
            std::string templateName = engine.getTemplateName(event.getID());

            auto entity = engine.spawnEntity(templateName);

            auto &registry = engine.getEngine()->getRegistry();

            registry.addComponent(entity, game::components::NetworkID(event.getNetworkID()));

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

    auto logicMoveEntity(game::core::GameEngine &engine, rtype::events::MoveEntityEvent event) -> void
    {
        try {
            auto &registry = engine.getEngine()->getRegistry();

            auto &positions = registry.getComponents<rtype::components::Position>();
            auto &ctrls = registry.getComponents<rtype::components::Controllable>();

            for (auto &&[_, pos, ctrl] : engine::ecs::Zipper(positions, ctrls)) {
                float moveX = static_cast<float>(event.getPosition().getX());
                float moveY = static_cast<float>(event.getPosition().getY());
                float speed = ctrl.getSpeed();

                pos.setX(pos.getX() + (moveX * speed));
                pos.setY(pos.getY() + (moveY * speed));
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::error("Logic Error: " + std::string(e.what()));
        }
    }
}
