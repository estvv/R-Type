/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Weapon
*/

#include "components/Weapon.hpp"

namespace rtype::components
{
    Weapon::Weapon(const std::string &projectileRef) :
        _projectileRef(projectileRef)
    {
    }

    auto Weapon::getProjectileRef(void) const -> std::string
    {
        return this->_projectileRef;
    }
}
