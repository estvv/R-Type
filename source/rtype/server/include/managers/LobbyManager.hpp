/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyManager
*/

#pragma once

#include <map>
#include <memory>
#include "managers/Lobby.hpp"
#include "managers/ServerDatabase.hpp"

namespace server::managers
{

    class LobbyManager
    {
        public:
            LobbyManager(const std::shared_ptr<ServerDatabase> &database);

            /**
             * @brief Create a new lobby
             *
             * @param ownerId The network ID of the creator
             * @param maxPlayers The maximum number of players
             * @param name The name of the lobby
             * @return The unique identifier of the created lobby
             */
            auto createLobby(uint32_t ownerId, const uint8_t &maxPlayers, const std::string &name) -> uint32_t;

            /**
             * @brief Delete a lobby by its unique identifier
             *
             * @param id The unique identifier of the lobby to delete
             * @return true if the lobby was deleted, false if it did not exist
             */
            auto deleteLobby(uint32_t id) -> bool;

            /**
             * @brief Get a lobby by its unique identifier
             *
             * @param id The unique identifier of the lobby
             * @return A shared pointer to the lobby, or nullptr if it does not exist
             */
            auto getLobby(uint32_t id) -> std::shared_ptr<Lobby>;

            /**
             * @brief Get all lobbies
             *
             * @return A constant reference to the map of lobbies
             */
            auto getLobbies(void) -> const std::map<uint32_t, std::shared_ptr<Lobby>> &;

            /**
             * @brief Get a lobby by a player's endpoint
             *
             * @param endpoint The endpoint of the player
             * @return A shared pointer to the lobby the player is in, or nullptr if the player is not in any lobby
             */
            auto getLobbyByPlayer(const game::network::Endpoint &endpoint) -> std::shared_ptr<Lobby>;

            /**
             * @brief Clean up finished lobbies
             */
            auto cleanupFinishedLobbies(void) -> void;

        private:
            /**
             * @brief The next unique identifier to assign to a new lobby
             */
            uint32_t _nextLobbyId = 1;

            /**
             * @brief Map of lobby unique identifiers to Lobby instances
             */
            std::map<uint32_t, std::shared_ptr<Lobby>> _lobbies;

            /**
             * @brief The server database
             */
            std::shared_ptr<ServerDatabase> _database;
    };
}
