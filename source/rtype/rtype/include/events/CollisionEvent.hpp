/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionEvent
*/

#pragma once

#include <ostream>
#include "ecs/Entity.hpp"
#include "events/Event.hpp"

namespace rtype::events
{
    class CollisionEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Collision Event object
             *
             * @param origin The origin of the event
             * @param networkIdA The network ID of the first entity
             * @param networkIdB The network ID of the second entity
             */
            CollisionEvent(EventOrigin origin, int networkIdA, int networkIdB);

            /**
             * @brief Destroy the Collision Event object
             */
            ~CollisionEvent() = default;

            /**
             * @brief Get the Entity A object
             *
             * @return EntityId
             */
            auto getNetworkIdA(void) const -> int;

            /**
             * @brief Get the Entity B object
             *
             * @return EntityId
             */
            auto getNetworkIdB(void) const -> int;

        private:
            /**
             * @brief The network ID of the first entity
             */
            int _networkIdA;

            /**
             * @brief The network ID of the second entity
             */
            int _networkIdB;
    };

    /**
     * @brief Stream insertion operator for CollisionEvent
     *
     * @param os Output stream
     * @param event CollisionEvent to insert into the stream
     * @return std::ostream& Reference to the output stream
     */
    auto operator<<(std::ostream &os, const CollisionEvent &event) -> std::ostream &;
}
