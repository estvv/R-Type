/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Speed
*/

#include "components/Speed.hpp"

namespace rtype::components
{
    Speed::Speed(float speed) :
        _speed(speed)
    {
    }

    Speed::Speed(Speed &&other) noexcept :
        _speed(other._speed)
    {
    }

    auto Speed::operator=(const Speed &other) -> Speed &
    {
        if (this != &other) {
            this->_speed = other._speed;
        }
        return *this;
    }

    auto Speed::operator=(Speed &&other) noexcept -> Speed &
    {
        if (this != &other) {
            this->_speed = other._speed;
        }
        return *this;
    }

    auto Speed::getSpeed(void) const -> float
    {
        return this->_speed;
    }

    auto Speed::setSpeed(float speed) -> void
    {
        this->_speed = speed;
    }
}
