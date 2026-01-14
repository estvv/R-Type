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
                          "games_lost INTEGER DEFAULT 0"
                          ");";
        this->_execute(sql);
    }

    auto ServerDatabase::registerGameResult(const std::string &playerName, bool isWin) -> void
    {
        int winIncrement = isWin ? 1 : 0;
        int lostIncrement = isWin ? 0 : 1;

        std::string sql = "INSERT INTO player_stats (name, games_played, games_won, games_lost) "
                          "VALUES ('" +
                          playerName + "', 1, " + std::to_string(winIncrement) + ", " + std::to_string(lostIncrement) +
                          ") "
                          "ON CONFLICT(name) DO UPDATE SET "
                          "games_played = games_played + 1, "
                          "games_won = games_won + " +
                          std::to_string(winIncrement) +
                          ", "
                          "games_lost = games_lost + " +
                          std::to_string(lostIncrement) + ";";

        this->_execute(sql);
    }

    auto ServerDatabase::getPlayerStats(const std::string &playerName) -> PlayerStats
    {
        PlayerStats stats{playerName, 0, 0, 0};
        std::string sql = "SELECT games_played, games_won, games_lost FROM player_stats WHERE name = '" + playerName + "';";

        this->_query(sql, [&](sqlite3_stmt *stmt) {
            stats.gamesPlayed = sqlite3_column_int(stmt, 0);
            stats.gamesWon = sqlite3_column_int(stmt, 1);
            stats.gamesLost = sqlite3_column_int(stmt, 2);
        });

        return stats;
    }
}
