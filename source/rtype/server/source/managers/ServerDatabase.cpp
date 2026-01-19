/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerDatabase
*/

#include "managers/ServerDatabase.hpp"

namespace server::managers
{
    auto ServerDatabase::init(const std::string &path) -> void
    {
        ADatabase::init(path);
        this->_createTables();
    }

    auto ServerDatabase::_createTables(void) -> void
    {
        std::string sql = "CREATE TABLE IF NOT EXISTS player_stats ("
                          "name TEXT PRIMARY KEY, "
                          "games_played INTEGER DEFAULT 0, "
                          "games_won INTEGER DEFAULT 0, "
                          "games_lost INTEGER DEFAULT 0, "
                          "power_ups_taken INTEGER DEFAULT 0, "
                          "bullets_fired INTEGER DEFAULT 0, "
                          "bullets_hit INTEGER DEFAULT 0"
                          ");";
        this->_execute(sql);
    }

    auto ServerDatabase::registerGameResult(const std::string &playerName, const MatchStats &stats) -> void
    {
        int winIncrement = stats.isWin ? 1 : 0;
        int lostIncrement = stats.isWin ? 0 : 1;

        std::string sql = "INSERT INTO player_stats (name, games_played, games_won, games_lost, power_ups_taken, bullets_fired, bullets_hit) "
                          "VALUES ('" +
                          playerName + "', 1, " + std::to_string(winIncrement) + ", " + std::to_string(lostIncrement) + ", " + std::to_string(stats.powerUpsTaken) + ", " +
                          std::to_string(stats.bulletsFired) + ", " + std::to_string(stats.bulletsHit) +
                          ") "
                          "ON CONFLICT(name) DO UPDATE SET "
                          "games_played = games_played + 1, "
                          "games_won = games_won + " +
                          std::to_string(winIncrement) +
                          ", "
                          "games_lost = games_lost + " +
                          std::to_string(lostIncrement) +
                          ", "
                          "power_ups_taken = power_ups_taken + " +
                          std::to_string(stats.powerUpsTaken) +
                          ", "
                          "bullets_fired = bullets_fired + " +
                          std::to_string(stats.bulletsFired) +
                          ", "
                          "bullets_hit = bullets_hit + " +
                          std::to_string(stats.bulletsHit) + ";";

        this->_execute(sql);
    }

    auto ServerDatabase::getPlayerStats(const std::string &playerName) -> PlayerStats
    {
        PlayerStats stats{.name = playerName, .gamesPlayed = 0, .gamesWon = 0, .gamesLost = 0, .powerUpsTaken = 0, .bulletsFired = 0, .bulletsHit = 0};
        std::string sql = "SELECT games_played, games_won, games_lost, power_ups_taken, bullets_fired, bullets_hit FROM player_stats WHERE name = '" + playerName + "';";

        this->_query(sql, [&](sqlite3_stmt *stmt) -> void {
            stats.gamesPlayed = sqlite3_column_int(stmt, 0);
            stats.gamesWon = sqlite3_column_int(stmt, 1);
            stats.gamesLost = sqlite3_column_int(stmt, 2);
            stats.powerUpsTaken = sqlite3_column_int(stmt, 3);
            stats.bulletsFired = sqlite3_column_int(stmt, 4);
            stats.bulletsHit = sqlite3_column_int(stmt, 5);
        });

        return stats;
    }

    auto ServerDatabase::getAllPlayerStats(void) -> std::vector<PlayerStats>
    {
        std::vector<PlayerStats> allStats;
        std::string sql = "SELECT name, games_played, games_won, games_lost, power_ups_taken, bullets_fired, bullets_hit FROM player_stats;";

        this->_query(sql, [&](sqlite3_stmt *stmt) -> void {
            PlayerStats stats;
            stats.name = reinterpret_cast<const char *>(sqlite3_column_text(stmt, 0)); // NOLINT(cppcoreguidelines-pro-type-reinterpret-cast)
            stats.gamesPlayed = sqlite3_column_int(stmt, 1);
            stats.gamesWon = sqlite3_column_int(stmt, 2);
            stats.gamesLost = sqlite3_column_int(stmt, 3);
            stats.powerUpsTaken = sqlite3_column_int(stmt, 4);
            stats.bulletsFired = sqlite3_column_int(stmt, 5);
            stats.bulletsHit = sqlite3_column_int(stmt, 6);
            allStats.push_back(stats);
        });

        return allStats;
    }
}
