/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Life.cpp
*/

#include "components/Life.hpp"

namespace rtype::components
{
    Life::Life(int16_t health, int16_t maxHealth, int8_t invincible) :
        _health(health), _maxHealth(maxHealth), _invincible(invincible)
    {
    }

    auto Life::getHealth(void) const -> int16_t
    {
        return this->_health;
    }

    auto Life::getMaxHealth(void) const -> int16_t
    {
        return this->_maxHealth;
    }

    auto Life::isInvincible(void) const -> bool
    {
        return this->_invincible > 0;
    }

    auto Life::setHealth(int16_t health) -> void
    {
        this->_health = health;
    }

    auto Life::setMaxHealth(int16_t maxHealth) -> void
    {
        this->_maxHealth = maxHealth;
    }
}
