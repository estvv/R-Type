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
            Velocity(int8_t vx, int8_t vy);

            /**
             * @brief Construct a new Velocity object
             *
             * @param v new velocity vector
             */
            Velocity(engine::math::Vector2D<int8_t> v);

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
            auto getVx(void) const -> int8_t;

            /**
             * @brief Get the Vy object
             *
             * @return velocity y
             */
            auto getVy(void) const -> int8_t;
            /**
             * @brief Get the V object
             *
             * @return velocity vector
             */
            auto getV(void) const -> engine::math::Vector2D<int8_t>;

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
             * @brief Set the V object
             *
             * @param v new velocity vector
             */
            auto setV(const engine::math::Vector2D<int8_t> &v) -> void;

        private:
            /**
             * @brief velocity vector
             */
            engine::math::Vector2D<int8_t> _v;
    };
}
