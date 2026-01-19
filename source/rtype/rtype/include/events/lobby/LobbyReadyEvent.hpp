/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyReadyEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyReadyEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Ready Event object
             */
            LobbyReadyEvent(enums::EventOrigin origin, uint32_t networkId, bool isReady);

            /**
             * @brief Destroy the Lobby Ready Event object
             */
            ~LobbyReadyEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Is Ready object
             *
             * @return true if the player is ready, false otherwise
             */
            auto getIsReady(void) const -> bool;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;

            /**
             * @brief Is the player ready
             */
            bool _isReady;
    };

    /**
     * @brief Overload the output stream operator for LobbyReadyEvent
     *
     * @param os The output stream
     * @param event The LobbyReadyEvent to output
     * @return std::ostream& The output stream
     */
    auto operator<<(std::ostream &os, const LobbyReadyEvent &) -> std::ostream &;
}
