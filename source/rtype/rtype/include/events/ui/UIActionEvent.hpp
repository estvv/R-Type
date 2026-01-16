/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** UIActionEvent.hpp
*/

#pragma once

#include <ostream>
#include <string>

#include "events/Event.hpp"

namespace rtype::events
{
    class UIActionEvent : public Event
    {
        public:
            /**
             * @brief Construct a new UI Action Event object
             *
             * @param origin The origin of the event
             * @param action The action string to be triggered
             */
            UIActionEvent(enums::EventOrigin origin, const std::string &action);

            /**
             * @brief Destroy the UI Action Event object
             */
            ~UIActionEvent() = default;

            /**
             * @brief Get the Action object
             *
             * @return The action string
             */
            auto getAction(void) const -> const std::string &;

        private:
            /**
             * @brief The action string
             */
            std::string _action;
    };

    /**
     * @brief Overload the << operator for UIActionEvent
     */
    auto operator<<(std::ostream &os, const UIActionEvent &event) -> std::ostream &;
}
