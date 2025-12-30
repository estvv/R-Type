/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Velocity
*/

#pragma once

#include <cstdint>

namespace rtype::components
{
    /**
     * @brief Represents the velocity of a game entity
     */
    class Velocity
    {
        public:
            /**
             * @brief Construct a new Velocity object
             *
             * @param vx new x velocity
             * @param vy new y velocity
             */
            Velocity(int8_t vx, int8_t vy);

            /**
             * @brief Destroy the Velocity object
             */
            ~Velocity() = default;

            /**
             * @brief Construct a new Velocity object
             *
             * @param other the Velocity to copy
             */
            Velocity(const Velocity &other) = default;

            /**
             * @brief Construct a new Velocity object
             *
             * @param other the Velocity to move
             */
            Velocity(Velocity &&other) noexcept = default;

            /**
             * @brief Assignment operator
             *
             * @param other the Velocity to copy
             * @return Velocity&
             */
            auto operator=(const Velocity &other) -> Velocity &;

            /**
             * @brief Assignment operator
             *
             * @param other the Velocity to move
             * @return Velocity&
             */
            auto operator=(Velocity &&other) noexcept -> Velocity &;

            /**
             * @brief Equality operator
             *
             * @param other the Velocity to compare
             * @return true if the velocities are equal
             * @return false otherwise
             */
            auto operator==(const Velocity &other) const -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other the Velocity to compare
             * @return true if the velocities are not equal
             * @return false if the velocities are equal
             */
            auto operator!=(const Velocity &other) const -> bool;

            /**
             * @brief Get the Vx object
             *
             * @return velocity x
             */
            auto getVx(void) const -> int8_t;

            /**
             * @brief Get the Vy object
             *
             * @return velocity y
             */
            auto getVy(void) const -> int8_t;

            /**
             * @brief Get the Dx object
             *
             * @return int8_t
             */
            auto getDx(void) const -> int8_t;

            /**
             * @brief Get the Dy object
             *
             * @return int8_t
             */
            auto getDy(void) const -> int8_t;

            /**
             * @brief Set the Vx object
             *
             * @param vx new x velocity
             */
            auto setVx(int8_t vx) -> void;

            /**
             * @brief Set the Vy object
             *
             * @param vy new y velocity
             */
            auto setVy(int8_t vy) -> void;

            /**
             * @brief Set the Dx object
             *
             * @param dx new delta x
             */
            auto setDx(int8_t dx) -> void;

            /**
             * @brief Set the Dy object
             *
             * @param dy new delta y
             */
            auto setDy(int8_t dy) -> void;

        private:
            /**
             * @brief x velocity
             */
            int8_t _vx;

            /**
             * @brief y velocity
             */
            int8_t _vy;

            /**
             * @brief delta x
             */
            int8_t _dx;

            /**
             * @brief delta y
             */
            int8_t _dy;
    };
}
