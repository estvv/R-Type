/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Position
*/

#pragma once

#include "math/Point2D.hpp"

namespace rtype::components
{
    /**
     * @brief Represents the position of a game entity
     */
    class Position
    {
        public:
            /**
             * @brief Construct a new Position object
             *
             * @param x new x position
             * @param y new y position
             */
            Position(const engine::math::Point2D &point);

            /**
             * @brief Construct a new Position object
             *
             * @param x new x position
             * @param y new y position
             */
            Position(float x, float y);

            /**
             * @brief Destroy the Position object
             */
            ~Position() = default;

            /**
             * @brief Construct a new Position object
             *
             * @param other the Position to copy
             */
            Position(const Position &other) = default;

            /**
             * @brief Construct a new Position object
             *
             * @param other the Position to move
             */
            Position(Position &&other) noexcept = default;

            /**
             * @brief Assignment operator
             *
             * @param other the Position to copy
             * @return Position&
             */
            auto operator=(const Position &other) -> Position &;

            /**
             * @brief Assignment operator
             *
             * @param other the Position to move
             * @return Position&
             */
            auto operator=(Position &&other) noexcept -> Position &;

            /**
             * @brief Equality operator
             *
             * @param other the Position to compare
             * @return true if the positions are equal
             * @return false if the positions are not equal
             */
            auto operator==(const Position &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other the Position to compare
             * @return true if the positions are not equal
             * @return false if the positions are equal
             */
            auto operator!=(const Position &other) const noexcept -> bool;

            /**
             * @brief Get the X object
             *
             * @return position x
             */
            auto getX(void) const noexcept -> float;

            /**
             * @brief Get the Y object
             *
             * @return position y
             */
            auto getY(void) const noexcept -> float;

            /**
             * @brief Get the Pos object
             *
             * @return position as Point2D
             */
            auto getPos(void) const noexcept -> engine::math::Point2D;

            /**
             * @brief Set the X object
             *
             * @param x new x position
             */
            auto setX(float x) -> void;

            /**
             * @brief Set the Y object
             *
             * @param y new y position
             */
            auto setY(float y) -> void;

            /**
             * @brief Get the Pos object
             *
             * @return position as Point2D
             */
            auto setPos(const engine::math::Point2D &point) -> void;

        private:
            engine::math::Point2D _point;
    };
}
