/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** UIButtonExitEvent.hpp
*/

#pragma once

#include <ostream>
#include <string>

#include "events/Event.hpp"

namespace rtype::events
{
    class UIButtonExitEvent : public Event
    {
        public:
            /**
             * @brief Construct a new UI Button Exit Event object
             *
             * @param origin The origin of the event
             * @param action The action string to be triggered
             */
            UIButtonExitEvent();

            /**
             * @brief Destroy the UI Button Exit Event object
             */
            ~UIButtonExitEvent() = default;
    };

    /**
     * @brief Overload the << operator for UIButtonExitEvent
     */
    auto operator<<(std::ostream &os, const UIButtonExitEvent &) -> std::ostream &;
}
