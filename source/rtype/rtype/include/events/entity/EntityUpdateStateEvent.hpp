/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** EntityUpdateStateEvent
*/

#pragma once

#include <iostream>

#include "events/Events.hpp"
#include "enums/States.hpp"

namespace rtype::events
{
    class EntityUpdateStateEvent : public Event
    {
        public:
            /**
             * @brief Construct a new EntityUpdateStateEvent object
             *
             * @param origin The origin of the event
             * @param state The new state of the entity
             */
            EntityUpdateStateEvent(enums::EventOrigin origin, uint32_t networkId, enums::STATE_TYPE state);

            /**
             * @brief Destroy the EntityUpdateStateEvent object
             */
            ~EntityUpdateStateEvent() = default;

            /**
             * @brief Get the network ID of the entity
             *
             * @return uint32_t
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the new state of the entity
             *
             * @return STATE_TYPE
             */
            auto getState(void) const -> enums::STATE_TYPE;

        private:
            /**
             * @brief The network ID of the entity
             */
            uint32_t _networkId;

            /**
             * @brief The new state of the entity
             */
            enums::STATE_TYPE _state;
    };

    /**
     * @brief Overload the output stream operator for EntityUpdateStateEvent
     *
     * @param os The output stream
     * @param event The EntityUpdateStateEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const EntityUpdateStateEvent &event) -> std::ostream &;
}
