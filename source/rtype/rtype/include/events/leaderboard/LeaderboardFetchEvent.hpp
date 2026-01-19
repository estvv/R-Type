/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LeaderboardFetchEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class LeaderboardFetchEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Leaderboard Fetch Event object
             *
             * @param origin The origin of the event
             * @param endpoint The endpoint of the requester
             */
            LeaderboardFetchEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint);

            /**
             * @brief Destroy the Leaderboard Fetch Event object
             */
            ~LeaderboardFetchEvent() = default;
    };

    /**
     * @brief Overload the << operator for LeaderboardFetchEvent
     *
     * @param os The output stream
     * @param event The LeaderboardFetchEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LeaderboardFetchEvent &event) -> std::ostream &;
}
