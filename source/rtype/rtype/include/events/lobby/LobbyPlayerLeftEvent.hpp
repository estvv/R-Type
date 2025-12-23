/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyPlayerLeftEvent
*/

#pragma once

#include <string>
#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyPlayerLeftEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Player Left Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID
             */
            LobbyPlayerLeftEvent(enums::EventOrigin origin, uint32_t networkId);

            /**
             * @brief Destroy the Lobby Player Left Event object
             */
            ~LobbyPlayerLeftEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;
    };

    /**
     * @brief Overload the << operator for LobbyPlayerLeftEvent
     *
     * @param os The output stream
     * @param event The LobbyPlayerLeftEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyPlayerLeftEvent &event) -> std::ostream &;
}
