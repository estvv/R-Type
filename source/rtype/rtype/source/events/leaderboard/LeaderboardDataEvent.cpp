/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LeaderboardDataEvent
*/

#include "events/leaderboard/LeaderboardDataEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LeaderboardDataEvent &event) -> std::ostream &
    {
        return os << "LeaderboardDataEvent { target: " << event.getTargetNetworkId() << ", player: " << event.getPlayerName() << ", rank: " << event.getRank() << " }";
    }

    LeaderboardDataEvent::LeaderboardDataEvent(enums::EventOrigin origin, uint32_t targetNetworkId, const std::string &playerName, int gamesPlayed, int gamesWon, int gamesLost, int bulletsFired,
                                               int bulletsHit, float winRate, float accuracy, int rank) :
        Event(origin),
        _targetNetworkId(targetNetworkId),
        _playerName(playerName),
        _gamesPlayed(gamesPlayed),
        _gamesWon(gamesWon),
        _gamesLost(gamesLost),
        _bulletsFired(bulletsFired),
        _bulletsHit(bulletsHit),
        _winRate(winRate),
        _accuracy(accuracy),
        _rank(rank)
    {
    }

    auto LeaderboardDataEvent::getTargetNetworkId(void) const -> uint32_t
    {
        return _targetNetworkId;
    }

    auto LeaderboardDataEvent::getPlayerName(void) const -> const std::string &
    {
        return _playerName;
    }

    auto LeaderboardDataEvent::getGamesPlayed(void) const -> int
    {
        return _gamesPlayed;
    }

    auto LeaderboardDataEvent::getGamesWon(void) const -> int
    {
        return _gamesWon;
    }

    auto LeaderboardDataEvent::getGamesLost(void) const -> int
    {
        return _gamesLost;
    }

    auto LeaderboardDataEvent::getBulletsFired(void) const -> int
    {
        return _bulletsFired;
    }

    auto LeaderboardDataEvent::getBulletsHit(void) const -> int
    {
        return _bulletsHit;
    }

    auto LeaderboardDataEvent::getWinRate(void) const -> float
    {
        return _winRate;
    }

    auto LeaderboardDataEvent::getAccuracy(void) const -> float
    {
        return _accuracy;
    }

    auto LeaderboardDataEvent::getRank(void) const -> int
    {
        return _rank;
    }
}
