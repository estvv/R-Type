/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EventManager
*/

#pragma once

#include <functional>
#include <memory>
#include <string>
#include <typeindex>
#include <unordered_map>
#include "events/CallbackEvent.hpp"
#include "events/ICallbackEvent.hpp"

namespace engine::managers
{
    /**
     * @brief Provides event management functionalities as a pub-sub system (Event Bus)
     */
    class EventManager
    {
        public:
            /**
             * @brief Construct a new Event Manager object
             */
            EventManager() = default;

            /**
             * @brief Destroy the Event Manager object
             */
            ~EventManager() = default;

            /**
             * @brief Subscribe to an event
             *
             * @param eventName The name of the event
             * @param callback The callback function to be called when the event is published
             */
            template <typename EventType>
            auto subscribe(std::function<void(const EventType &)> callback) -> void;

            /**
             * @brief Publish an event
             *
             * @param eventName The name of the event to publish
             */
            template <typename EventType>
            auto publish(const EventType &event) -> void;

        private:
            /**
             * @brief A map of event subscribers
             */
            std::unordered_map<std::type_index, std::unique_ptr<engine::events::ICallbackEvent>> _subscribers;
    };
}

#include "managers/EventManager.tpp"
