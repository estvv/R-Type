/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Position
*/

#pragma once

#include <cstdint>
#include "math/Point2D.hpp"

namespace engine::components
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
             * @brief Copy constructor
             *
             * @param other the Position to copy
             */
            Position(const Position &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other the Position to move
             */
            Position(Position &&other) noexcept;

            /**
             * @brief Destroy the Position object
             */
            ~Position() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other the Position to copy
             * @return Reference to the assigned Position object
             */
            auto operator=(const Position &other) -> Position &;

            /**
             * @brief Move assignment operator
             *
             * @param other the Position to move
             * @return Reference to the assigned Position object
             */
            auto operator=(Position &&other) noexcept -> Position &;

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
