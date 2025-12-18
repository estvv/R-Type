/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** FinishedGameEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class FinishedGameEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Finished Game Event object
             */
            FinishedGameEvent(enums::EventOrigin origin);

            /**
             * @brief Destroy the Finished Game Event object
             */
            ~FinishedGameEvent() = default;
    };

    /**
     * @brief Stream insertion operator for FinishedGameEvent
     *
     * @param os The output stream
     * @param event The FinishedGameEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const FinishedGameEvent &) -> std::ostream &;
}
