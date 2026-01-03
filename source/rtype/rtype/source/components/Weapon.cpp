/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Weapon
*/

#include "components/Weapon.hpp"

namespace rtype::components
{
    Weapon::Weapon(uint8_t projectileRef) :
        _projectileRef(projectileRef)
    {
    }

    Weapon::Weapon(const Weapon &other) :
        _projectileRef(other._projectileRef)
    {
    }

    Weapon::Weapon(Weapon &&other) noexcept :
        _projectileRef(other._projectileRef)
    {
        other._projectileRef = 0;
    }

    auto Weapon::operator=(const Weapon &other) -> Weapon &
    {
        if (this != &other) {
            this->_projectileRef = other._projectileRef;
        }
        return *this;
    }

    auto Weapon::operator=(Weapon &&other) noexcept -> Weapon &
    {
        if (this != &other) {
            this->_projectileRef = other._projectileRef;

            other._projectileRef = 0;
        }
        return *this;
    }

    auto Weapon::getProjectileRef(void) const -> uint8_t
    {
        return this->_projectileRef;
    }

    auto Weapon::setProjectileRef(uint8_t projectile_ref) -> void
    {
        this->_projectileRef = projectile_ref;
    }
}
