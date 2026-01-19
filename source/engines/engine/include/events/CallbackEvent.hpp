/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** CallbackEvent
*/

#pragma once

#include <functional>
#include <vector>
#include "events/ICallbackEvent.hpp"

namespace engine::events
{
    template <typename EventType>
    class CallbackEvent : public ICallbackEvent
    {
        public:
            /**
             * @brief Construct a new Callback Event object
             */
            CallbackEvent() = default;

            /**
             * @brief Destroy the Callback Event object
             */
            ~CallbackEvent() override = default;

            /**
             * @brief Get the Callbacks object
             *
             * @return const std::vector<std::function<void(const EventType &)>> &
             */
            auto getCallbacks(void) const -> const std::vector<std::function<void(const EventType &)>> &;

            /**
             * @brief Deleted setCallbacks to avoid overwriting the callbacks vector
             */
            auto setCallbacks(const std::vector<std::function<void(const EventType &)>> &callbacks) -> void = delete;

            /**
             * @brief Set the Callbacks object
             *
             * @param callbacks The new callbacks vector
             */
            auto setCallbacks(std::vector<std::function<void(const EventType &)>> callbacks) -> void = delete;

            /**
             * @brief Add a callback to the callbacks vector
             *
             * @param callback The callback to add
             */
            auto addCallback(std::function<void(const EventType &)> callback) -> void;

        private:
            /**
             * @brief The vector of callbacks
             */
            std::vector<std::function<void(const EventType &)>> _callbacks;
    };
}

#include "events/CallbackEvent.tpp"
