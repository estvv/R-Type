/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Weapon
*/

#pragma once

#include <string>

namespace rtype::components
{
    class Weapon
    {
        public:
            /**
             * @brief Construct a new Weapon component
             *
             * @param projectileRef The template name of the projectile
             */
            Weapon(const std::string &projectileRef);

            /**
             * @brief Destroy the Weapon component
             */
            ~Weapon() = default;

            /**
             * @brief Get the Projectile Template name
             *
             * @return The template name of the projectile
             */
            auto getProjectileRef(void) const -> std::string;

            /**
             * @brief Set the Projectile Template name
             *
             * @param tpl The new template name of the projectile
             */
            auto setProjectileRef(const std::string &tpl) -> void = delete;

        private:
            /**
             * @brief The template name of the projectile
             */
            std::string _projectileRef;
    };
}
