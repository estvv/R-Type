/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameStartEvent
*/

#include "events/game/GameStartEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameStartEvent &event) -> std::ostream &
    {
        return os << "GameStartEvent { mapId: " << static_cast<int>(event.getMapId()) << ", controllablePlayerNetworkId: " << event.getControllablePlayerNetworkId() << " }";
    }

    GameStartEvent::GameStartEvent(enums::EventOrigin origin, uint8_t mapId, uint32_t controllablePlayerNetworkId) :
        Event(origin), _mapId(mapId), _controllablePlayerNetworkId(controllablePlayerNetworkId)
    {
    }

    auto GameStartEvent::getMapId(void) const -> uint8_t
    {
        return _mapId;
    }

    auto GameStartEvent::getControllablePlayerNetworkId(void) const -> uint32_t
    {
        return _controllablePlayerNetworkId;
    }
}
