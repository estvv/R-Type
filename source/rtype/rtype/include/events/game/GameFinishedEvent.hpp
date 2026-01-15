/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameFinishedEvent
*/

#pragma once

#include <ostream>
#include <cstdint>
#include "events/Event.hpp"

namespace rtype::events
{
    class GameFinishedEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Game Finished Event object
             */
            GameFinishedEvent(enums::EventOrigin origin, uint8_t sceneId);

            /**
             * @brief Destroy the Game Finished Event object
             */
            ~GameFinishedEvent() = default;

            /**
             * @brief Get the Scene Id
             *
             * @return The scene id
             */
            auto getSceneId(void) const -> uint8_t;

        private:
            /**
             * @brief The scene id to switch to after the game ends
             */
            uint8_t _sceneId;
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
