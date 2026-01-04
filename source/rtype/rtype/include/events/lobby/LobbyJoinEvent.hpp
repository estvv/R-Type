/*
** EPITECH PROJECT, 2025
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
             * @param networkId The network ID
             * @param lobbyId The lobby ID
             * @param lobbyPassword The lobby password
             */
            LobbyJoinEvent(enums::EventOrigin origin, uint32_t networkId, uint32_t lobbyId, const std::string &lobbyPassword);

            /**
             * @brief Destroy the Lobby Join Event object
             */
            ~LobbyJoinEvent() = default;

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
             * @brief Get the Lobby Password object
             *
             * @return The lobby password
             */
            auto getLobbyPassword(void) const -> const std::string &;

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
            auto setLobbyId(uint32_t lobbyId) -> void = delete;

            /**
             * @brief Set the Lobby Password object
             *
             * @param lobbyPassword The lobby password
             */
            auto setLobbyPassword(const std::string &lobbyPassword) -> void = delete;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;

            /**
             * @brief The lobby ID
             */
            uint8_t _lobbyId;

            /**
             * @brief The lobby password
             */
            std::string _lobbyPassword;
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
