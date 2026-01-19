/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Damage
*/

#pragma once

#include <cstdint>

namespace rtype::components
{
    class Damage
    {
        public:
            /**
             * @brief Construct a new Damage object
             *
             * @param damageAmount The amount of damage
             */
            Damage(uint16_t damageAmount);

            /**
             * @brief Copy constructor
             *
             * @param other The Damage to copy
             */
            Damage(const Damage &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Damage to move
             */
            Damage(Damage &&other) noexcept;

            /**
             * @brief Get the Damage Amount
             *
             * @return The damage amount
             */
            ~Damage() = default;

            /**
             * @brief Assignment operator
             *
             * @param other
             * @return Damage&
             */
            auto operator=(const Damage &other) -> Damage &;

            /**
             * @brief Move assignment operator
             *
             * @param other
             * @return Damage&
             */
            auto operator=(Damage &&other) noexcept -> Damage &;

            /**
             * @brief Get the Damage Amount object
             *
             * @return The damage amount
             */
            auto getDamageAmount(void) const -> uint16_t;

            /**
             * @brief Set the Damage Amount object
             *
             * @param damageAmount The new damage amount
             */
            auto setDamageAmount(uint16_t damageAmount) -> void;

        private:
            /**
             * @brief The amount of damage
             */
            uint16_t _damageAmount;
    };
}
