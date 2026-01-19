/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** BulletFiredEvent
*/

#pragma once

#include <cstdint>
#include "events/Event.hpp"

namespace server::events
{
    /**
     * @brief Event triggered when a bullet is fired by a player
     */
    class BulletFiredEvent : public rtype::events::Event
    {
        public:
            /**
             * @brief Construct a new Bullet Fired Event object
             *
             * @param bulletId The network ID of the bullet entity
             * @param ownerId The network ID of the player who fired the bullet
             */
            BulletFiredEvent(uint32_t bulletId, uint32_t ownerId);

            /**
             * @brief Destroy the Bullet Fired Event object
             */
            ~BulletFiredEvent() = default;

            /**
             * @brief Get the Bullet Network ID
             *
             * @return uint32_t The network ID of the bullet
             */
            auto getBulletId(void) const -> uint32_t;

            /**
             * @brief Get the Owner Network ID
             *
             * @return uint32_t The network ID of the owner
             */
            auto getOwnerId(void) const -> uint32_t;

        private:
            /**
             * @brief Network ID of the bullet
             */
            uint32_t _bulletId;

            /**
             * @brief Network ID of the owner
             */
            uint32_t _ownerId;
    };
}
