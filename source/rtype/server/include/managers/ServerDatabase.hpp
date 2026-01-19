/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ServerDatabase
*/

#pragma once

#include "ADatabase.hpp"

namespace server::managers
{
    struct MatchStats
    {
        public:
            bool isWin;
            int powerUpsTaken;
            int bulletsFired;
            int bulletsHit;
    };

    struct PlayerStats
    {
        public:
            std::string name;
            int gamesPlayed;
            int gamesWon;
            int gamesLost;
            int powerUpsTaken;
            int bulletsFired;
            int bulletsHit;

            [[nodiscard]] auto getAccuracy() const -> float
            {
                if (bulletsFired == 0) {
                    return 0.0F;
                }
                return (static_cast<float>(bulletsHit) / static_cast<float>(bulletsFired)) * 100.0F;
            }

            [[nodiscard]] auto getWinRate() const -> float
            {
                if (gamesPlayed == 0) {
                    return 0.0F;
                }
                return (static_cast<float>(gamesWon) / static_cast<float>(gamesPlayed)) * 100.0F;
            }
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
             * @param stats The statistics for the match
             */
            auto registerGameResult(const std::string &playerName, const MatchStats &stats) -> void;

            /**
             * @brief Get stats for a specific player
             * @param playerName The name of the player
             * @return PlayerStats structure containing the stats
             */
            auto getPlayerStats(const std::string &playerName) -> PlayerStats;

            /**
             * @brief Get stats for all players
             * @return Vector of PlayerStats structures
             */
            auto getAllPlayerStats(void) -> std::vector<PlayerStats>;

        private:
            /**
             * @brief Create necessary tables in the database
             */
            auto _createTables(void) -> void;
    };
}
