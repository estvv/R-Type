/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Velocity
*/

#pragma once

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
            Velocity(float vx, float vy);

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
            auto getVx(void) const -> float;

            /**
             * @brief Get the Vy object
             *
             * @return velocity y
             */
            auto getVy(void) const -> float;

            /**
             * @brief Get the Dx object
             *
             * @return float
             */
            auto getDx(void) const -> float;

            /**
             * @brief Get the Dy object
             *
             * @return float
             */
            auto getDy(void) const -> float;

            /**
             * @brief Set the Vx object
             *
             * @param vx new x velocity
             */
            auto setVx(float vx) -> void;

            /**
             * @brief Set the Vy object
             *
             * @param vy new y velocity
             */
            auto setVy(float vy) -> void;

            /**
             * @brief Set the Dx object
             *
             * @param dx new delta x
             */
            auto setDx(float dx) -> void;

            /**
             * @brief Set the Dy object
             *
             * @param dy new delta y
             */
            auto setDy(float dy) -> void;

        private:
            /**
             * @brief x velocity
             */
            float _vx;

            /**
             * @brief y velocity
             */
            float _vy;

            /**
             * @brief delta x
             */
            float _dx;

            /**
             * @brief delta y
             */
            float _dy;
    };
}
