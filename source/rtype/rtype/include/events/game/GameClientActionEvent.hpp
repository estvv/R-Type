/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameClientAction
*/

#pragma once

#include <ostream>
#include "enums/GameAction.hpp"
#include "events/Event.hpp"

namespace rtype::events
{
    class GameClientActionEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Client Action object
             *
             * @param origin EventOrigin
             * @param networkId int
             * @param action GameAction
             */
            GameClientActionEvent(enums::EventOrigin origin, uint32_t networkId, rtype::enums::GameAction action);

            /**
             * @brief Destroy the Input Event object
             */
            ~GameClientActionEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return int The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Action object
             *
             * @return GameAction The action
             */
            auto getAction(void) const -> rtype::enums::GameAction;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Action object
             *
             * @param action The action
             */
            auto setAction(rtype::enums::GameAction action) -> void = delete;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;

            /**
             * @brief The action
             */
            rtype::enums::GameAction _action;
    };

    /**
     * @brief Stream insertion operator for GameClientActionEvent
     *
     * @param os Output stream
     * @param event GameClientActionEvent to insert into the stream
     * @return Reference to the output stream
     */
    auto operator<<(std::ostream &os, const GameClientActionEvent &event) -> std::ostream &;
}
