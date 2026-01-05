/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyDataEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyDataEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Data Event
             *
             * @param origin Origin of the event
             * @param targetNetworkId The client who requested the data
             * @param lobbyId The ID of the lobby
             * @param ownerId The owner network ID
             * @param name The lobby name
             * @param isPrivate Is the lobby password protected
             * @param currentPlayers Number of players in lobby
             */
            LobbyDataEvent(enums::EventOrigin origin, uint32_t targetNetworkId, uint32_t lobbyId, uint32_t ownerId, const std::string &name, bool isPrivate, uint8_t currentPlayers);

            ~LobbyDataEvent() = default;

            /**
             * @brief Get the Target Network Id object
             *
             * @return uint32_t The target network ID
             */
            auto getTargetNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Lobby Id object
             *
             * @return uint32_t The lobby ID
             */
            auto getLobbyId(void) const -> uint32_t;

            /**
             * @brief Get the Owner Id object
             *
             * @return uint32_t The owner network ID
             */
            auto getOwnerId(void) const -> uint32_t;

            /**
             * @brief Get the Name object
             *
             * @return const std::string& The lobby name
             */
            auto getName(void) const -> const std::string &;

            /**
             * @brief Get the Is Private object
             *
             * @return true if the lobby is password protected, false otherwise
             */
            auto isPrivate(void) const -> bool;

            /**
             * @brief Get the Current Players object
             *
             * @return uint8_t The number of players currently in the lobby
             */
            auto getCurrentPlayers(void) const -> uint8_t;

        private:
            /**
             * @brief The target network ID
             */
            uint32_t _targetNetworkId;

            /**
             * @brief The lobby ID
             */
            uint32_t _lobbyId;

            /**
             * @brief The owner network ID
             */
            uint32_t _ownerId;

            /**
             * @brief The lobby name
             */
            std::string _name;

            /**
             * @brief Is the lobby password protected
             */
            bool _isPrivate;

            /**
             * @brief The number of players currently in the lobby
             */
            uint8_t _currentPlayers;
    };

    /**
     * @brief Overload the << operator for LobbyDataEvent
     *
     * @param os The output stream
     * @param event The LobbyDataEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyDataEvent &event) -> std::ostream &;
}
