/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyAvailableEvent
*/

#pragma once

#include <string>
#include <ostream>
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

    class LobbyAvailableEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Available Event object
             *
             * @param origin The origin of the event
             * @param lobbyCounter The lobby counter
             * @param lobbies The lobbies
             */
            LobbyAvailableEvent(enums::EventOrigin origin, uint8_t lobbyCounter, std::vector<LobbyInfo> lobbies);

            /**
             * @brief Destroy the Lobby Available Event object
             */
            ~LobbyAvailableEvent() = default;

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
     * @brief Overload the << operator for LobbyAvailableEvent
     *
     * @param os The output stream
     * @param event The LobbyAvailableEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyAvailableEvent &event) -> std::ostream &;
}
