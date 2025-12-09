/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputEvent
*/

#pragma once

#include "events/Event.hpp"
#include "enums/GameAction.hpp"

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
            InputEvent(EventOrigin origin, int networkId, int x, int y, bool shoot);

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
}
