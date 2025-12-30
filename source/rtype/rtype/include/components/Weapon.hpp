/*
** EPITECH PROJECT, 2025
** R-Type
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
             * @param projectileRef The template id of the projectile
             */
            Weapon(int projectileRef);

            /**
             * @brief Destroy the Weapon component
             */
            ~Weapon() = default;

            /**
             * @brief Get the Projectile Template id
             *
             * @return The template id of the projectile
             */
            auto getProjectileRef(void) const -> int;

            /**
             * @brief Set the Projectile Template id
             *
             * @param projectile_ref The new template id of the projectile
             */
            auto setProjectileRef(int projectile_ref) -> void = delete;

        private:
            /**
             * @brief The template id of the projectile
             */
            int _projectileRef;
    };
}
