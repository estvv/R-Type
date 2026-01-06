/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityUpdatePositionEvent
*/

#pragma once

#include "events/Event.hpp"
#include "math/Point2D.hpp"
#include "math/Vector2D.hpp"

namespace rtype::events
{
    class EntityUpdatePositionEvent : public Event
    {
        public:
            /**
             * @brief Construct a new EntityUpdatePositionEvent object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity
             * @param x The x position
             * @param y The y position
             */
            EntityUpdatePositionEvent(enums::EventOrigin origin, uint32_t networkId, uint16_t x, uint16_t y);

            /**
             * @brief Destroy the EntityUpdatePositionEvent Event object
             */
            ~EntityUpdatePositionEvent() = default;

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

        private:
            /**
             * @brief The network ID of the entity
             */
            uint32_t _networkId;

            /**
             * @brief The position of the entity
             */
            engine::math::Point2D<uint16_t> _position;
    };

    /**
     * @brief Stream insertion operator for EntityUpdatePositionEvent
     *
     * @param os The output stream
     * @param event The EntityUpdatePositionEvent to insert
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const EntityUpdatePositionEvent &event) -> std::ostream &;
}
