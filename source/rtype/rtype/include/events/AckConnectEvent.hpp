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
            AckConnectEvent(enums::EventOrigin origin, uint32_t networkId);

            /**
             * @brief Destroy the Ping Event object
             */
            ~AckConnectEvent() = default;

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
     * @brief Overload the output stream operator for AckConnectEvent
     *
     * @param os The output stream
     * @param event The AckConnectEvent object
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const AckConnectEvent &event) -> std::ostream &;
}
