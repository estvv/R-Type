/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameUpdateMetadataEvent
*/

#include "events/game/GameUpdateMetadataEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameUpdateMetadataEvent &event) -> std::ostream &
    {
        return os << "GameUpdateMetadataEvent { networkId: " << event.getNetworkId() << ", score: " << event.getScore() << ", latency: " << event.getLatency() << " }";
    }

    GameUpdateMetadataEvent::GameUpdateMetadataEvent(enums::EventOrigin origin, uint32_t networkId, uint32_t score, uint16_t latency) :
        Event(origin), _networkId(networkId), _score(score), _latency(latency)
    {
    }

    auto GameUpdateMetadataEvent::getNetworkId(void) const -> uint32_t
    {
        return _networkId;
    }

    auto GameUpdateMetadataEvent::getScore(void) const -> uint32_t
    {
        return _score;
    }

    auto GameUpdateMetadataEvent::getLatency(void) const -> uint16_t
    {
        return _latency;
    }
}
