/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyDeleteEvent
*/

#pragma once

#include <string>
#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyDeleteEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Delete Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID
             * @param lobbyId The lobby ID
             */
            LobbyDeleteEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t lobbyId);

            /**
             * @brief Destroy the Lobby Delete Event object
             */
            ~LobbyDeleteEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Lobby ID object
             *
             * @return The lobby ID
             */
            auto getLobbyId(void) const -> uint8_t;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Lobby ID object
             *
             * @param lobbyId The lobby ID
             */
            auto setLobbyId(uint8_t lobbyId) -> void = delete;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;

            /**
             * @brief The lobby ID
             */
            uint8_t _lobbyId;
    };

    /**
     * @brief Overload the << operator for LobbyDeleteEvent
     *
     * @param os The output stream
     * @param event The LobbyDeleteEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyDeleteEvent &event) -> std::ostream &;
}
