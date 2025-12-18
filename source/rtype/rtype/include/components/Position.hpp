/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Position
*/

#pragma once

#include <cstdint>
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
            Position(const engine::math::Point2D<uint16_t> &point);

            /**
             * @brief Construct a new Position object
             *
             * @param x new x position
             * @param y new y position
             */
            Position(uint16_t x, uint16_t y);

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
            auto getX(void) const noexcept -> uint16_t;

            /**
             * @brief Get the Y object
             *
             * @return position y
             */
            auto getY(void) const noexcept -> uint16_t;

            /**
             * @brief Get the Pos object
             *
             * @return position as Point2D
             */
            auto getPosition(void) const noexcept -> engine::math::Point2D<uint16_t>;

            /**
             * @brief Set the X object
             *
             * @param x new x position
             */
            auto setX(uint16_t x) -> void;

            /**
             * @brief Set the Y object
             *
             * @param y new y position
             */
            auto setY(uint16_t y) -> void;

            /**
             * @brief Get the Pos object
             *
             * @return position as Point2D
             */
            auto setPosition(const engine::math::Point2D<uint16_t> &point) -> void;

        private:
            /**
             * @brief The position point
             */
            engine::math::Point2D<uint16_t> _point;
    };
}
