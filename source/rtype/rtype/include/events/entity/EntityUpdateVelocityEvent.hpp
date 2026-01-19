/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdateVelocityEvent
*/

#pragma once

#include "events/Event.hpp"
#include "math/Point2D.hpp"
#include "math/Vector2D.hpp"

namespace rtype::events
{
    class EntityUpdateVelocityEvent : public Event
    {
        public:
            /**
             * @brief Construct a new EntityUpdateVelocityEvent object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity
             * @param vx The x value
             * @param vy The y value
             */
            EntityUpdateVelocityEvent(enums::EventOrigin origin, uint32_t networkId, int16_t vx, int16_t vy);

            /**
             * @brief Destroy the EntityUpdateVelocityEvent Event object
             */
            ~EntityUpdateVelocityEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Velocity object
             *
             * @return The velocity
             */
            auto getVelocity(void) const -> engine::math::Vector2D<int16_t>;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The new network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Velocity object
             *
             * @param velocity The new velocity
             */
            auto setVelocity(engine::math::Vector2D<int16_t> velocity) const -> void = delete;

        private:
            /**
             * @brief The network ID of the entity
             */
            uint32_t _networkId;

            /**
             * @brief The velocity of the entity
             */
            engine::math::Vector2D<int16_t> _velocity;
    };

    /**
     * @brief Stream insertion operator for EntityUpdateVelocityEvent
     *
     * @param os The output stream
     * @param event The EntityUpdateVelocityEvent to insert
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const EntityUpdateVelocityEvent &event) -> std::ostream &;
}
