/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyCreateAckEvent
*/

#pragma once

#include <cstdint>
#include <ostream>

#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyCreateAckEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Create Ack Event object
             *
             * @param origin The origin of the event
             * @param status The status of the lobby creation (0 = Success)
             * @param lobbyId The ID of the created lobby
             * @param endpoint The endpoint of the requester
             */
            LobbyCreateAckEvent(enums::EventOrigin origin, uint8_t status, uint32_t lobbyId, const game::network::Endpoint &endpoint);

            /**
             * @brief Destroy the Lobby Create Ack Event object
             */
            ~LobbyCreateAckEvent() = default;

            /**
             * @brief Get the Status object
             *
             * @return The status of the lobby creation
             */
            auto getStatus(void) const -> uint8_t;

            /**
             * @brief Get the Lobby ID object
             *
             * @return The ID of the created lobby
             */
            auto getLobbyId(void) const -> uint32_t;

        private:
            /**
             * @brief The status of the lobby creation (0 = Success)
             */
            uint8_t _status;

            /**
             * @brief The ID of the created lobby
             */
            uint32_t _lobbyId;
    };

    /**
     * @brief Overload the << operator for LobbyCreateAckEvent
     *
     * @param os The output stream
     * @param event The LobbyCreateAckEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyCreateAckEvent &event) -> std::ostream &;
}
