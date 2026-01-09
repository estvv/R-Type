/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CallbackEvent
*/

#pragma once

#include "events/CallbackEvent.hpp"

namespace engine::events
{
    template <typename EventType>
    auto CallbackEvent<EventType>::getCallbacks(void) const -> const std::vector<std::function<void(const EventType &)>> &
    {
        return this->_callbacks;
    }

    template <typename EventType>
    auto CallbackEvent<EventType>::addCallback(std::function<void(const EventType &)> callback) -> void
    {
        this->_callbacks.push_back(callback);
    }
}
