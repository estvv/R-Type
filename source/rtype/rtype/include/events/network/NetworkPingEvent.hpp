/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkPingEvent
*/

#pragma once

#include <string>
#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class NetworkPingEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Network Ping Event object
             *
             * @param origin The origin of the event
             * @param sender The endpoint of the sender
             * @param ms The int object
             */
            NetworkPingEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, uint8_t value);

            /**
             * @brief Destroy the Network Ping Event object
             */
            ~NetworkPingEvent() = default;

            /**
             * @brief Get the Sender object
             *
             * @return The endpoint of the sender
             */
            auto getSender(void) const -> game::network::Endpoint;

            /**
             * @brief Get the Value object
             *
             * @return The value object
             */
            auto getValue(void) const -> uint8_t;

            /**
             * @brief Set the Sender object
             *
             * @param sender The endpoint of the sender
             */
            auto setSender(const game::network::Endpoint &sender) -> void = delete;

            /**
             * @brief Set the Value object
             *
             * @param value The value object
             */
            auto setValue(uint8_t value) -> void = delete;

        private:
            /**
             * @brief The endpoint of the sender
             */
            game::network::Endpoint _sender;

            /**
             * @brief The string object
             */
            uint8_t _value;
    };

    /**
     * @brief Overload the output stream operator for NetworkPingEvent
     *
     * @param os The output stream
     * @param event The NetworkPingEvent object
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const NetworkPingEvent &event) -> std::ostream &;
}
