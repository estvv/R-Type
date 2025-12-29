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
    struct LobbyInfo
    {
        public:
            uint8_t id;
            std::string name;
            uint8_t isPrivate;
            uint8_t currentPlayers;
            uint8_t maxPlayers;
    };

    class LobbyFetchAckEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Fetch Ack Event object
             *
             * @param origin The origin of the event
             * @param lobbyCounter The lobby counter
             * @param lobbies The lobbies
             */
            LobbyFetchAckEvent(enums::EventOrigin origin, uint8_t lobbyCounter, std::vector<LobbyInfo> lobbies);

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
             * @brief Get the Lobbies object
             *
             * @return The lobbies
             */
            auto getLobbies(void) const -> const std::vector<LobbyInfo> &;

            /**
             * @brief Set the Lobby Counter object
             *
             * @param lobbyCounter The lobby counter
             */
            auto setLobbyCounter(uint8_t lobbyCounter) -> void = delete;

            /**
             * @brief Set the Lobbies object
             *
             * @param lobbies The lobbies
             */
            auto setLobbies(const std::vector<LobbyInfo> &lobbies) -> void = delete;

        private:
            /**
             * @brief The lobby counter
             */
            uint8_t _lobbyCounter;

            /**
             * @brief The lobbies
             */
            std::vector<LobbyInfo> _lobbies;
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
