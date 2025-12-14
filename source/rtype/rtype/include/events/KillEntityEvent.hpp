/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** KillEntityEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class KillEntityEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Kill Entity Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the entity to kill
             */
            KillEntityEvent(EventOrigin origin, int networkId);

            /**
             * @brief Destroy the Kill Entity Event object
             */
            ~KillEntityEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return int The network ID
             */
            auto getNetworkId(void) const -> int;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId int
             */
            auto setNetworkId(int networkId) -> void = delete;

        private:
            /**
             * @brief The network ID of the entity to kill
             */
            int _networkId;
    };

    /**
     * @brief Overload of the << operator for KillEntityEvent
     *
     * @param os The output stream
     * @param event The KillEntityEvent to output
     * @return std::ostream&
     */
    auto operator<<(std::ostream &os, const KillEntityEvent &event) -> std::ostream &;
}
