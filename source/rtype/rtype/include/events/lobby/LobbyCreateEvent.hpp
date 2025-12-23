/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyCreateEvent
*/

#pragma once

#include <string>
#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyCreateEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Create Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the creator
             * @param maxPlayers The maximum number of players
             * @param lobbyName The name of the lobby
             * @param lobbyPassword The password of the lobby
             */
            LobbyCreateEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t maxPlayers, const std::string &lobbyName, const std::string &lobbyPassword);

            /**
             * @brief Destroy the Lobby Create Event object
             */
            ~LobbyCreateEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Max Players object
             *
             * @return The maximum number of players
             */
            auto getMaxPlayers(void) const -> uint8_t;

            /**
             * @brief Get the Lobby Name object
             *
             * @return The name of the lobby
             */
            auto getLobbyName(void) const -> const std::string &;

            /**
             * @brief Get the Lobby Password object
             *
             * @return The password of the lobby
             */
            auto getLobbyPassword(void) const -> const std::string &;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Max Players object
             *
             * @param maxPlayers The maximum number of players
             */
            auto setMaxPlayers(uint8_t maxPlayers) -> void = delete;

            /**
             * @brief Set the Lobby Name object
             *
             * @param lobbyName The name of the lobby
             */
            auto setLobbyName(const std::string &lobbyName) -> void = delete;

            /**
             * @brief Set the Lobby Password object
             *
             * @param lobbyPassword The password of the lobby
             */
            auto setLobbyPassword(const std::string &lobbyPassword) -> void = delete;

        private:
            /**
             * @brief The network ID of the creator
             */
            uint32_t _networkId;

            /**
             * @brief The maximum number of players
             */
            uint8_t _maxPlayers;

            /**
             * @brief The name of the lobby
             */
            std::string _lobbyName;

            /**
             * @brief The password of the lobby
             */
            std::string _lobbyPassword;
    };

    /**
     * @brief Overload the << operator for LobbyCreateEvent
     *
     * @param os The output stream
     * @param event The LobbyCreateEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyCreateEvent &event) -> std::ostream &;
}
