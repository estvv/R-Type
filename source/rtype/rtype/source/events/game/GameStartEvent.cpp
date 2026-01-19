/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameStartEvent
*/

#include "events/game/GameStartEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameStartEvent &event) -> std::ostream &
    {
        return os << "GameStartEvent { mapId: " << static_cast<int>(event.getMapId()) << " }";
    }

    GameStartEvent::GameStartEvent(enums::EventOrigin origin, uint8_t mapId, const game::network::Endpoint &endpoint) :
        Event(origin), _mapId(mapId), _endpoint(endpoint)
    {
    }

    auto GameStartEvent::getMapId(void) const -> uint8_t
    {
        return _mapId;
    }

    auto GameStartEvent::getEndpoint(void) const -> const game::network::Endpoint &
    {
        return _endpoint;
    }
}
