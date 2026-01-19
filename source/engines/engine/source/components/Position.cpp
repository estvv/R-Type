/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Position
*/

#include "components/Position.hpp"

namespace engine::components
{
    Position::Position(const engine::math::Point2D<int16_t> &point) :
        _point(point)
    {
    }

    Position::Position(int16_t x, int16_t y) :
        _point(x, y)
    {
    }

    Position::Position(Position &&other) noexcept :
        _point(std::move(other._point))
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
            this->_point = std::move(other._point);

            other._point = engine::math::Point2D<int16_t>(0, 0);
        }
        return *this;
    }

    auto Position::getX(void) const noexcept -> int16_t
    {
        return this->_point.getX();
    }

    auto Position::getY(void) const noexcept -> int16_t
    {
        return this->_point.getY();
    }

    auto Position::getPosition(void) const noexcept -> engine::math::Point2D<int16_t>
    {
        return this->_point;
    }

    auto Position::setX(int16_t x) -> void
    {
        this->_point.setX(x);
    }

    auto Position::setY(int16_t y) -> void
    {
        this->_point.setY(y);
    }

    auto Position::setPosition(const engine::math::Point2D<int16_t> &point) -> void
    {
        this->_point = point;
    }
}
