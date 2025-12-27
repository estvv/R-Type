/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityMoveEvent
*/

#pragma once

#include "events/Event.hpp"
#include "math/Point2D.hpp"
#include "math/Vector2D.hpp"

namespace rtype::events
{
    class EntityMoveEvent : public Event
    {
        public:
            /**
             * @brief Construct a new MoveEntity Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity
             * @param x The x value
             * @param y The y value
             */
            EntityMoveEvent(enums::EventOrigin origin, uint32_t networkId, uint16_t x, uint16_t y, int8_t vx, int8_t vy);

            /**
             * @brief Construct a new MoveEntity Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity
             * @param position The position of the entity
             * @param velocity The velocity of the entity
             */
            EntityMoveEvent(enums::EventOrigin origin, uint32_t networkId, engine::math::Point2D<uint16_t> position, engine::math::Vector2D<int8_t> velocity);

            /**
             * @brief Destroy the MoveEntity Event object
             */
            ~EntityMoveEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Position object
             *
             * @return The position
             */
            auto getPosition(void) const -> engine::math::Point2D<uint16_t>;

            /**
             * @brief Get the Velocity object
             *
             * @return The velocity
             */
            auto getVelocity(void) const -> engine::math::Vector2D<int8_t>;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The new network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Position object
             *
             * @param position The new position
             */
            auto setPosition(engine::math::Point2D<uint16_t> position) const -> void = delete;

            /**
             * @brief Set the Velocity object
             *
             * @param velocity The new velocity
             */
            auto setVelocity(engine::math::Vector2D<int8_t> velocity) const -> void = delete;

        private:
            /**
             * @brief The network ID of the entity
             */
            uint32_t _networkId;

            /**
             * @brief The position of the entity
             */
            engine::math::Point2D<uint16_t> _position;

            /**
             * @brief The velocity of the entity
             */
            engine::math::Vector2D<int8_t> _velocity;
    };

    /**
     * @brief Stream insertion operator for EntityMoveEvent
     *
     * @param os The output stream
     * @param event The EntityMoveEvent to insert
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const EntityMoveEvent &event) -> std::ostream &;
}
