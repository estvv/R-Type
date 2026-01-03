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
