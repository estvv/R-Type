/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Velocity
*/

#pragma once

#include <cstdint>
#include "math/Vector2D.hpp"

namespace game::components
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
             * @brief Construct a new Velocity object
             *
             * @param v new velocity vector
             */
            Velocity(engine::math::Vector2D<float> v);

            /**
             * @brief Copy constructor
             *
             * @param other the Velocity to copy
             */
            Velocity(const Velocity &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other the Velocity to move
             */
            Velocity(Velocity &&other) noexcept;

            /**
             * @brief Destroy the Velocity object
             */
            ~Velocity() = default;

            /**
             * @brief Assignment operator
             *
             * @param other the Velocity to copy
             * @return The new Velocity object
             */
            auto operator=(const Velocity &other) -> Velocity &;

            /**
             * @brief Assignment operator
             *
             * @param other the Velocity to move
             * @return The new Velocity object
             */
            auto operator=(Velocity &&other) noexcept -> Velocity &;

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
             * @brief Get the V object
             *
             * @return velocity vector
             */
            auto getV(void) const -> engine::math::Vector2D<float>;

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
             * @brief Set the V object
             *
             * @param v new velocity vector
             */
            auto setV(const engine::math::Vector2D<float> &v) -> void;

        private:
            /**
             * @brief velocity vector
             */
            engine::math::Vector2D<float> _v;
    };
}
