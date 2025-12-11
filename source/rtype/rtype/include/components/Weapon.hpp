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
             * @param projectileTemplate The template name of the projectile
             */
            Weapon(const std::string &projectileTemplate);

            /**
             * @brief Destroy the Weapon component
             */
            ~Weapon() = default;

            /**
             * @brief Get the Projectile Template name
             *
             * @return The template name of the projectile
             */
            auto getProjectileTemplate(void) const -> std::string;

            /**
             * @brief Set the Projectile Template name
             *
             * @param tpl The new template name of the projectile
             */
            auto setProjectileTemplate(const std::string &tpl) -> void = delete;

        private:
            /**
             * @brief The template name of the projectile
             */
            std::string _projectileTemplate;
    };
}
