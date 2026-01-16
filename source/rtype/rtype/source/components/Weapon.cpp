/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Weapon
*/

#include "components/Weapon.hpp"

namespace rtype::components
{
    Weapon::Weapon(uint8_t projectileRef, float fireRate, int16_t vx, int16_t vy) :
        _projectileRef(projectileRef), _fireRate(fireRate), _velocity(vx, vy), _cooldown(0.0F), _isShootingRequest(false)
    {
    }

    Weapon::Weapon(Weapon &&other) noexcept :
        _projectileRef(other._projectileRef), _fireRate(other._fireRate), _velocity(std::move(other._velocity)), _cooldown(other._cooldown), _isShootingRequest(other._isShootingRequest)
    {
        other._projectileRef = 0;
        other._fireRate = 0.0F;
        other._velocity = engine::math::Vector2D<int16_t>(0, 0);
        other._cooldown = 0.0F;
        other._isShootingRequest = false;
    }

    auto Weapon::operator=(const Weapon &other) -> Weapon &
    {
        if (this != &other) {
            this->_projectileRef = other._projectileRef;
            this->_fireRate = other._fireRate;
            this->_velocity = other._velocity;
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
            this->_velocity = std::move(other._velocity);
            this->_cooldown = other._cooldown;
            this->_isShootingRequest = other._isShootingRequest;

            other._projectileRef = 0;
            other._fireRate = 0.0F;
            other._velocity = engine::math::Vector2D<int16_t>(0, 0);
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

    auto Weapon::getVelocity(void) const -> engine::math::Vector2D<int16_t>
    {
        return this->_velocity;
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

    auto Weapon::setVelocity(const engine::math::Vector2D<int16_t> &velocity) -> void
    {
        this->_velocity = velocity;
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
            this->_cooldown = std::max(this->_cooldown, 0.0F);
        }
    }
}
