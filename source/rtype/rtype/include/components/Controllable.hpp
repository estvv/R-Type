/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Controllable
*/

#pragma once

namespace rtype::components
{
    /**
     * @brief Tag component for controllable entities
     */
    class Controllable
    {
        public:
            /**
             * @brief Construct a new Controllable object
             */
            Controllable() = default;

            /**
             * @brief Copy constructor
             *
             * @param other The Controllable to copy
             */
            Controllable(const Controllable &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Controllable to move
             */
            Controllable(Controllable &&other) = default;

            /**
             * @brief Destroy the Controllable object
             */
            ~Controllable() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Controllable to copy
             * @return Reference to the updated Controllable
             */
            auto operator=(const Controllable &other) -> Controllable & = default;

            /**
             * @brief Move assignment operator
             *
             * @param other The Controllable to move
             * @return Reference to the updated Controllable
             */
            auto operator=(Controllable &&other) noexcept -> Controllable & = default;
    };
}
