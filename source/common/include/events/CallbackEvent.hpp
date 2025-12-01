/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** CallbackEvent
*/

#pragma once

#include <functional>
#include <vector>
#include "events/ICallbackEvent.hpp"

namespace events
{
    template <typename EventType>
    class CallbackEvent : public ICallbackEvent
    {
        public:
            CallbackEvent()  = default;
            ~CallbackEvent() = default;

            auto getCallbacks(void) const -> const std::vector<std::function<void(const EventType &)>> &;

            auto setCallbacks(const std::vector<std::function<void(const EventType &)>> &callbacks) -> void = delete;
            auto setCallbacks(std::vector<std::function<void(const EventType &)>> callbacks) -> void        = delete;

            auto addCallback(std::function<void(const EventType &)> callback) -> void;

        private:
            std::vector<std::function<void(const EventType &)>> _callbacks;
    };
}

#include "events/CallbackEvent.tpp"
