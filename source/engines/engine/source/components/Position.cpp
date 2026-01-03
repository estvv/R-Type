/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Position
*/

#include "components/Position.hpp"

namespace engine::components
{
    Position::Position(const engine::math::Point2D<uint16_t> &point) :
        _point(point)
    {
    }

    Position::Position(uint16_t x, uint16_t y) :
        _point(x, y)
    {
    }

    auto Position::getX(void) const noexcept -> uint16_t
    {
        return this->_point.getX();
    }

    auto Position::getY(void) const noexcept -> uint16_t
    {
        return this->_point.getY();
    }

    auto Position::getPosition(void) const noexcept -> engine::math::Point2D<uint16_t>
    {
        return this->_point;
    }

    auto Position::setX(uint16_t x) -> void
    {
        this->_point.setX(x);
    }

    auto Position::setY(uint16_t y) -> void
    {
        this->_point.setY(y);
    }

    auto Position::setPosition(const engine::math::Point2D<uint16_t> &point) -> void
    {
        this->_point = point;
    }
}
