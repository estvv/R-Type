/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyJoinAckEvent
*/

#pragma once

#include <ostream>
#include <string>
#include <vector>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyJoinAckEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Join Ack Event object
             *
             * @param origin The origin of the event
             * @param status The status of the join request
             */
            LobbyJoinAckEvent(enums::EventOrigin origin, uint8_t status);

            /**
             * @brief Destroy the Lobby Join Ack Event object
             */
            ~LobbyJoinAckEvent() = default;

            /**
             * @brief Get the Status object
             *
             * @return The status of the join request
             */
            auto getStatus(void) const -> uint8_t;

            /**
             * @brief Set the Status object
             *
             * @param status The status of the join request
             */
            auto setStatus(uint8_t status) -> void = delete;

        private:
            /**
             * @brief The status of the join request
             */
            uint8_t _status;
    };

    /**
     * @brief Overload the << operator for LobbyJoinAckEvent
     *
     * @param os The output stream
     * @param event The LobbyJoinAckEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyJoinAckEvent &event) -> std::ostream &;
}
