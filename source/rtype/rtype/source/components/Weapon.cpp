/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Weapon
*/

#include "components/Weapon.hpp"

namespace rtype::components
{
    Weapon::Weapon(uint8_t projectileRef, float fireRate) :
        _projectileRef(projectileRef), _fireRate(fireRate), _cooldown(0.0F), _isShootingRequest(false)
    {
    }

    Weapon::Weapon(Weapon &&other) noexcept :
        _projectileRef(other._projectileRef), _fireRate(other._fireRate), _cooldown(other._cooldown), _isShootingRequest(other._isShootingRequest)
    {
        other._projectileRef = 0;
        other._fireRate = 0.0F;
        other._cooldown = 0.0F;
        other._isShootingRequest = false;
    }

    auto Weapon::operator=(const Weapon &other) -> Weapon &
    {
        if (this != &other) {
            this->_projectileRef = other._projectileRef;
            this->_fireRate = other._fireRate;
            this->_cooldown = other._cooldown;
            this->_isShootingRequest = other._isShootingRequest;
        }
        return *this;
    }

    auto Weapon::operator=(Weapon &&other) noexcept -> Weapon &
    {
        if (this != &other) {
            this->_projectileRef = other._projectileRef;
            this->_fireRate = other._fireRate;
            this->_cooldown = other._cooldown;
            this->_isShootingRequest = other._isShootingRequest;

            other._projectileRef = 0;
            other._fireRate = 0.0F;
            other._cooldown = 0.0F;
            other._isShootingRequest = false;
        }
        return *this;
    }

    auto Weapon::getProjectileRef(void) const -> uint8_t
    {
        return this->_projectileRef;
    }

    auto Weapon::getFireRate(void) const -> float
    {
        return this->_fireRate;
    }

    auto Weapon::getCooldown(void) const -> float
    {
        return this->_cooldown;
    }

    auto Weapon::isShootingRequest(void) const -> bool
    {
        return this->_isShootingRequest;
    }

    auto Weapon::setProjectileRef(uint8_t projectile_ref) -> void
    {
        this->_projectileRef = projectile_ref;
    }

    auto Weapon::setFireRate(float fire_rate) -> void
    {
        this->_fireRate = fire_rate;
    }

    auto Weapon::setCooldown(float cooldown) -> void
    {
        this->_cooldown = cooldown;
    }

    auto Weapon::setShootingRequest(bool isShootingRequest) -> void
    {
        this->_isShootingRequest = isShootingRequest;
    }

    auto Weapon::decreaseCooldown(float dt) -> void
    {
        if (this->_cooldown > 0.0F) {
            this->_cooldown -= dt;
            if (this->_cooldown < 0.0F) {
                this->_cooldown = 0.0F;
            }
        }
    }
}
