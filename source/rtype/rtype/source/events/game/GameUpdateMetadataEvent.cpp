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
        return os << "GameUpdateMetadataEvent { networkId: " << event.getNetworkId() << ", score: " << event.getScore() << ", latency: " << event.getLatency() << ", username: " << event.getUsername()
                  << ", life: " << static_cast<int>(event.getLife()) << " }";
    }

    GameUpdateMetadataEvent::GameUpdateMetadataEvent(enums::EventOrigin origin, uint32_t networkId, uint32_t score, uint16_t latency, const std::string &username, int16_t life) :
        Event(origin), _networkId(networkId), _score(score), _latency(latency), _username(username), _life(life)
    {
    }

    auto GameUpdateMetadataEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto GameUpdateMetadataEvent::getScore(void) const -> uint32_t
    {
        return this->_score;
    }

    auto GameUpdateMetadataEvent::getLatency(void) const -> uint16_t
    {
        return this->_latency;
    }

    auto GameUpdateMetadataEvent::getUsername(void) const -> const std::string &
    {
        return this->_username;
    }

    auto GameUpdateMetadataEvent::getLife(void) const -> int16_t
    {
        return this->_life;
    }
}
