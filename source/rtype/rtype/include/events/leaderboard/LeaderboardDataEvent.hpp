/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LeaderboardDataEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LeaderboardDataEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Leaderboard Data Event
             *
             * @param origin Origin of the event
             * @param targetNetworkId The client who requested the data (or 0 for broadcast/local)
             * @param playerName The player's name
             * @param gamesPlayed Total games played
             * @param gamesWon Total games won
             * @param gamesLost Total games lost
             * @param bulletsFired Total bullets fired
             * @param bulletsHit Total bullets hit
             * @param winRate Win rate percentage
             * @param accuracy Accuracy percentage
             * @param rank Player's rank
             */
            LeaderboardDataEvent(enums::EventOrigin origin, uint32_t targetNetworkId, const std::string &playerName, int gamesPlayed, int gamesWon, int gamesLost, int bulletsFired, int bulletsHit,
                                 float winRate, float accuracy, int rank);

            /**
             * @brief Destroy the Leaderboard Data Event object
             */
            ~LeaderboardDataEvent() = default;

            /**
             * @brief Get the Target Network Id object
             *
             * @return uint32_t
             */
            auto getTargetNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Player Name object
             *
             * @return const std::string&
             */
            auto getPlayerName(void) const -> const std::string &;

            /**
             * @brief Get the Games Played object
             *
             * @return int
             */
            auto getGamesPlayed(void) const -> int;

            /**
             * @brief Get the Games Won object
             *
             * @return int
             */
            auto getGamesWon(void) const -> int;

            /**
             * @brief Get the Games Lost object
             *
             * @return int
             */
            auto getGamesLost(void) const -> int;

            /**
             * @brief Get the Bullets Fired object
             *
             * @return int
             */
            auto getBulletsFired(void) const -> int;

            /**
             * @brief Get the Bullets Hit object
             *
             * @return int
             */
            auto getBulletsHit(void) const -> int;

            /**
             * @brief Get the Win Rate object
             *
             * @return float
             */
            auto getWinRate(void) const -> float;

            /**
             * @brief Get the Accuracy object
             *
             * @return float
             */
            auto getAccuracy(void) const -> float;

            /**
             * @brief Get the Rank object
             *
             * @return int
             */
            auto getRank(void) const -> int;

        private:
            /**
             * @brief The target network ID
             */
            uint32_t _targetNetworkId;

            /**
             * @brief The player's name
             */
            std::string _playerName;

            /**
             * @brief Total games played
             */
            int _gamesPlayed;

            /**
             * @brief Total games won
             */
            int _gamesWon;

            /**
             * @brief Total games lost
             */
            int _gamesLost;

            /**
             * @brief Total bullets fired
             */
            int _bulletsFired;

            /**
             * @brief Total bullets hit
             */
            int _bulletsHit;

            /**
             * @brief Win rate percentage
             */
            float _winRate;

            /**
             * @brief Accuracy percentage
             */
            float _accuracy;

            /**
             * @brief Player's rank
             */
            int _rank;
    };

    /**
     * @brief Overload the << operator for LeaderboardDataEvent
     *
     * @param os The output stream
     * @param event The LeaderboardDataEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LeaderboardDataEvent &event) -> std::ostream &;
}
