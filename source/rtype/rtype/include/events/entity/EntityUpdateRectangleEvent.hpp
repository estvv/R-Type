/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityUpdateRectangleEvent
*/

#pragma once

#include "events/Event.hpp"
#include "math/Point2D.hpp"
#include "math/Vector2D.hpp"

namespace rtype::events
{
    class EntityUpdateRectangleEvent : public Event
    {
        public:
            /**
             * @brief Construct a new EntityUpdateRectangleEvent object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity
             * @param w The width of the rectangle
             * @param h The height of the rectangle
             */
            EntityUpdateRectangleEvent(enums::EventOrigin origin, uint32_t networkId, int16_t w, int16_t h);

            /**
             * @brief Destroy the EntityUpdateRectangleEvent Event object
             */
            ~EntityUpdateRectangleEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Size object
             *
             * @return The size
             */
            auto getSize(void) const -> engine::math::Point2D<int16_t>;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The new network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Size object
             *
             * @param size The new size
             */
            auto setSize(engine::math::Point2D<int16_t> size) const -> void = delete;

        private:
            /**
             * @brief The network ID of the entity
             */
            uint32_t _networkId;

            /**
             * @brief The size of the entity
             */
            engine::math::Point2D<int16_t> _size;
    };

    /**
     * @brief Stream insertion operator for EntityUpdateRectangleEvent
     *
     * @param os The output stream
     * @param event The EntityUpdateRectangleEvent to insert
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const EntityUpdateRectangleEvent &event) -> std::ostream &;
}
