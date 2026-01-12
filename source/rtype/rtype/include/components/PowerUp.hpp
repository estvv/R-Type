/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** PowerUp
*/

#pragma once

#include <cstdint>

namespace rtype::components
{
    enum class PowerUpType : uint8_t
    {
        SPEED_BOOST = 0,
        WEAPON_UPGRADE = 1,
        HEAL = 2,
        DAMAGE_BOOST = 3,
        BIG_WEAPON = 4,
        AI_TRACKING = 5
    };

    class PowerUp
    {
        public:
            /**
             * @brief Construct a new Power Up object
             *
             * @param type The type of power-up
             * @param value The value of the effect
             */
            PowerUp(PowerUpType type, float value);

            /**
             * @brief Destroy the Power Up object
             */
            ~PowerUp() = default;

            /**
             * @brief Copy constructor
             *
             * @param other The PowerUp to copy
             */
            PowerUp(const PowerUp &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The PowerUp to move
             */
            PowerUp(PowerUp &&other) noexcept;

            /**
             * @brief Assignment operator
             *
             * @param other The PowerUp to copy
             * @return Reference to the updated PowerUp
             */
            auto operator=(const PowerUp &other) -> PowerUp &;

            /**
             * @brief Move assignment operator
             *
             * @param other The PowerUp to move
             * @return Reference to the updated PowerUp
             */
            auto operator=(PowerUp &&other) noexcept -> PowerUp &;

            /**
             * @brief Get the Type object
             *
             * @return PowerUpType
             */
            auto getType(void) const -> PowerUpType;

            /**
             * @brief Get the Value object
             *
             * @return float
             */
            auto getValue(void) const -> float;

        private:
            /**
             * @brief The type of power-up
             */
            PowerUpType _type;

            /**
             * @brief The value of the effect
             */
            float _value;
    };
}
