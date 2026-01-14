/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerDatabase
*/

#pragma once

#include "ADatabase.hpp"

namespace server::managers
{
    struct PlayerStats
    {
        public:
            std::string name;
            int gamesPlayed;
            int gamesWon;
            int gamesLost;
    };

    class ServerDatabase : public ADatabase
    {
        public:
            /**
             * @brief Initialize the server database
             * @param path The path to the SQLite database file
             */
            auto init(const std::string &path) -> void override;

            /**
             * @brief Register a game result for a player
             * @param playerName The name of the player
             * @param isWin True if the player won, false otherwise
             */
            auto registerGameResult(const std::string &playerName, bool isWin) -> void;

            /**
             * @brief Get stats for a specific player
             * @param playerName The name of the player
             * @return PlayerStats structure containing the stats
             */
            auto getPlayerStats(const std::string &playerName) -> PlayerStats;

        private:
            /**
             * @brief Create necessary tables in the database
             */
            auto _createTables(void) -> void;
    };
}
