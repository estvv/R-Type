/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Life.hpp
*/

#pragma once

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
            Life(float health, float maxHealth, float invincibleTime, float lifeTime, bool isDead);

            /**
             * @brief Construct a new Life object with require values
             *
             * @param health heath
             * @param maxHealth max health
             */
            Life(float health, float maxHealth);

            /**
             * @brief Destroy the Life object
             */
            ~Life() = default;

            /**
             * @brief Construct a new Life object
             *
             * @param other the life to copy
             */
            Life(const Life &other) = default;

            /**
             * @brief Construct a new Life object
             *
             * @param other the life to move
             */
            Life(Life &&other) noexcept = default;

            /**
             * @brief Assignment operator
             *
             * @param other the life to copy
             * @return Life&
             */
            auto operator=(const Life &other) -> Life &;

            /**
             * @brief Assignment operator
             *
             * @param other the life to move
             * @return Life&
             */
            auto operator=(Life &&other) noexcept -> Life &;

            /**
             * @brief Equality operator
             *
             * @param other the Life to compare
             * @return true if the life are equal
             * @return false if the life are not equal
             */
            auto operator==(const Life &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other the Life to compare
             * @return true if the life are not equal
             * @return false if the life are equal
             */
            auto operator!=(const Life &other) const noexcept -> bool;

            /**
             * @brief Get the health object
             *
             * @return health
             */
            [[nodiscard]] auto getHealth(void) const noexcept -> float;

            /**
             * @brief Set the health object
             *
             * @param health new health
             */
            auto setHealth(float health) -> void;

            /**
             * @brief Get the max health object
             *
             * @return maxHealth
             */
            [[nodiscard]] auto getMaxHealth(void) const noexcept -> float;

            /**
             * @brief Set the max health object
             *
             * @param maxHealth new health
             */
            auto setMaxHealth(float maxHealth) -> void;

            /**
             * @brief Get the invincible time object
             *
             * @return invincibleTime
             */
            [[nodiscard]] auto getInvincibleTime(void) const noexcept -> float;

            /**
             * @brief Set the invincible health object
             *
             * @param invincibleTime new invincible time
             */
            auto setInvincibleTime(float invincibleTime) -> void;

            /**
             * @brief Get the life time object
             *
             * @return lifeTime
             */
            [[nodiscard]] auto getLifeTime(void) const noexcept -> float;

            /**
             * @brief Set the life health object
             *
             * @param lifeTime new life time
             */
            auto setLifeTime(float lifeTime) -> void;

            /**
             * @brief Get the is dead object
             *
             * @return isDead
             */
            [[nodiscard]] auto getIsDead(void) const noexcept -> bool;

            /**
             * @brief Set the is dead object
             *
             * @param isDead new isDead
             */
            auto setIsDead(bool isDead) -> void;

        private:
            /**
             * @brief health element
             */
            float _health;

            /**
             * @brief max health element
             */
            float _maxHealth;

            /**
             * @brief invincible time element
             */
            float _invincibleTime;

            /**
             * @brief life time element
             */
            float _lifeTime;

            /**
             * @brief is dead element
             */
            bool _isDead;
    };
}
