/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** EntityCollisionEvent
*/

#pragma once

#include <ostream>
#include "ecs/Entity.hpp"
#include "events/Event.hpp"

namespace rtype::events
{
    class EntityCollisionEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Entity Collision Event object
             *
             * @param origin The origin of the event
             * @param networkIdA The network ID of the first entity
             * @param networkIdB The network ID of the second entity
             */
            EntityCollisionEvent(enums::EventOrigin origin, uint32_t networkIdA, uint32_t networkIdB);

            /**
             * @brief Destroy the Entity Collision Event object
             */
            ~EntityCollisionEvent() = default;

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
     * @brief Stream insertion operator for EntityCollisionEvent
     *
     * @param os Output stream
     * @param event EntityCollisionEvent to insert into the stream
     * @return Reference to the output stream
     */
    auto operator<<(std::ostream &os, const EntityCollisionEvent &event) -> std::ostream &;
}
