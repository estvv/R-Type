/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Lobby
*/

#pragma once

#include <cstdint>
#include <set>
#include <string>
#include "network/Endpoint.hpp"

namespace server::managers
{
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
             * @param password Password for the lobby (optional)
             */
            Lobby(uint32_t id, uint32_t ownerId, const uint8_t &maxPlayers, const std::string &name, const std::string &password = "");

            /**
             * @brief Add a player to the lobby
             *
             * @param endpoint The endpoint of the player to add
             */
            auto addPlayer(const game::network::Endpoint &endpoint) -> void;

            /**
             * @brief Remove a player from the lobby
             *
             * @param endpoint The endpoint of the player to remove
             */
            auto removePlayer(const game::network::Endpoint &endpoint) -> void;

            /**
             * @brief Check if a player is in the lobby
             *
             * @param endpoint The endpoint of the player to check
             * @return true if the player is in the lobby, false otherwise
             */
            auto hasPlayer(const game::network::Endpoint &endpoint) const -> bool;

            /**
             * @brief Get the set of players in the lobby
             *
             * @return The set of players in the lobby
             */
            auto getPlayers() const -> const std::set<game::network::Endpoint> &;

            /**
             * @brief Get the unique identifier of the lobby
             *
             * @return The unique identifier of the lobby
             */
            auto getId() const -> uint32_t;

            /**
             * @brief Get the Network ID of the lobby owner
             *
             * @return The owner's network ID
             */
            auto getOwnerId() const -> uint32_t;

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
            auto getMaxPlayers() const -> uint8_t;

            /**
             * @brief Get the name of the lobby
             *
             * @return The name of the lobby
             */
            auto getName() const -> const std::string &;

            /**
             * @brief Set the password of the lobby
             *
             */
            auto setPassword(const std::string &password) -> void;

            /**
             * @brief Get the password of the lobby
             *
             * @return The password of the lobby
             */
            auto getPassword() const -> const std::string &;

            /**
             * @brief Check if the lobby is public (no password)
             *
             * @return true if the lobby is public, false otherwise
             */
            auto isPublic() const -> bool;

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
             * @brief Password for the lobby (if any)
             */
            std::string _password;

            /**
             * @brief Set of players in the lobby
             */
            std::set<game::network::Endpoint> _players;
    };
}
