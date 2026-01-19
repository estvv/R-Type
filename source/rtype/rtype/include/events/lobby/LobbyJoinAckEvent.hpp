/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyJoinAckEvent
*/

#pragma once

#include <cstdint>
#include <ostream>

#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyJoinAckEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Join Ack Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the player (internal routing)
             * @param status The status of the join request (0=OK, 1=Error, 2=Full, 3=Bad Pass)
             */
            LobbyJoinAckEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t status);

            /**
             * @brief Destroy the Lobby Join Ack Event object
             */
            ~LobbyJoinAckEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Status object
             *
             * @return The status
             */
            auto getStatus(void) const -> uint8_t;

        private:
            /**
             * @brief The network ID of the player
             */
            uint32_t _networkId;

            /**
             * @brief The status of the join request
             */
            uint8_t _status;
    };

    /**
     * @brief Overload the << operator for LobbyJoinAckEvent
     *
     * @param os The output stream
     * @param event The LobbyJoinAckEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyJoinAckEvent &event) -> std::ostream &;
}
