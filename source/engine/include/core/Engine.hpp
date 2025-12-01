/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Engine
*/

#pragma once

#include "ecs/Registry.hpp"
#include "managers/EntityBuilder.hpp"
#include "managers/EventManager.hpp"

namespace engine::core
{
    class Engine
    {
        public:
            Engine();

            auto getRegistry(void) const -> ecs::Registry &;
            auto getEventManager(void) const -> std::shared_ptr<managers::EventManager>;

            template <typename T>
            auto registerComponent(void) -> void;

            template <class... Components, typename Function>
            auto addSystem(Function &&function) -> void;

            template <typename T>
            auto publish(const T &event) -> void;

            template <typename T>
            auto subscribe(std::function<void(const T &)> callback) -> void;

            auto update(void) -> void;

        private:
            std::unique_ptr<ecs::Registry>          _registry;
            std::shared_ptr<managers::EventManager> _eventManager;
    };
}

#include "core/Engine.tpp"
