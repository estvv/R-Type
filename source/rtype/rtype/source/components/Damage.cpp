/*
** EPITECH PROJECT, 2026
** r-type
** File description:
** Damage
*/

#include "components/Damage.hpp"

namespace rtype::components
{
    Damage::Damage(uint16_t damageAmount) :
        _damageAmount(damageAmount)
    {
    }

    Damage::Damage(Damage &&other) noexcept :
        _damageAmount(other._damageAmount)
    {
        other._damageAmount = 0;
    }

    auto Damage::operator=(const Damage &other) -> Damage &
    {
        if (this != &other) {
            this->_damageAmount = other._damageAmount;
        }
        return *this;
    }

    auto Damage::operator=(Damage &&other) noexcept -> Damage &
    {
        if (this != &other) {
            this->_damageAmount = other._damageAmount;

            other._damageAmount = 0;
        }
        return *this;
    }

    auto Damage::getDamageAmount(void) const -> uint16_t
    {
        return this->_damageAmount;
    }

    auto Damage::setDamageAmount(uint16_t damageAmount) -> void
    {
        this->_damageAmount = damageAmount;
    }
}
