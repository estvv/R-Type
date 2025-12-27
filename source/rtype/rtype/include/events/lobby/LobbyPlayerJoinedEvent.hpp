/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyPlayerJoinedEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyPlayerJoinedEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Player Joined Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID
             * @param username The username of the player who joined
             */
            LobbyPlayerJoinedEvent(enums::EventOrigin origin, uint32_t networkId, const std::string &username);

            /**
             * @brief Destroy the Lobby Player Joined Event object
             */
            ~LobbyPlayerJoinedEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Username object
             *
             * @return The username of the player who joined
             */
            auto getUsername(void) const -> const std::string &;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Username object
             *
             * @param username The username of the player who joined
             */
            auto setUsername(const std::string &username) -> void = delete;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;

            /**
             * @brief The username of the player who joined
             */
            std::string _username;
    };

    /**
     * @brief Overload the << operator for LobbyPlayerJoinedEvent
     *
     * @param os The output stream
     * @param event The LobbyPlayerJoinedEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyPlayerJoinedEvent &event) -> std::ostream &;
}
