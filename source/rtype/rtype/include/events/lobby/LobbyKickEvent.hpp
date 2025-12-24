/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyKickEvent
*/

#pragma once

#include <string>
#include <ostream>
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
            LobbyKickEvent(enums::EventOrigin origin, uint32_t ownerNetworkId, uint32_t kickedNetworkId);

            /**
             * @brief Destroy the Lobby Fetch Event object
             */
            ~LobbyKickEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The owner network ID
             */
            auto getOwnerNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Kicked Network ID object
             *
             * @return The kicked network ID
             */
            auto getKickedNetworkId(void) const -> uint32_t;

            /**
             * @brief Set the Owner Network ID object
             *
             * @param ownerNetworkId The owner network ID
             */
            auto setOwnerNetworkId(uint32_t ownerNetworkId) -> void = delete;

            /**
             * @brief Set the Kicked Network ID object
             *
             * @param kickedNetworkId The kicked network ID
             */
            auto setKickedNetworkId(uint32_t kickedNetworkId) -> void = delete;

        private:
            /**
             * @brief The owner network ID
             */
            uint32_t _ownerNetworkId;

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
