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
            // Ensure clean state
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
    EXPECT_EQ(stats.powerUpsTaken, 0);
    EXPECT_EQ(stats.bulletsFired, 0);
    EXPECT_EQ(stats.bulletsHit, 0);
    EXPECT_FLOAT_EQ(stats.getAccuracy(), 0.0F);
}

TEST_F(ServerDatabaseTest, RegisterWinWithStats)
{
    std::string playerName = "Winner";
    server::managers::MatchStats matchStats{.isWin = true, .powerUpsTaken = 5, .bulletsFired = 100, .bulletsHit = 80};

    db.registerGameResult(playerName, matchStats);
    auto stats = db.getPlayerStats(playerName);

    EXPECT_EQ(stats.gamesPlayed, 1);
    EXPECT_EQ(stats.gamesWon, 1);
    EXPECT_EQ(stats.gamesLost, 0);
    EXPECT_EQ(stats.powerUpsTaken, 5);
    EXPECT_EQ(stats.bulletsFired, 100);
    EXPECT_EQ(stats.bulletsHit, 80);
    EXPECT_FLOAT_EQ(stats.getAccuracy(), 80.0F);
}

TEST_F(ServerDatabaseTest, RegisterLossWithStats)
{
    std::string playerName = "Loser";
    server::managers::MatchStats matchStats{.isWin = false, .powerUpsTaken = 2, .bulletsFired = 50, .bulletsHit = 10};

    db.registerGameResult(playerName, matchStats);
    auto stats = db.getPlayerStats(playerName);

    EXPECT_EQ(stats.gamesPlayed, 1);
    EXPECT_EQ(stats.gamesWon, 0);
    EXPECT_EQ(stats.gamesLost, 1);
    EXPECT_EQ(stats.powerUpsTaken, 2);
    EXPECT_EQ(stats.bulletsFired, 50);
    EXPECT_EQ(stats.bulletsHit, 10);
    EXPECT_FLOAT_EQ(stats.getAccuracy(), 20.0F);
}

TEST_F(ServerDatabaseTest, AccumulateStats)
{
    std::string playerName = "Veteran";

    // Game 1: Win, 3 PU, 10/10 shots
    db.registerGameResult(playerName, {.isWin = true, .powerUpsTaken = 3, .bulletsFired = 10, .bulletsHit = 10});
    // Game 2: Loss, 0 PU, 10/20 shots
    db.registerGameResult(playerName, {.isWin = false, .powerUpsTaken = 0, .bulletsFired = 20, .bulletsHit = 10});

    auto stats = db.getPlayerStats(playerName);

    EXPECT_EQ(stats.gamesPlayed, 2);
    EXPECT_EQ(stats.gamesWon, 1);
    EXPECT_EQ(stats.gamesLost, 1);
    EXPECT_EQ(stats.powerUpsTaken, 3);
    EXPECT_EQ(stats.bulletsFired, 30);
    EXPECT_EQ(stats.bulletsHit, 20);
    EXPECT_FLOAT_EQ(stats.getAccuracy(), (20.0F / 30.0F) * 100.0F);
}
