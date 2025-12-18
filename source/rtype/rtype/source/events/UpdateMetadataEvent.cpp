/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** UpdateMetadataEvent
*/

#include "events/UpdateMetadataEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const UpdateMetadataEvent &event) -> std::ostream &
    {
        return os << "UpdateMetadataEvent { networkId: " << event.getNetworkId() << ", score: " << event.getScore() << ", latency: " << event.getLatency() << " }";
    }

    UpdateMetadataEvent::UpdateMetadataEvent(enums::EventOrigin origin, uint32_t networkId, uint32_t score, uint16_t latency) :
        Event(origin), _networkId(networkId), _score(score), _latency(latency)
    {
    }

    auto UpdateMetadataEvent::getNetworkId(void) const -> uint32_t
    {
        return _networkId;
    }

    auto UpdateMetadataEvent::getScore(void) const -> uint32_t
    {
        return _score;
    }

    auto UpdateMetadataEvent::getLatency(void) const -> uint16_t
    {
        return _latency;
    }
}
