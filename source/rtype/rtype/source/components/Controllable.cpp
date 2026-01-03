/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Controllable
*/

#include "components/Controllable.hpp"

namespace rtype::components
{
    Controllable::Controllable(float speed, bool isFrozen) :
        _speed(speed), _isFrozen(isFrozen)
    {
    }

    Controllable::Controllable(const Controllable &other) :
        _speed(other._speed), _isFrozen(other._isFrozen)
    {
    }

    Controllable::Controllable(Controllable &&other) noexcept :
        _speed(other._speed), _isFrozen(other._isFrozen)
    {
        other._speed = 0.0F;
        other._isFrozen = false;
    }

    auto Controllable::operator=(const Controllable &other) -> Controllable &
    {
        if (this != &other) {
            this->_speed = other._speed;
            this->_isFrozen = other._isFrozen;
        }
        return *this;
    }

    auto Controllable::operator=(Controllable &&other) noexcept -> Controllable &
    {
        if (this != &other) {
            this->_speed = other._speed;
            this->_isFrozen = other._isFrozen;

            other._speed = 0.0F;
            other._isFrozen = false;
        }
        return *this;
    }

    auto Controllable::getSpeed(void) const noexcept -> float
    {
        return this->_speed;
    }

    auto Controllable::isFrozen(void) const noexcept -> bool
    {
        return this->_isFrozen;
    }

    auto Controllable::setSpeed(float speed) -> void
    {
        this->_speed = speed;
    }

    auto Controllable::setFrozen(bool isFrozen) -> void
    {
        this->_isFrozen = isFrozen;
    }
}
