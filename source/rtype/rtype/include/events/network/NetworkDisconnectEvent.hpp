/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkDisconnectEvent
*/

#pragma once

#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class NetworkDisconnectEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Network Disconnect Event object
             *
             * @param origin The origin of the event
             * @param endpoint The endpoint of the disconnected client
             * @param networkId The network ID of the disconnected entity
             */
            NetworkDisconnectEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint);

            /**
             * @brief Destroy the Network Disconnect Event object
             */
            ~NetworkDisconnectEvent() = default;
    };

    /**
     * @brief Overload the output stream operator for NetworkDisconnectEvent
     *
     * @param os The output stream
     * @param event The NetworkDisconnectEvent object
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const NetworkDisconnectEvent &event) -> std::ostream &;
}
