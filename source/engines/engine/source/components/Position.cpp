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

    Position::Position(const Position &other) :
        _point(other._point)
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
        }
        return *this;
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
