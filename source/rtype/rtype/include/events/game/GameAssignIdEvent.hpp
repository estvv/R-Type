/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameAssignIdEvent
*/

#pragma once

#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class GameAssignIdEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Game Assign Id Event object
             *
             * @param origin The origin of the event
             * @param clientNetworkId The client network ID
             * @param playerNetworkId The player network ID
             * @param endpoint The network endpoint of the issuer (optional)
             */
            GameAssignIdEvent(enums::EventOrigin origin, uint32_t clientNetworkId, uint32_t playerNetworkId);

            /**
             * @brief Destroy the Game Assign Id Event object
             */
            ~GameAssignIdEvent() = default;

            /**
             * @brief Get the Client Network Id object
             *
             * @return The client network ID
             */
            auto getClientNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Player Network Id object
             *
             * @return The player network ID
             */
            auto getPlayerNetworkId(void) const -> uint32_t;

        private:
            /**
             * @brief The client network ID
             */
            uint32_t _clientNetworkId;

            /**
             * @brief The player network ID
             */
            uint32_t _playerNetworkId;
    };

    /**
     * @brief Stream insertion operator for GameAssignIdEvent
     *
     * @param os The output stream
     * @param event The GameAssignIdEvent to insert
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const GameAssignIdEvent &event) -> std::ostream &;
}
