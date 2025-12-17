/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MoveEntityEvent.hpp
*/

#pragma once

#include "events/Event.hpp"
#include "math/Point2D.hpp"

namespace rtype::events
{
    class MoveEntityEvent : public Event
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
            MoveEntityEvent(EventOrigin origin, int networkId, float x, float y);

            /**
             * @brief Destroy the MoveEntity Event object
             */
            ~MoveEntityEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return int The network ID
             */
            auto getNetworkId(void) const -> int;

            /**
             * @brief Get the Velocity object
             *
             * @return The Velocity object
             */
            auto getVelocity(void) const -> engine::math::Point2D;

        private:
            /**
             * @brief The network ID of the entity
             */
            int _networkId;

            /**
             * @brief The velocity object
             */
            engine::math::Point2D _velocity;
    };

    /**
     * @brief Stream insertion operator for MoveEntityEvent
     *
     * @param os The output stream
     * @param event The MoveEntityEvent to insert
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const MoveEntityEvent &event) -> std::ostream &;
}
