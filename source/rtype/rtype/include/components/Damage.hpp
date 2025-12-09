/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Damage
*/

#pragma once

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
            Damage(int damageAmount);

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
            Damage(Damage &&other) noexcept = default;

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
             * @brief Equality operator
             *
             * @param other The Damage to compare
             * @return true if equal, false otherwise
             */
            auto operator==(const Damage &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other The Damage to compare
             * @return true if not equal, false otherwise
             */
            auto operator!=(const Damage &other) const noexcept -> bool;

            /**
             * @brief Get the Damage Amount object
             *
             * @return int
             */
            auto getDamageAmount(void) const -> int;

            /**
             * @brief Set the Damage Amount object
             *
             * @param damageAmount int
             */
            auto setDamageAmount(int damageAmount) -> void;

        private:
            /**
             * @brief The amount of damage
             */
            int _damageAmount;
    };
}
