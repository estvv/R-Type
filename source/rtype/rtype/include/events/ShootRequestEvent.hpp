/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ShootRequestEvent
*/

#pragma once

#include "math/Point2D.hpp"

namespace rtype::events
{
    class ShootRequestEvent
    {
        public:
            ShootRequestEvent(float x, float y) :
                _position(x, y)
            {
            }
            ~ShootRequestEvent() = default;

            auto getPosition(void) const -> engine::math::Point2D
            {
                return this->_position;
            }

        private:
            engine::math::Point2D _position;
    };
}
