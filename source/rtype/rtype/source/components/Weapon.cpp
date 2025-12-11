/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Weapon
*/

#include "components/Weapon.hpp"

namespace rtype::components
{
    Weapon::Weapon(const std::string &projectileTemplate) :
        _projectileTemplate(projectileTemplate)
    {
    }

    auto Weapon::getProjectileTemplate(void) const -> std::string
    {
        return this->_projectileTemplate;
    }
}
