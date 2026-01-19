/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyKickEvent
*/

#pragma once

#include <ostream>
#include <string>
#include "events/Event.hpp"

namespace rtype::events
{
    class LobbyKickEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Lobby Kick Event object
             *
             * @param origin The origin of the event
             * @param ownerNetworkId The owner network ID
             * @param kickedNetworkId The kicked network ID
             */
            LobbyKickEvent(enums::EventOrigin origin, uint32_t kickedNetworkId, const game::network::Endpoint &endpoint);

            /**
             * @brief Destroy the Lobby Fetch Event object
             */
            ~LobbyKickEvent() = default;

            /**
             * @brief Get the Kicked Network ID object
             *
             * @return The kicked network ID
             */
            auto getKickedNetworkId(void) const -> uint32_t;

            /**
             * @brief Set the Kicked Network ID object
             *
             * @param kickedNetworkId The kicked network ID
             */
            auto setKickedNetworkId(uint32_t kickedNetworkId) -> void = delete;

        private:
            /**
             * @brief The kicked network ID
             */
            uint32_t _kickedNetworkId;
    };

    /**
     * @brief Overload the << operator for LobbyKickEvent
     *
     * @param os The output stream
     * @param event The LobbyKickEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const LobbyKickEvent &event) -> std::ostream &;
}
