/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameFinishedEvent
*/

#pragma once

#include <cstdint>
#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class GameFinishedEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Game Finished Event object
             * 
             * @param origin The origin of the event
             * @param isWin true if the player won, false otherwise
             */
            GameFinishedEvent(enums::EventOrigin origin, bool isWin);

            /**
             * @brief Destroy the Game Finished Event object
             */
            ~GameFinishedEvent() = default;

            /**
             * @brief Get the Is Win object
             * 
             * @return true if won, false if lost
             */
            auto getIsWin(void) const -> bool;

        private:
            /**
             * @brief is win
             */
            bool _isWin;
    };

    /**
     * @brief Stream insertion operator for GameFinishedEvent
     *
     * @param os The output stream
     * @param event The GameFinishedEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const GameFinishedEvent &) -> std::ostream &;
}
