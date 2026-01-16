/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Engine
*/

#pragma once

#include "core/Engine.hpp"

namespace engine::core
{
    template <typename T>
    auto Engine::registerComponent(void) -> void
    {
        this->_registry->registerComponent<T>();
    }

    template <class... Components, typename Function>
    auto Engine::addSystem(Function &&function, bool isGlobal) -> void
    {
        this->_registry->addSystem<Components...>(std::forward<Function>(function), isGlobal);
    }

    template <typename... Components, typename Function>
    auto Engine::addSystem(const Function &function, bool isGlobal) -> void
    {
        this->_registry->addSystem<Components...>(function, isGlobal);
    }

    template <typename T>
    auto Engine::publish(const T &event) -> void
    {
        this->_eventManager->publish<T>(event);
    }

    template <typename T>
    auto Engine::subscribe(std::function<void(const T &)> callback) -> void
    {
        this->_eventManager->subscribe<T>(callback);
    }
}
