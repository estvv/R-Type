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
    struct PlayerInfo
    {
        public:
            uint32_t networkId;
            bool isReady;
            std::string name;
    };

    struct MessageInfo
    {
        public:
            uint32_t senderNetworkId;
            std::string message;
    };


    class LobbyStatusEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Join Ack Event object
             *
             * @param origin The origin of the event
             * @param ownerNetworkId The network ID of the lobby owner
             * @param lobbyId The ID of the joined lobby
             * @param currentPlayers The current number of players in the lobby
             * @param players The list of players in the lobby
             * @param messages The list of messages in the lobby
             */
            LobbyStatusEvent(enums::EventOrigin origin, uint32_t ownerNetworkId, uint8_t lobbyId, uint8_t currentPlayers, std::vector<PlayerInfo> players, std::vector<MessageInfo> messages);

            /**
             * @brief Destroy the Lobby Join Ack Event object
             */
            ~LobbyStatusEvent() = default;

            /**
             * @brief Get the Owner Network ID object
             *
             * @return The network ID of the lobby owner
             */
            auto getOwnerNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Lobby ID object
             *
             * @return The ID of the joined lobby
             */
            auto getLobbyId(void) const -> uint8_t;

            /**
             * @brief Get the Current Players object
             *
             * @return The current number of players in the lobby
             */
            auto getCurrentPlayers(void) const -> uint8_t;

            /**
             * @brief Get the Players object
             *
             * @return The list of players in the lobby
             */
            auto getPlayers(void) const -> const std::vector<PlayerInfo> &;

            /**
             * @brief Get the Messages object
             *
             * @return The list of messages in the lobby
             */
            auto getMessages(void) const -> const std::vector<MessageInfo> &;

            /**
             * @brief Set the Owner Network ID object
             *
             * @param ownerNetworkId The network ID of the lobby owner
             */
            auto setOwnerNetworkId(uint32_t ownerNetworkId) -> void = delete;

            /**
             * @brief Set the Lobby ID object
             *
             * @param lobbyId The ID of the joined lobby
             */
            auto setLobbyId(uint8_t lobbyId) -> void = delete;

            /**
             * @brief Set the Current Players object
             *
             * @param currentPlayers The current number of players in the lobby
             */
            auto setCurrentPlayers(uint8_t currentPlayers) -> void = delete;

            /**
             * @brief Set the Players object
             *
             * @param players The list of players in the lobby
             */
            auto setPlayers(std::vector<PlayerInfo> players) -> void = delete;

            /**
             * @brief Set the Messages object
             *
             * @param messages The list of messages in the lobby
             */
            auto setMessages(const std::vector<MessageInfo> &messages) -> void = delete;

        private:
            /**
             * @brief The status of the join request
             */
            uint8_t _status;

            /**
             * @brief The network ID of the lobby owner
             */
            uint32_t _ownerNetworkId;

            /**
             * @brief The ID of the joined lobby
             */
            uint8_t _lobbyId;

            /**
             * @brief The current number of players in the lobby
             */
            uint8_t _currentPlayers;

            /**
             * @brief The list of players in the lobby
             */
            std::vector<PlayerInfo> _players;

            /**
             * @brief The list of messages in the lobby
             */
            std::vector<MessageInfo> _messages;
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
