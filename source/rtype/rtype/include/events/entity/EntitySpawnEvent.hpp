/*
** EPITECH PROJECT, 2026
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
             * @brief Construct a new EntitySpawnEvent object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity to spawn
             * @param ref The ID of the entity to spawn
             */
            EntitySpawnEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t ref);

            /**
             * @brief Destroy the EntitySpawnEvent object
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
             * @brief Set the Network ID object
             *
             * @param networkId The new network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the ID object
             *
             * @param id The new ID
             */
            auto setRef(uint8_t id) -> void = delete;

        private:
            /**
             * @brief The network ID of the entity to spawn
             */
            uint32_t _networkId;

            /**
             * @brief The ID of the entity to spawn
             */
            uint8_t _ref;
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
