/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EnemyShootEvent.hpp
*/

#pragma once

#include <string>

#include "events/Event.hpp"

namespace rtype::events
{
    class EnemyShootEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Enemy Shoot Event object
             *
             * @param x The x of the event
             * @param y The y of the event
             * @param projectile The projectile name
             */
            EnemyShootEvent(EventOrigin origin, int shooterNetworkId);

            /**
             * @brief Destroy the Disconnect Event object
             */
            ~EnemyShootEvent() = default;

            /**
             * @brief Get the projectile object
             *
             * @return The projectile name
             */
            auto getShooterNetworkId() const -> int;

        private:
            int _shooterNetworkId;
    };
}
