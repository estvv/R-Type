/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Weapon
*/

#pragma once

#include <algorithm>
#include <cstdint>

#include "math/Vector2D.hpp"

namespace rtype::components
{
    class Weapon
    {
        public:
            /**
             * @brief Construct a new Weapon component
             *
             * @param projectileRef The template id of the projectile
             * @param fireRate The fire rate of the weapon
             * @param vx The x velocity of the projectile
             * @param vy The y velocity of the projectile
             */
            Weapon(uint8_t projectileRef, float fireRate, int16_t vx, int16_t vy);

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
             * @brief Check if there is an active shooting request
             *
             * @return true if there is an active shooting request, false otherwise
             */
            auto getFireRate(void) const -> float;

            /**
             * @brief Get the Velocity object
             *
             * @return The velocity of the projectile
             */
            auto getVelocity(void) const -> engine::math::Vector2D<int16_t>;

            /**
             * @brief Check if there is an active shooting request
             *
             * @return true if there is an active shooting request, false otherwise
             */
            auto getCooldown(void) const -> float;

            /**
             * @brief Set the Cooldown time
             *
             * @param cooldown The new cooldown time
             */
            auto isShootingRequest(void) const -> bool;

            /**
             * @brief Set the Projectile Template id
             *
             * @param projectile_ref The new template id of the projectile
             */
            auto setProjectileRef(uint8_t projectile_ref) -> void = delete;

            /**
             * @brief Set the Fire Rate
             *
             * @param fire_rate The new fire rate
             */
            auto setFireRate(float fire_rate) -> void = delete;

            /**
             * @brief Set the Velocity object
             *
             * @param velocity The new velocity of the projectile
             */
            auto setVelocity(const engine::math::Vector2D<int16_t> &velocity) -> void = delete;

            /**
             * @brief Set the Cooldown time
             *
             * @param cooldown The new cooldown time
             */
            auto setCooldown(float cooldown) -> void;

            /**
             * @brief Set the Shooting Request flag
             *
             * @param isShootingRequest The new shooting request flag
             */
            auto setShootingRequest(bool isShootingRequest) -> void;

            /**
             * @brief Decrease the cooldown timer by a given delta time
             *
             * @param dt The delta time to decrease the cooldown by
             */
            auto decreaseCooldown(float dt) -> void;

        private:
            /**
             * @brief The template id of the projectile
             */
            uint8_t _projectileRef;

            /**
             * @brief The fire rate of the weapon (shots per second)
             */
            float _fireRate;

            /**
             * @brief The velocity of the projectile
             */
            engine::math::Vector2D<int16_t> _velocity;

            /**
             * @brief The time since the last shot was fired
             */
            float _cooldown;

            /**
             * @brief Flag indicating if a shooting request is active
             */
            bool _isShootingRequest;
    };
}
