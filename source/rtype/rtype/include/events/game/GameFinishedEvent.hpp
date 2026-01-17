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
             */
            GameFinishedEvent(enums::EventOrigin origin);

            /**
             * @brief Destroy the Game Finished Event object
             */
            ~GameFinishedEvent() = default;

        private:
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
