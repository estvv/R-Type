/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyLeaveEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyLeaveEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Leave Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID
             */
            LobbyLeaveEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint);

            /**
             * @brief Destroy the Lobby Leave Event object
             */
            ~LobbyLeaveEvent() = default;
    };

    /**
     * @brief Overload the << operator for LobbyLeaveEvent
     *
     * @param os The output stream
     * @param event The LobbyLeaveEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyLeaveEvent &event) -> std::ostream &;
}
