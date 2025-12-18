/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DisconnectEvent
*/

#pragma once

#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class DisconnectEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Disconnect Event object
             *
             * @param origin The origin of the event
             * @param sender The endpoint of the sender
             */
            DisconnectEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, uint32_t networkId);

            /**
             * @brief Destroy the Disconnect Event object
             */
            ~DisconnectEvent() = default;

            /**
             * @brief Get the Sender object
             *
             * @return The endpoint of the sender
             */
            auto getSender(void) const -> game::network::Endpoint;

            /**
             * @brief Get the Network Id object
             *
             * @return The network ID of the disconnected entity
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Set the Sender object
             *
             * @param sender The endpoint of the sender
             */
            auto setSender(const game::network::Endpoint &sender) -> void = delete;

            /**
             * @brief Set the Network Id object
             *
             * @param networkId The network ID of the disconnected entity
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

        private:
            /**
             * @brief The endpoint of the sender
             */
            game::network::Endpoint _sender;

            /**
             * @brief The network ID of the disconnected entity
             */
            uint32_t _networkId;
    };

    /**
     * @brief Overload the output stream operator for DisconnectEvent
     *
     * @param os The output stream
     * @param event The DisconnectEvent object
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const DisconnectEvent &event) -> std::ostream &;
}
