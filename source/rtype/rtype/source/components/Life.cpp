/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Life.cpp
*/

#include "components/Life.hpp"

namespace rtype::components
{
    Life::Life(int16_t health, int16_t maxHealth, float invincibleTime) :
        _health(health), _maxHealth(maxHealth), _invincibleTime(invincibleTime)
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

    auto Life::getInvincibleTime(void) const -> float
    {
        return this->_invincibleTime;
    }

    auto Life::setHealth(int16_t health) -> void
    {
        this->_health = health;
    }

    auto Life::setMaxHealth(int16_t maxHealth) -> void
    {
        this->_maxHealth = maxHealth;
    }

    auto Life::setInvincibleTime(float invincibleTime) -> void
    {
        this->_invincibleTime = invincibleTime;
    }
}
