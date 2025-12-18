/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** StartGameEvent
*/

#include "events/StartGameEvent.hpp"

namespace rtype::events
{
    StartGameEvent::StartGameEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t playerCounter) :
        Event(origin), _networkId(networkId), _playerCounter(playerCounter)
    {
    }

    auto StartGameEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto StartGameEvent::getPlayerCounter(void) const -> uint8_t
    {
        return this->_playerCounter;
    }
}
