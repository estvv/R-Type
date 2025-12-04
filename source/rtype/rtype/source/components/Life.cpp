/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Life.cpp
*/

#include "components/Life.hpp"

namespace rtype::components
{
    Life::Life(float health, float maxHealth, float invincibleTime, float lifeTime, bool isDead) :
        _health(health), _maxHealth(maxHealth), _invincibleTime(invincibleTime), _lifeTime(lifeTime), _isDead(isDead)
    {
    }

    Life::Life(float health, float maxHealth) :
        _health(health), _maxHealth(maxHealth), _invincibleTime(-1), _lifeTime(-1), _isDead(false)
    {
    }

    auto Life::operator=(const Life &other) -> Life &
    {
        if (this != &other) {
            this->_health         = other._health;
            this->_maxHealth      = other._maxHealth;
            this->_invincibleTime = other._invincibleTime;
            this->_lifeTime       = other._lifeTime;
            this->_isDead         = other._isDead;
        }

        return *this;
    }

    auto Life::operator=(Life &&other) noexcept -> Life &
    {
        if (this != &other) {
            this->_health         = other._health;
            this->_maxHealth      = other._maxHealth;
            this->_invincibleTime = other._invincibleTime;
            this->_lifeTime       = other._lifeTime;
            this->_isDead         = other._isDead;
        }

        return *this;
    }

    auto Life::operator==(const Life &other) const noexcept -> bool
    {
        return this->_health == other._health && this->_maxHealth == other._maxHealth && this->_invincibleTime == other._invincibleTime && this->_lifeTime == other._lifeTime &&
               this->_isDead == other._isDead;
    }

    auto Life::operator!=(const Life &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Life::getHealth() const noexcept -> float
    {
        return this->_health;
    }

    auto Life::setHealth(float health) -> void
    {
        this->_health = health;
    }

    auto Life::getMaxHealth() const noexcept -> float
    {
        return this->_maxHealth;
    }

    auto Life::setMaxHealth(float maxHealth) -> void
    {
        this->_maxHealth = maxHealth;
    }

    auto Life::getInvincibleTime() const noexcept -> float
    {
        return this->_invincibleTime;
    }

    auto Life::setInvincibleTime(float invincibleTime) -> void
    {
        this->_invincibleTime = invincibleTime;
    }

    auto Life::getLifeTime() const noexcept -> float
    {
        return this->_lifeTime;
    }

    auto Life::setLifeTime(float lifeTime) -> void
    {
        this->_lifeTime = lifeTime;
    }

    auto Life::getIsDead() const noexcept -> bool
    {
        return this->_isDead;
    }

    auto Life::setIsDead(bool isDead) -> void
    {
        this->_isDead = isDead;
    }
}
