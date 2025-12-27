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
        return os << "GameStartEvent { mapId: " << static_cast<int>(event.getMapId()) << " }";
    }

    GameStartEvent::GameStartEvent(enums::EventOrigin origin, uint8_t mapId) :
        Event(origin), _mapId(mapId)
    {
    }

    auto GameStartEvent::getMapId(void) const -> uint8_t
    {
        return _mapId;
    }
}
