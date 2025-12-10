/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MoveEntityEvent.hpp
*/

#pragma once

#include "math/Point2D.hpp"

namespace rtype::events
{
    class MoveEntityEvent
    {
        public:
            /**
             * @brief Construct a new MoveEntity Event object
             *
             * @param x x value
             * @param y y value
             */
            MoveEntityEvent(float x, float y);

            /**
             * @brief Destroy the MoveEntity Event object
             */
            ~MoveEntityEvent() = default;

            /**
             * @brief Get the Position object
             *
             * @return The Point2D object
             */
            auto getPosition(void) const -> engine::math::Point2D;

            /**
             * @brief Set the Position object
             *
             * @param position Point2D
             */
            auto setPosition(engine::math::Point2D position) -> void;

        private:
            /**
             * @brief The Point2D object
             */
            engine::math::Point2D _position;
    };
}
