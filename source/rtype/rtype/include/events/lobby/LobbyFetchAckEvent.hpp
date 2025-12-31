/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyFetchAckEvent
*/

#pragma once

#include <ostream>
#include <string>
#include <vector>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyFetchAckEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Fetch Ack Event object
             *
             * @param origin The origin of the event
             * @param lobbyCounter The lobby counter
             */
            LobbyFetchAckEvent(enums::EventOrigin origin, uint8_t lobbyCounter);

            /**
             * @brief Destroy the Lobby Fetch Ack Event object
             */
            ~LobbyFetchAckEvent() = default;

            /**
             * @brief Get the Lobby Counter object
             *
             * @return The lobby counter
             */
            auto getLobbyCounter(void) const -> uint8_t;

            /**
             * @brief Set the Lobby Counter object
             *
             * @param lobbyCounter The lobby counter
             */
            auto setLobbyCounter(uint8_t lobbyCounter) -> void = delete;

        private:
            /**
             * @brief The lobby counter
             */
            uint8_t _lobbyCounter;
    };

    /**
     * @brief Overload the << operator for LobbyFetchAckEvent
     *
     * @param os The output stream
     * @param event The LobbyFetchAckEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyFetchAckEvent &event) -> std::ostream &;
}
