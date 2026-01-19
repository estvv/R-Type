/*
** EPITECH PROJECT, 2026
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
             * @brief Construct a new GameClientActionEvent object
             *
             * @param origin The origin of the event
             * @param networkId The network ID of the client
             * @param action The action performed
             * @param sequenceId The sequence ID of the action (optional, default 0)
             * @param dt The delta time since the last frame (optional, default 0.0f)
             */
            GameClientActionEvent(enums::EventOrigin origin, uint32_t networkId, rtype::enums::GameAction action, uint32_t sequenceId = 0, float dt = 0.0F);

            /**
             * @brief Destroy the GameClientActionEvent object
             */
            ~GameClientActionEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Action object
             *
             * @return The action
             */
            auto getAction(void) const -> rtype::enums::GameAction;

            /**
             * @brief Get the Sequence ID
             *
             * @return The sequence ID
             */
            auto getSequenceId(void) const -> uint32_t;

            /**
             * @brief Get the Delta Time
             *
             * @return The delta time
             */
            auto getDt(void) const -> float;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The new network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Action object
             *
             * @param action The new action
             */
            auto setAction(rtype::enums::GameAction action) -> void = delete;

            /**
             * @brief Set the Sequence ID
             *
             * @param sequenceId The new sequence ID
             */
            auto setSequenceId(uint32_t sequenceId) -> void = delete;

        private:
            /**
             * @brief The network ID of the client
             */
            uint32_t _networkId;

            /**
             * @brief The action performed
             */
            rtype::enums::GameAction _action;

            /**
             * @brief The sequence ID of the action
             */
            uint32_t _sequenceId;

            /**
             * @brief The delta time since the last frame
             */
            float _dt;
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
