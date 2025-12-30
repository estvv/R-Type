/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Weapon
*/

#include "components/Weapon.hpp"

namespace rtype::components
{
    Weapon::Weapon(int projectileRef) :
        _projectileRef(projectileRef)
    {
    }

    auto Weapon::getProjectileRef(void) const -> int
    {
        return this->_projectileRef;
    }
}
