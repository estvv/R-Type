/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** RTypeLogic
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
}
