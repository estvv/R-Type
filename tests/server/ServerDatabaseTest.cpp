/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerDatabaseTest
*/

#include "managers/ServerDatabase.hpp"
#include <filesystem>
#include <gtest/gtest.h>

class ServerDatabaseTest : public ::testing::Test
{
    protected:
        std::string dbPath = "test_db.sqlite";
        server::managers::ServerDatabase db;

        void SetUp() override
        {
            if (std::filesystem::exists(dbPath)) {
                std::filesystem::remove(dbPath);
            }
            db.init(dbPath);
        }

        void TearDown() override
        {
            db.close();
            if (std::filesystem::exists(dbPath)) {
                std::filesystem::remove(dbPath);
            }
        }
};

TEST_F(ServerDatabaseTest, NewPlayerHasZeroStats)
{
    std::string playerName = "NewPlayer";
    auto stats = db.getPlayerStats(playerName);

    EXPECT_EQ(stats.name, playerName);
    EXPECT_EQ(stats.gamesPlayed, 0);
    EXPECT_EQ(stats.gamesWon, 0);
    EXPECT_EQ(stats.gamesLost, 0);
}

TEST_F(ServerDatabaseTest, RegisterWin)
{
    std::string playerName = "Winner";

    db.registerGameResult(playerName, true);
    auto stats = db.getPlayerStats(playerName);

    EXPECT_EQ(stats.gamesPlayed, 1);
    EXPECT_EQ(stats.gamesWon, 1);
    EXPECT_EQ(stats.gamesLost, 0);
}

TEST_F(ServerDatabaseTest, RegisterLoss)
{
    std::string playerName = "Loser";

    db.registerGameResult(playerName, false);
    auto stats = db.getPlayerStats(playerName);

    EXPECT_EQ(stats.gamesPlayed, 1);
    EXPECT_EQ(stats.gamesWon, 0);
    EXPECT_EQ(stats.gamesLost, 1);
}

TEST_F(ServerDatabaseTest, AccumulateStats)
{
    std::string playerName = "Veteran";

    db.registerGameResult(playerName, true);  // Win 1
    db.registerGameResult(playerName, false); // Loss 1
    db.registerGameResult(playerName, true);  // Win 2

    auto stats = db.getPlayerStats(playerName);

    EXPECT_EQ(stats.gamesPlayed, 3);
    EXPECT_EQ(stats.gamesWon, 2);
    EXPECT_EQ(stats.gamesLost, 1);
}
