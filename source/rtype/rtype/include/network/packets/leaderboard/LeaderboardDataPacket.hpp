/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LeaderboardDataPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LeaderboardDataPacket
    {
        public:
            char playerName[32];
            int gamesPlayed;
            int gamesWon;
            int gamesLost;
            int bulletsFired;
            int bulletsHit;
            float winRate;
            float accuracy;
            int rank;
    };
}
