/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkConnectEvent
*/

#pragma once

#include <string>
#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class NetworkConnectEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Network Connect Event object
             *
             * @param origin The origin of the event
             * @param sender The endpoint of the sender
             * @param ms The int object
             */
            NetworkConnectEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, const std::string &playerUsername);

            /**
             * @brief Destroy the Network Connect Event object
             */
            ~NetworkConnectEvent() = default;

            /**
             * @brief Get the Sender object
             *
             * @return The endpoint of the sender
             */
            auto getSender(void) const -> game::network::Endpoint;

            /**
             * @brief Get the Data object
             *
             * @return The string object
             */
            auto getPlayerUsername(void) const -> std::string;

            /**
             * @brief Set the Sender object
             *
             * @param sender The endpoint of the sender
             */
            auto setSender(const game::network::Endpoint &sender) -> void = delete;

            /**
             * @brief Set the Data object
             *
             * @param data The string object
             */
            auto setPlayerUsername(const std::string &playerUsername) -> void = delete;

        private:
            /**
             * @brief The endpoint of the sender
             */
            game::network::Endpoint _sender;

            /**
             * @brief The string object
             */
            std::string _playerUsername;
    };

    /**
     * @brief Overload the output stream operator for NetworkConnectEvent
     *
     * @param os The output stream
     * @param event The NetworkConnectEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const NetworkConnectEvent &event) -> std::ostream &;
}
