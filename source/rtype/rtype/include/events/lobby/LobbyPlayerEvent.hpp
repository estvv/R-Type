/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyPlayerEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "enums/LobbyPlayerStatus.hpp"
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyPlayerEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Player Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID
             * @param status The status of the player
             * @param username The username of the player
             */
            LobbyPlayerEvent(enums::EventOrigin origin, uint32_t networkId, enums::LobbyPlayerStatus status, const std::string &username);

            /**
             * @brief Destroy the Lobby Player Event object
             */
            ~LobbyPlayerEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Status object
             *
             * @return The status of the player
             */
            auto getStatus(void) const -> enums::LobbyPlayerStatus;

            /**
             * @brief Get the Username object
             *
             * @return The username of the player
             */
            auto getUsername(void) const -> const std::string &;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Status object
             *
             * @param status The status of the player
             */
            auto setStatus(enums::LobbyPlayerStatus status) -> void = delete;

            /**
             * @brief Set the Username object
             *
             * @param username The username of the player
             */
            auto setUsername(const std::string &username) -> void = delete;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;

            /**
             * @brief The status of the player
             */
            enums::LobbyPlayerStatus _status;

            /**
             * @brief The username of the player
             */
            std::string _username;
    };

    /**
     * @brief Overload the << operator for LobbyPlayerEvent
     *
     * @param os The output stream
     * @param event The LobbyPlayerEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyPlayerEvent &event) -> std::ostream &;
}
