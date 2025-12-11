/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputEvent
*/

#pragma once

#include <ostream>
#include "enums/GameAction.hpp"
#include "events/Event.hpp"

namespace rtype::events
{
    class InputEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Input Event object
             *
             * @param origin EventOrigin
             * @param networkId int
             * @param action GameAction
             */
            InputEvent(EventOrigin origin, int networkId, rtype::enums::GameAction action);

            /**
             * @brief Destroy the Input Event object
             */
            ~InputEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return int The network ID
             */
            auto getNetworkID(void) const -> int;

            /**
             * @brief Get the Action object
             *
             * @return GameAction The action
             */
            auto getAction(void) const -> rtype::enums::GameAction;

        private:
            /**
             * @brief The network ID
             */
            int _networkId;

            /**
             * @brief The action
             */
            rtype::enums::GameAction _action;
    };

    /**
     * @brief Stream insertion operator for InputEvent
     *
     * @param os Output stream
     * @param event InputEvent to insert into the stream
     * @return std::ostream& Reference to the output stream
     */
    auto operator<<(std::ostream &os, const InputEvent &event) -> std::ostream &;
}
