/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameFinishedEvent
*/

#include "events/game/GameFinishedEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameFinishedEvent &event) -> std::ostream &
    {
        return os << "GameFinishedEvent { sceneId: " <<  static_cast<unsigned int>(event.getSceneId()) << " }";
    }

    GameFinishedEvent::GameFinishedEvent(enums::EventOrigin origin, uint8_t sceneId) :
        Event(origin), _sceneId(sceneId)
    {
    }

    auto GameFinishedEvent::getSceneId(void) const -> uint8_t
    {
        return this->_sceneId;
    }
}
