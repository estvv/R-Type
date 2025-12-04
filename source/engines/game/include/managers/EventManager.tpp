/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EventManager
*/

#include "managers/EventManager.hpp"

namespace game::managers
{
    template <typename EventType>
    auto EventManager::subscribe(std::function<void(const EventType &)> callback) -> void
    {
        std::type_index index = typeid(EventType);

        if (this->_subscribers.find(index) == this->_subscribers.end()) {
            this->_subscribers[index] = std::make_unique<rtype::events::CallbackEvent<EventType>>();
        }

        rtype::events::CallbackEvent<EventType> *container = static_cast<rtype::events::CallbackEvent<EventType> *>(this->_subscribers[index].get());

        container->addCallback(callback);
    }

    template <typename EventType>
    auto EventManager::publish(const EventType &event) -> void
    {
        std::type_index index = typeid(EventType);

        if (this->_subscribers.find(index) != this->_subscribers.end()) {
            rtype::events::CallbackEvent<EventType> *container = static_cast<rtype::events::CallbackEvent<EventType> *>(this->_subscribers[index].get());

            for (auto &callback : container->getCallbacks()) {
                callback(event);
            }
        }
    }
}
