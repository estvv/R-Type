/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameUpdateScrollEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class GameUpdateScrollEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Game Update Scroll Event object
             *
             * @param origin The origin of the event
             * @param speed The new scroll speed
             * @param offset The new scroll offset
             */
            GameUpdateScrollEvent(enums::EventOrigin origin, float speed, float offset);

            /**
             * @brief Destroy the Game Update Scroll Event object
             */
            ~GameUpdateScrollEvent() = default;

            /**
             * @brief Get the Speed object
             *
             * @return The scroll speed
             */
            auto getSpeed(void) const -> float;

            /**
             * @brief Get the Offset object
             *
             * @return The scroll offset
             */
            auto getOffset(void) const -> float;

        private:
            /**
             * @brief The scroll speed
             */
            float _speed;

            /**
             * @brief The scroll offset
             */
            float _offset;
    };

    /**
     * @brief Overload the << operator for GameUpdateScrollEvent
     *
     * @param os The output stream
     * @param event The GameUpdateScrollEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const GameUpdateScrollEvent &event) -> std::ostream &;
}
