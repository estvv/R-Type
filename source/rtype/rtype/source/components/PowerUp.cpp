/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** PowerUp
*/

#include "components/PowerUp.hpp"

namespace rtype::components
{
    PowerUp::PowerUp(PowerUpType type, float value) :
        _type(type), _value(value)
    {
    }

    PowerUp::PowerUp(PowerUp &&other) noexcept :
        _type(other._type), _value(other._value)
    {
    }

    auto PowerUp::operator=(const PowerUp &other) -> PowerUp &
    {
        if (this != &other) {
            this->_type = other._type;
            this->_value = other._value;
        }
        return *this;
    }

    auto PowerUp::operator=(PowerUp &&other) noexcept -> PowerUp &
    {
        if (this != &other) {
            this->_type = other._type;
            this->_value = other._value;
        }
        return *this;
    }

    auto PowerUp::getType(void) const -> PowerUpType
    {
        return this->_type;
    }

    auto PowerUp::getValue(void) const -> float
    {
        return this->_value;
    }
}
