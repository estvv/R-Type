/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyDeleteEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyDeleteEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Delete Event object
             *
             * @param origin The origin of the event
             * @param endpoint The endpoint of the player
             */
            LobbyDeleteEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint);

            /**
             * @brief Destroy the Lobby Delete Event object
             */
            ~LobbyDeleteEvent() = default;
    };

    /**
     * @brief Overload the << operator for LobbyDeleteEvent
     *
     * @param os The output stream
     * @param event The LobbyDeleteEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyDeleteEvent &event) -> std::ostream &;
}
