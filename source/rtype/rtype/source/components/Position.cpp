/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Position
*/

#include "components/Position.hpp"

namespace rtype::components
{
    Position::Position(float x, float y) :
        _x(x), _y(y)
    {
    }

    auto Position::operator=(const Position &other) -> Position &
    {
        if (this != &other) {
            this->_x = other._x;
            this->_y = other._y;
        }
        return *this;
    }

    auto Position::operator=(Position &&other) noexcept -> Position &
    {
        if (this != &other) {
            this->_x = other._x;
            this->_y = other._y;
        }
        return *this;
    }

    auto Position::operator==(const Position &other) const noexcept -> bool
    {
        return this->_x == other._x && this->_y == other._y;
    }

    auto Position::operator!=(const Position &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Position::getX(void) const noexcept -> float
    {
        return this->_x;
    }

    auto Position::getY(void) const noexcept -> float
    {
        return this->_y;
    }

    auto Position::setX(float x) -> void
    {
        this->_x = x;
    }

    auto Position::setY(float y) -> void
    {
        this->_y = y;
    }
}
