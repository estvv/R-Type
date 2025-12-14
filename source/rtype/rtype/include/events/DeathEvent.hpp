/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** DeathEvent
*/

#pragma once
#include "events/Event.hpp"
#include "network/NetworkData.hpp"

namespace rtype::events
{
    class DeathEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Death Event object
             *
             * @param origin
             * @param networkId
             */
            DeathEvent(EventOrigin origin, int networkId);

            /**
             * @brief Destroy the Death Event object
             *
             */
            ~DeathEvent() = default;

            /**
             * @brief Get the Network Id object
             *
             * @return int
             */
            auto getNetworkId() const -> int;

        private:
            /**
             * @brief The network id of the entity that died
             */
            int _networkId;
    };

    /**
     * @brief Stream insertion operator for CollisionEvent
     *
     * @param os Output stream
     * @param event CollisionEvent to insert into the stream
     * @return std::ostream& Reference to the output stream
     */
    auto operator<<(std::ostream &os, const DeathEvent &event) -> std::ostream &;
}
