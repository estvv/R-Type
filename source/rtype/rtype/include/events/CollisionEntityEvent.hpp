/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionEntityEvent
*/

#pragma once

#include <ostream>
#include "ecs/Entity.hpp"
#include "events/Event.hpp"

namespace rtype::events
{
    class CollisionEntityEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Collision Event object
             *
             * @param origin The origin of the event
             * @param networkIdA The network ID of the first entity
             * @param networkIdB The network ID of the second entity
             */
            CollisionEntityEvent(enums::EventOrigin origin, uint32_t networkIdA, uint32_t networkIdB);

            /**
             * @brief Destroy the Collision Event object
             */
            ~CollisionEntityEvent() = default;

            /**
             * @brief Get the Entity A object
             *
             * @return EntityId
             */
            auto getNetworkIdA(void) const -> uint32_t;

            /**
             * @brief Get the Entity B object
             *
             * @return EntityId
             */
            auto getNetworkIdB(void) const -> uint32_t;

            /**
             * @brief Set the Entity A object
             *
             * @param networkIdA The network ID of the first entity
             */
            auto setNetworkIdA(uint32_t networkIdA) -> void = delete;

            /**
             * @brief Set the Entity B object
             *
             * @param networkIdB The network ID of the second entity
             */
            auto setNetworkIdB(uint32_t networkIdB) -> void = delete;

        private:
            /**
             * @brief The network ID of the first entity
             */
            uint32_t _networkIdA;

            /**
             * @brief The network ID of the second entity
             */
            uint32_t _networkIdB;
    };

    /**
     * @brief Stream insertion operator for CollisionEntityEvent
     *
     * @param os Output stream
     * @param event CollisionEntityEvent to insert into the stream
     * @return std::ostream& Reference to the output stream
     */
    auto operator<<(std::ostream &os, const CollisionEntityEvent &event) -> std::ostream &;
}
