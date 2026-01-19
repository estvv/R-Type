/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Life.hpp
*/

#pragma once

#include <cstdint>

namespace rtype::components
{
    class Life
    {
        public:
            /**
             * @brief Construct a new Life object
             *
             * @param health heath
             * @param maxHealth max health
             * @param invincibleTime invincible time
             * @param isDead is dead
             */
            Life(int16_t health, int16_t maxHealth, float invincibleTime);

            /**
             * @brief Destroy the Life object
             */
            ~Life() = default;

            /**
             * @brief Get the health object
             *
             * @return health
             */
            auto getHealth(void) const -> int16_t;

            /**
             * @brief Get the max health object
             *
             * @return maxHealth
             */
            auto getMaxHealth(void) const -> int16_t;

            /**
             * @brief Get the invincible time object
             *
             * @return invincibleTime
             */
            auto getInvincibleTime(void) const -> float;

            /**
             * @brief Set the health object
             *
             * @param health new health
             */
            auto setHealth(int16_t health) -> void;

            /**
             * @brief Set the max health object
             *
             * @param maxHealth new health
             */
            auto setMaxHealth(int16_t maxHealth) -> void;

            /**
             * @brief Set the invincible health object
             *
             * @param invincibleTime new invincible time
             */
            auto setInvincibleTime(float invincibleTime) -> void;

        private:
            /**
             * @brief health element
             */
            int16_t _health;

            /**
             * @brief max health element
             */
            int16_t _maxHealth;

            /**
             * @brief invincible time element
             */
            float _invincibleTime;
    };
}
