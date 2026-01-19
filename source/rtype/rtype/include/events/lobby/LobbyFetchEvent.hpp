/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyFetchEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyFetchEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Fetch Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID
             */
            LobbyFetchEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint);

            /**
             * @brief Destroy the Lobby Fetch Event object
             */
            ~LobbyFetchEvent() = default;
    };

    /**
     * @brief Overload the << operator for LobbyFetchEvent
     *
     * @param os The output stream
     * @param event The LobbyFetchEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyFetchEvent &event) -> std::ostream &;
}
