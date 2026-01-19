/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EventManager
*/

#pragma once

#include "managers/EventManager.hpp"

namespace engine::managers
{
    template <typename EventType>
    auto EventManager::subscribe(std::function<void(const EventType &)> callback) -> void
    {
        std::type_index index = typeid(EventType);

        if (this->_subscribers.find(index) == this->_subscribers.end()) {
            this->_subscribers[index] = std::make_unique<events::CallbackEvent<EventType>>();
        }

        events::CallbackEvent<EventType> *container = static_cast<events::CallbackEvent<EventType> *>(this->_subscribers[index].get());

        container->addCallback(callback);
    }

    template <typename EventType>
    auto EventManager::publish(const EventType &event) -> void
    {
        std::type_index index = typeid(EventType);

        if (this->_subscribers.find(index) != this->_subscribers.end()) {
            events::CallbackEvent<EventType> *container = static_cast<events::CallbackEvent<EventType> *>(this->_subscribers[index].get());

            for (auto &callback : container->getCallbacks()) {
                callback(event);
            }
        }
    }
}
