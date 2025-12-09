/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Damage
*/

#include "components/Damage.hpp"

namespace rtype::components
{
    Damage::Damage(int damageAmount) :
        _damageAmount(damageAmount)
    {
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
        }
        return *this;
    }

    auto Damage::operator==(const Damage &other) const noexcept -> bool
    {
        return this->_damageAmount == other._damageAmount;
    }

    auto Damage::operator!=(const Damage &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Damage::getDamageAmount() const -> int
    {
        return this->_damageAmount;
    }

    auto Damage::setDamageAmount(int damageAmount) -> void
    {
        this->_damageAmount = damageAmount;
    }
}
