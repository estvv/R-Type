/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LeaderboardFetchEvent
*/

#include "events/leaderboard/LeaderboardFetchEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LeaderboardFetchEvent &event) -> std::ostream &
    {
        return os << "LeaderboardFetchEvent { endpoint: " << event.getIssuer() << " }";
    }

    LeaderboardFetchEvent::LeaderboardFetchEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint) :
        Event(origin, endpoint)
    {
    }
}
