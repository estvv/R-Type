/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Parallax Component
*/

#pragma once

#include "math/Vector2D.hpp"

namespace graphic::components
{
    class Parallax
    {
        public:
            /**
             * @brief Construct a new Parallax object
             *
             * @param x The x velocity of the parallax
             * @param y The y velocity of the parallax
             * @param limitX The x limit of the parallax
             * @param limitY The y limit of the parallax
             */
            Parallax(float x, float y, int limitX = 0, int limitY = 0);

            /**
             * @brief Construct a new Parallax object (copy constructor)
             *
             * @param parallax The parallax to copy
             */
            Parallax(const Parallax &parallax) = default;

            /**
             * @brief Construct a new Parallax object (move constructor)
             *
             * @param parallax The parallax to move
             */
            Parallax(Parallax &&parallax) noexcept;

            /**
             * @brief Destroy the Parallax object
             */
            ~Parallax() = default;

            /**
             * @brief Assign a Parallax object (copy assignment)
             *
             * @param parallax The parallax to copy
             * @return Reference to the assigned Parallax object
             */
            auto operator=(const Parallax &parallax) -> Parallax &;

            /**
             * @brief Assign a Parallax object (move assignment)
             *
             * @param parallax The parallax to move
             * @return Reference to the assigned Parallax object
             */
            auto operator=(Parallax &&parallax) noexcept -> Parallax &;

            /**
             * @brief Get the Velocity object
             *
             * @return engine::math::Vector2D<float> The velocity of the parallax
             */
            auto getVelocity(void) const -> engine::math::Vector2D<float>;

            /**
             * @brief Get the Current object
             *
             * @return engine::math::Vector2D<float> The current position of the parallax
             */
            auto getCurrent(void) const -> engine::math::Vector2D<float>;

            /**
             * @brief Get the Limit object
             *
             * @return engine::math::Vector2D<int> The limit of the parallax
             */
            auto getLimit(void) const -> engine::math::Vector2D<int>;

            /**
             * @brief Set the Velocity object
             *
             * @param velocity The new velocity of the parallax
             */
            auto setVelocity(const engine::math::Vector2D<float> &velocity) -> void;

            /**
             * @brief Set the Current object
             *
             * @param current The new current position of the parallax
             */
            auto setCurrent(const engine::math::Vector2D<float> &current) -> void;

            /**
             * @brief Set the Limit object
             *
             * @param limit The new limit of the parallax
             */
            auto setLimit(const engine::math::Vector2D<int> &limit) -> void;

        private:
            /**
             * @brief The velocity of the parallax
             */
            engine::math::Vector2D<float> _velocity;

            /**
             * @brief The current position of the parallax
             */
            engine::math::Vector2D<float> _current;

            /**
             * @brief The limit of the parallax
             */
            engine::math::Vector2D<int> _limit;
    };
}
