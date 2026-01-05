/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntitySpawnEvent
*/

#pragma once

#include <string>
#include "events/Event.hpp"
#include "math/Point2D.hpp"

namespace rtype::events
{
    class EntitySpawnEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Spawn Event object
             *
             * @param origin The origin of the event
             * @param networkID The network ID of the entity to spawn
             * @param id The ID of the entity to spawn
             * @param x The x position to spawn the entity
             * @param y The y position to spawn the entity
             * @param vx The x velocity of the entity
             * @param vy The y velocity of the entity
             */
            EntitySpawnEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t ref, uint16_t x, uint16_t y, int8_t vx, int8_t vy);

            /**
             * @brief Destroy the Spawn Event object
             */
            ~EntitySpawnEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID of the entity
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Ref object
             *
             * @return The ref of the entity
             */
            auto getRef(void) const -> uint8_t;

            /**
             * @brief Get the Position object
             *
             * @return The position where to spawn the entity
             */
            auto getPosition(void) const -> engine::math::Point2D<uint16_t>;

            /**
             * @brief Get the Velocity object
             *
             * @return The velocity of the entity
             */
            auto getVelocity(void) const -> engine::math::Point2D<int8_t>;

            /**
             * @brief Set the Position object
             *
             * @param position The new position
             */
            auto setPosition(const engine::math::Point2D<uint16_t> &position) -> void = delete;

            /**
             * @brief Set the ID object
             *
             * @param id The new ID
             */
            auto setRef(uint8_t id) -> void = delete;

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
            auto setVelocity(const engine::math::Point2D<int8_t> &velocity) -> void = delete;

        private:
            /**
             * @brief The network ID of the entity to spawn
             */
            uint32_t _networkId;

            /**
             * @brief The ID of the entity to spawn
             */
            uint8_t _ref;

            /**
             * @brief The position where to spawn the entity
             */
            engine::math::Point2D<uint16_t> _position;

            /**
             * @brief The velocity of the entity
             */
            engine::math::Point2D<int8_t> _velocity;
    };

    /**
     * @brief Stream insertion operator for EntitySpawnEvent
     *
     * @param os The output stream
     * @param event The EntitySpawnEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const EntitySpawnEvent &event) -> std::ostream &;
}
