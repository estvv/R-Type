/*
** EPITECH PROJECT, 2026
** R-Type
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
            /**
             * @brief Construct a new Engine object
             */
            Engine();

            /**
             * @brief Destroy the Engine object
             */
            ~Engine() = default;

            /**
             * @brief Get the Registry object
             *
             * @return The registry
             */
            auto getRegistry(void) const -> engine::ecs::Registry &;

            /**
             * @brief Get the Event Manager object
             *
             * @return The event manager
             */
            auto getEventManager(void) const -> std::shared_ptr<managers::EventManager>;

            /**
             * @brief Register a component type in the registry
             *
             * @tparam T Component type
             */
            template <typename T>
            auto registerComponent(void) -> void;

            /**
             * @brief Add a system to the registry
             *
             * @tparam Components Component types
             * @tparam Function Function type
             * @param function The system function
             */
            template <class... Components, typename Function>
            auto addSystem(Function &&function, bool isGlobal = false) -> void;

            /**
             * @brief Add a system to the registry
             *
             * @tparam Components Component types
             * @tparam Function Function type
             * @param function The system function
             * @param isGlobal Whether the system is global
             */
            template <class... Components, typename Function>
            auto addSystem(const Function &function, bool isGlobal = false) -> void;

            /**
             * @brief Publish an event
             *
             * @tparam T Event type
             * @param event The event to publish
             */
            template <typename T>
            auto publish(const T &event) -> void;

            /**
             * @brief Subscribe to an event
             *
             * @tparam T Event type
             * @param callback The callback function to be called when the event is published
             */
            template <typename T>
            auto subscribe(std::function<void(const T &)> callback) -> void;

            /**
             * @brief Update the engine (run all systems)
             */
            auto update(void) -> void;

        private:
            /**
             * @brief The ECS registry
             */
            std::unique_ptr<engine::ecs::Registry> _registry;

            /**
             * @brief The event manager
             */
            std::shared_ptr<managers::EventManager> _eventManager;
    };
}

#include "core/Engine.tpp"
