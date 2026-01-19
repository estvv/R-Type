/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PlayerStats
*/

#pragma once

#include <string>

namespace rtype::components
{
    /**
     * @brief Component storing game statistics for a player
     */
    struct PlayerStats
    {
        public:
            /**
             * @brief Number of power-ups collected by the player
             */
            int powerUpsTaken = 0;

            /**
             * @brief Total number of bullets fired by the player
             */
            int bulletsFired = 0;

            /**
             * @brief Number of bullets that successfully hit an enemy
             */
            int bulletsHit = 0;

            /**
             * @brief Flag indicating if the player won the game
             */
            bool isWin = false;

            /**
             * @brief Username of the player
             */
            std::string username;
    };
}
