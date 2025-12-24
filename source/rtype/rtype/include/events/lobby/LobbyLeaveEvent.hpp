/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyLeaveEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyLeaveEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Leave Event object
             *
             * @param origin The origin of the event
             * @param networkId The network ID
             */
            LobbyLeaveEvent(enums::EventOrigin origin, uint32_t networkId);

            /**
             * @brief Destroy the Lobby Leave Event object
             */
            ~LobbyLeaveEvent() = default;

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
     * @brief Overload the << operator for LobbyLeaveEvent
     *
     * @param os The output stream
     * @param event The LobbyLeaveEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyLeaveEvent &event) -> std::ostream &;
}
