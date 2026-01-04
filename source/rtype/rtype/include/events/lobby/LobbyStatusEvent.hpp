/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyStatusEvent
*/

#pragma once

#include <ostream>
#include <string>
#include <vector>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyStatusEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Status Event object
             *
             * @param origin The origin of the event
             * @param lobbyId The ID of the lobby
             * @param lobbyName The name of the lobby
             * @param isPrivate Whether the lobby is private or not
             * @param ownerNetworkId The network ID of the lobby owner
             * @param currentPlayers The current number of players in the lobby
             */
            LobbyStatusEvent(enums::EventOrigin origin, uint32_t lobbyId, std::string lobbyName, bool isPrivate, uint32_t ownerNetworkId, uint8_t currentPlayers);

            /**
             * @brief Destroy the Lobby Join Ack Event object
             */
            ~LobbyStatusEvent() = default;

            /**
             * @brief Get the Lobby ID object
             *
             * @return The ID of the lobby
             */
            auto getLobbyId(void) const -> uint8_t;

            /**
             * @brief Get the Lobby Name object
             *
             * @return The Name of the lobby
             */
            auto getLobbyName(void) const -> std::string;

            /**
             * @brief Tell if the lobby is private
             *
             * @return true If the lobby is private
             * @return false If the lobby is public
             */
            auto isPrivate(void) const -> bool;

            /**
             * @brief Get the Owner Network ID object
             *
             * @return The network ID of the lobby owner
             */
            auto getOwnerNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Current Players object
             *
             * @return The current number of players in the lobby
             */
            auto getCurrentPlayers(void) const -> uint8_t;

            /**
             * @brief Set the Lobby ID object
             *
             * @param lobbyId The ID of the lobby
             */
            auto setLobbyId(uint32_t lobbyId) -> void = delete;

            /**
             * @brief Set the Name object
             *
             * @param name The name of the lobby
             */
            auto setLobbyName(const std::string &name) -> void = delete;

            /**
             * @brief Set the Is Private object
             *
             * @param isPrivate Whether the lobby is private or not
             */
            auto setIsPrivate(bool isPrivate) -> void = delete;

            /**
             * @brief Set the Owner Network ID object
             *
             * @param ownerNetworkId The network ID of the lobby owner
             */
            auto setOwnerNetworkId(uint32_t ownerNetworkId) -> void = delete;

            /**
             * @brief Set the Current Players object
             *
             * @param currentPlayers The current number of players in the lobby
             */
            auto setCurrentPlayers(uint8_t currentPlayers) -> void = delete;

        private:
            /**
             * @brief The ID of the lobby
             */
            uint8_t _lobbyId;

            /**
             * @brief The name of the lobby
             */
            std::string _lobbyName;

            /**
             * @brief Whether the lobby is private or not
             */
            bool _isPrivate;

            /**
             * @brief The network ID of the lobby owner
             */
            uint32_t _ownerNetworkId;

            /**
             * @brief The current number of players in the lobby
             */
            uint8_t _currentPlayers;
    };

    /**
     * @brief Overload the << operator for LobbyStatusEvent
     *
     * @param os The output stream
     * @param event The LobbyStatusEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyStatusEvent &event) -> std::ostream &;
}
