/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdateScrollEvent
*/

#pragma once

#include "events/Event.hpp"
#include "math/Point2D.hpp"
#include "math/Vector2D.hpp"

namespace rtype::events
{
    class EntityUpdateScrollEvent : public Event
    {
        public:
            /**
             * @brief Construct a new EntityUpdateScrollEvent Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity
             * @param speed The speed of the entity
             * @param offset The offset of the entity
             * @param stopX The stop X of the entity
             */
            EntityUpdateScrollEvent(enums::EventOrigin origin, uint32_t networkId, float speed, float offset, float stopX);

            /**
             * @brief Destroy the EntityUpdateScrollEvent Event object
             */
            ~EntityUpdateScrollEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Speed object
             *
             * @return The speed
             */
            auto getSpeed(void) const -> float;

            /**
             * @brief Get the Offset object
             *
             * @return The offset
             */
            auto getOffset(void) const -> float;

            /**
             * @brief Get the Stop X object
             *
             * @return The stop X
             */
            auto getStopX(void) const -> float;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The new network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Speed object
             *
             * @param speed The new speed
             */
            auto setSpeed(float speed) -> void = delete;

            /**
             * @brief Set the Offset object
             *
             * @param offset The new offset
             */
            auto setOffset(float offset) -> void = delete;

            /**
             * @brief Set the Stop X object
             *
             * @param stopX The new stop X
             */
            auto setStopX(float stopX) -> void = delete;

        private:
            /**
             * @brief The network ID of the entity
             */
            uint32_t _networkId;

            /**
             * @brief The network ID of the entity
             */
            float _speed;

            /**
             * @brief The offset of the entity
             */
            float _offset;

            /**
             * @brief The stop X of the entity
             */
            float _stopX;
    };

    /**
     * @brief Stream insertion operator for EntityUpdateScrollEvent
     *
     * @param os The output stream
     * @param event The EntityUpdateScrollEvent to insert
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const EntityUpdateScrollEvent &event) -> std::ostream &;
}
