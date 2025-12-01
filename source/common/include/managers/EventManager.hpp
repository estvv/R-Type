/*
** EPITECH PROJECT, 2025
** mirror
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

namespace managers
{
    class EventManager
    {
        public:
            EventManager()  = default;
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
            std::unordered_map<std::type_index, std::unique_ptr<events::ICallbackEvent>> _subscribers;
    };
}

#include "managers/EventManager.tpp"
