/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Engine
*/

#include "core/Engine.hpp"

namespace engine::core
{
    template <typename T>
    auto Engine::registerComponent(void) -> void
    {
        this->_registry->registerComponent<T>();
    }

    template <class... Components, typename Function>
    auto Engine::addSystem(Function &&function) -> void
    {
        this->_registry->addSystem<Components...>(std::forward<Function>(function));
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
