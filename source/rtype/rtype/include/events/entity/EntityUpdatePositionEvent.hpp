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
             * @param lastProcessedInputId The last processed input ID (optional, default 0)
             */
            EntityUpdatePositionEvent(enums::EventOrigin origin, uint32_t networkId, int16_t x, int16_t y, uint32_t lastProcessedInputId = 0);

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
            auto getPosition(void) const -> engine::math::Point2D<int16_t>;

            /**
             * @brief Get the Last Processed Input ID
             *
             * @return The last processed input ID
             */
            auto getLastProcessedInputId(void) const -> uint32_t;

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
            auto setPosition(engine::math::Point2D<int16_t> position) const -> void = delete;

            /**
             * @brief Set the Last Processed Input ID
             *
             * @param lastProcessedInputId The new last processed input ID
             */
            auto setLastProcessedInputId(uint32_t lastProcessedInputId) -> void = delete;

        private:
            /**
             * @brief The network ID of the entity
             */
            uint32_t _networkId;

            /**
             * @brief The position of the entity
             */
            engine::math::Point2D<int16_t> _position;

            /**
             * @brief The last processed input ID
             */
            uint32_t _lastProcessedInputId;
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
