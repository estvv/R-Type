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

    auto Controllable::operator=(const Controllable &other) -> Controllable &
    {
        if (this != &other) {
            this->_speed    = other._speed;
            this->_isFrozen = other._isFrozen;
        }
        return *this;
    }

    auto Controllable::operator=(Controllable &&other) noexcept -> Controllable &
    {
        if (this != &other) {
            this->_speed    = other._speed;
            this->_isFrozen = other._isFrozen;
        }
        return *this;
    }

    auto Controllable::operator==(const Controllable &other) const noexcept -> bool
    {
        return this->_speed == other._speed && this->_isFrozen == other._isFrozen;
    }

    auto Controllable::operator!=(const Controllable &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Controllable::getSpeed(void) const noexcept -> float
    {
        return this->_speed;
    }

    auto Controllable::isFrozen(void) const noexcept -> bool
    {
        return this->_isFrozen;
    }

    auto Controllable::getKeyMap(void) const noexcept -> const std::unordered_map<engine::enums::Key, rtype::enums::GameAction> &
    {
        return this->_keyMap;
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
