/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkConnectAckEvent
*/

#pragma once

#include <string>
#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class NetworkConnectAckEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Network Connect Ack Event object
             *
             * @param origin The origin of the event
             * @param sender The endpoint of the sender
             * @param ms The int object
             */
            NetworkConnectAckEvent(enums::EventOrigin origin, uint32_t networkId);

            /**
             * @brief Destroy the Network Connect Ack Event object
             */
            ~NetworkConnectAckEvent() = default;

            /**
             * @brief Get the Network Id object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Set the Network Id object
             *
             * @param networkId The network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;
    };

    /**
     * @brief Overload the output stream operator for NetworkConnectAckEvent
     *
     * @param os The output stream
     * @param event The NetworkConnectAckEvent object
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const NetworkConnectAckEvent &event) -> std::ostream &;
}
