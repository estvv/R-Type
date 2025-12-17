/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Position
*/

#include "components/Position.hpp"

namespace rtype::components
{
    Position::Position(const engine::math::Point2D &point) :
        _point(point)
    {
    }

    Position::Position(float x, float y) :
        _point(x, y)
    {
    }

    auto Position::operator=(const Position &other) -> Position &
    {
        if (this != &other) {
            this->_point = other._point;
        }
        return *this;
    }

    auto Position::operator=(Position &&other) noexcept -> Position &
    {
        if (this != &other) {
            this->_point = other._point;
        }
        return *this;
    }

    auto Position::operator==(const Position &other) const noexcept -> bool
    {
        return this->_point == other._point;
    }

    auto Position::operator!=(const Position &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Position::getX(void) const noexcept -> float
    {
        return this->_point.getX();
    }

    auto Position::getY(void) const noexcept -> float
    {
        return this->_point.getY();
    }

    auto Position::getPos(void) const noexcept -> engine::math::Point2D
    {
        return this->_point;
    }

    auto Position::setX(float x) -> void
    {
        this->_point.setX(x);
    }

    auto Position::setY(float y) -> void
    {
        this->_point.setY(y);
    }

    auto Position::setPos(const engine::math::Point2D &point) -> void
    {
        this->_point = point;
    }
}
