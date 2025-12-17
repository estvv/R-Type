/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AckConnectEvent
*/

#pragma once

#include <string>
#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class AckConnectEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Ping Event object
             *
             * @param origin The origin of the event
             * @param sender The endpoint of the sender
             * @param ms The int object
             */
            AckConnectEvent(EventOrigin origin, const game::network::Endpoint &sender, int networkId);

            /**
             * @brief Destroy the Ping Event object
             */
            ~AckConnectEvent() = default;

            /**
             * @brief Get the Sender object
             *
             * @return The endpoint of the sender
             */
            auto getSender(void) const -> game::network::Endpoint;

            /**
             * @brief Get the Network Id object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> int;

            /**
             * @brief Set the Sender object
             *
             * @param sender The endpoint of the sender
             */
            auto setSender(const game::network::Endpoint &sender) -> void = delete;

        private:
            /**
             * @brief The endpoint of the sender
             */
            game::network::Endpoint _sender;

            /**
             * @brief The network ID
             */
            int _networkId;
    };

    /**
     * @brief Overload the output stream operator for AckConnectEvent
     *
     * @param os The output stream
     * @param event The AckConnectEvent object
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const AckConnectEvent &event) -> std::ostream &;
}
