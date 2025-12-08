/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Engine
*/

#include "core/Engine.hpp"

namespace engine::core
{
    Engine::Engine()
    {
        this->_registry     = std::make_unique<engine::ecs::Registry>();
        this->_eventManager = std::make_shared<managers::EventManager>();
    }

    auto Engine::getRegistry(void) const -> engine::ecs::Registry &
    {
        return *(this->_registry);
    }

    auto Engine::getEventManager(void) const -> std::shared_ptr<managers::EventManager>
    {
        return this->_eventManager;
    }

    auto Engine::update(void) -> void
    {
        this->_registry->runSystems();
    }
}
