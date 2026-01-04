/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyCreateAckEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyCreateAckEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Create Event object
             *
             * @param origin The origin of the event
             * @param status The status of the lobby creation
             * @param lobbyId The ID of the created lobby
             */
            LobbyCreateAckEvent(enums::EventOrigin origin, uint8_t status, uint32_t lobbyId);

            /**
             * @brief Destroy the Lobby Create Event object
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
            auto getLobbyId(void) const -> uint8_t;

            /**
             * @brief Set the Status object
             *
             * @param status The status of the lobby creation
             */
            auto setStatus(uint8_t status) -> void = delete;

            /**
             * @brief Set the Lobby ID object
             *
             * @param lobbyId The ID of the created lobby
             */
            auto setLobbyId(uint8_t lobbyId) -> void = delete;

        private:
            /**
             * @brief The status of the lobby creation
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
