/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityKillEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class EntityKillEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Entity Kill Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity to kill
             */
            EntityKillEvent(enums::EventOrigin origin, uint32_t networkId);

            /**
             * @brief Destroy the Entity Kill Event object
             */
            ~EntityKillEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The new network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

        private:
            /**
             * @brief The network ID of the entity to kill
             */
            uint32_t _networkId;
    };

    /**
     * @brief Overload of the << operator for EntityKillEvent
     *
     * @param os The output stream
     * @param event The EntityKillEvent to output
     * @return std::ostream&
     */
    auto operator<<(std::ostream &os, const EntityKillEvent &event) -> std::ostream &;
}
