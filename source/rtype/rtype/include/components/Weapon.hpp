/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Weapon
*/

#pragma once

#include <cstdint>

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
            Weapon(uint8_t projectileRef);

            /**
             * @brief Copy constructor
             *
             * @param other The Weapon to copy
             */
            Weapon(const Weapon &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Weapon to move
             */
            Weapon(Weapon &&other) noexcept;

            /**
             * @brief Destroy the Weapon component
             */
            ~Weapon() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The Weapon to copy
             * @return Reference to the updated Weapon
             */
            auto operator=(const Weapon &other) -> Weapon &;

            /**
             * @brief Move assignment operator
             *
             * @param other The Weapon to move
             * @return Reference to the updated Weapon
             */
            auto operator=(Weapon &&other) noexcept -> Weapon &;

            /**
             * @brief Get the Projectile Template id
             *
             * @return The template id of the projectile
             */
            auto getProjectileRef(void) const -> uint8_t;

            /**
             * @brief Set the Projectile Template id
             *
             * @param projectile_ref The new template id of the projectile
             */
            auto setProjectileRef(uint8_t projectile_ref) -> void;

        private:
            /**
             * @brief The template id of the projectile
             */
            uint8_t _projectileRef;
    };
}
