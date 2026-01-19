/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyJoinEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyJoinEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Join Event object
             *
             * @param origin The origin of the event
             * @param lobbyId The lobby ID
             */
            LobbyJoinEvent(enums::EventOrigin origin, uint32_t lobbyId, const game::network::Endpoint &endpoint);

            /**
             * @brief Destroy the Lobby Join Event object
             */
            ~LobbyJoinEvent() = default;

            /**
             * @brief Get the Lobby ID object
             *
             * @return The lobby ID
             */
            auto getLobbyId(void) const -> uint32_t;

            /**
             * @brief Set the Lobby ID object
             *
             * @param lobbyId The lobby ID
             */
            auto setLobbyId(uint32_t lobbyId) -> void = delete;

        private:
            /**
             * @brief The lobby ID
             */
            uint32_t _lobbyId;
    };

    /**
     * @brief Overload the << operator for LobbyJoinEvent
     *
     * @param os The output stream
     * @param event The LobbyJoinEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyJoinEvent &event) -> std::ostream &;
}
