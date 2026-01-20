/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Lobby
*/

#pragma once

#include <atomic>
#include <cstdint>
#include <map>
#include <memory>
#include <string>
#include <thread>

#include "network/Endpoint.hpp"

#include "core/GameEngine.hpp"
#include "managers/LobbyNetworkHandler.hpp"
#include "managers/SceneManager.hpp"
#include "managers/ServerDatabase.hpp"
#include "network/handlers/ServerHandler.hpp"

namespace server::managers
{
    /**
     * @brief Structure holding player information within a lobby
     */
    struct PlayerInfo
    {
        public:
            game::network::Endpoint endpoint;
            std::string username;
            bool isReady;
    };

    class Lobby
    {
        public:
            /**
             * @brief Construct a new Lobby object
             *
             * @param id Unique identifier for the lobby
             * @param ownerId Network ID of the lobby owner
             * @param maxPlayers Maximum number of players
             * @param name Name of the lobby
             * @param database The server database
             */
            Lobby(uint32_t id, uint32_t ownerId, uint8_t maxPlayers, const std::string &name, const std::shared_ptr<ServerDatabase> &database);

            /**
             * @brief Destroy the Lobby object
             */
            ~Lobby();

            /**
             * @brief Broadcast a packet to all players in the lobby
             *
             * @param handler The server handler to send packets
             * @param packet The packet to send
             * @param excludeId Network ID to exclude from broadcast (0 to send to everyone)
             */
            auto broadcast(const std::shared_ptr<game::network::handlers::ServerHandler> &handler, const game::network::Packet &packet, uint32_t excludeId = 0) -> void;

            /**
             * @brief Add a player to the lobby
             *
             * @param networkId The network ID of the player
             * @param endpoint The endpoint of the player
             * @param username The username of the player
             */
            auto addPlayer(uint32_t networkId, const game::network::Endpoint &endpoint, const std::string &username) -> void;

            /**
             * @brief Remove a player from the lobby
             *
             * @param networkId The network ID of the player to remove
             */
            auto removePlayer(uint32_t networkId) -> void;

            /**
             * @brief Check if a player is in the lobby
             *
             * @param networkId The network ID of the player
             * @return true if found, false otherwise
             */
            auto hasPlayer(uint32_t networkId) const -> bool;

            /**
             * @brief Get a specific player's info
             *
             * @param networkId The network ID
             * @return The PlayerInfo structure
             */
            auto getPlayer(uint32_t networkId) const -> PlayerInfo;

            /**
             * @brief Get all players in the lobby
             *
             * @return Map of NetworkID -> PlayerInfo
             */
            auto getPlayers(void) const -> const std::map<uint32_t, PlayerInfo> &;

            /**
             * @brief Set a player's ready state
             *
             * @param networkId The network ID
             * @param isReady The new ready state
             */
            auto setPlayerReady(uint32_t networkId, bool isReady) -> void;

            /**
             * @brief Check if all players in the lobby are ready
             *
             * @return true if all players are ready, false otherwise
             */
            auto areAllPlayersReady(void) const -> bool;

            /**
             * @brief Get current number of players
             *
             * @return current number of players
             */
            auto getPlayerCount(void) const -> uint8_t;

            /**
             * @brief Get the unique identifier of the lobby
             *
             * @return The unique identifier of the lobby
             */
            auto getId(void) const -> uint32_t;

            /**
             * @brief Get the Network ID of the lobby owner
             *
             * @return The owner's network ID
             */
            auto getOwnerId(void) const -> uint32_t;

            /**
             * @brief Set the Network ID of the lobby owner
             *
             * @param ownerId The new owner's network ID
             */
            auto setOwnerId(uint32_t ownerId) -> void;

            /**
             * @brief Set the maximum number of players in the lobby
             *
             * @param maxPlayers The maximum number of players
             */
            auto setMaxPlayers(uint8_t maxPlayers) -> void;

            /**
             * @brief Get the maximum number of players in the lobby
             *
             * @return The maximum number of players
             */
            auto getMaxPlayers(void) const -> uint8_t;

            /**
             * @brief Get the name of the lobby
             *
             * @return The name of the lobby
             */
            auto getName(void) const -> const std::string &;

            /**
             * @brief Check if the lobby is full
             *
             * @return true if the lobby is full, false otherwise
             */
            auto isFull(void) const -> bool;

            /**
             * @brief Start the game in the lobby
             *
             * @param mainServer The main server handler
             */
            auto startGame(const std::shared_ptr<game::network::handlers::ServerHandler> &mainServer) -> void;

            /**
             * @brief Stop the game in the lobby
             */
            auto stopGame(void) -> void;

            /**
             * @brief Get the lobby network handler
             *
             * @return Shared pointer to the lobby network handler
             */
            auto getNetworkHandler(void) const -> std::shared_ptr<LobbyNetworkHandler>;

            /**
             * @brief Check if the game is running
             *
             * @return true if running, false otherwise
             */
            auto isGameRunning(void) const -> bool;

            /**
             * @brief Check if the game is finished
             *
             * @return true if finished, false otherwise
             */
            auto isFinished(void) const -> bool;

        private:
            /**
             * @brief Unique identifier for the lobby
             */
            uint32_t _id;

            /**
             * @brief Network ID of the lobby owner
             */
            uint32_t _ownerId;

            /**
             * @brief Maximum number of players
             */
            uint8_t _maxPlayers;

            /**
             * @brief Name of the lobby
             */
            std::string _name;

            /**
             * @brief The tick rate of the game loop
             */
            uint8_t _tickRate = 64;

            /**
             * @brief Map of NetworkID -> PlayerInfo
             */
            std::map<uint32_t, PlayerInfo> _players;

            /**
             * @brief The game engine for the lobby
             */
            std::shared_ptr<game::core::GameEngine> _gameEngine;

            /**
             * @brief The network handler for the lobby
             */
            std::shared_ptr<LobbyNetworkHandler> _networkHandler;

            /**
             * @brief The thread running the game loop
             */
            std::thread _gameThread;

            /**
             * @brief Flag indicating if the game is running
             */
            std::atomic<bool> _isRunning;

            /**
             * @brief Flag indicating if the game is finished
             */
            std::atomic<bool> _isFinished;

            /**
             * @brief The server database
             */
            std::shared_ptr<ServerDatabase> _database;

            /**
             * @brief Stats of players who died during the game
             */
            std::vector<std::pair<std::string, MatchStats>> _deadPlayersStats;
    };
}
