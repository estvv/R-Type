/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameFinishedEvent
*/

#include "events/game/GameFinishedEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameFinishedEvent &event) -> std::ostream &
    {
        return os << "GameFinishedEvent { isWin: " << (event.getIsWin() ? "true" : "false") << " }";
    }

    GameFinishedEvent::GameFinishedEvent(enums::EventOrigin origin, bool isWin) :
        Event(origin), _isWin(isWin)
    {
    }

    auto GameFinishedEvent::getIsWin(void) const -> bool
    {
        return this->_isWin;
    }
}
