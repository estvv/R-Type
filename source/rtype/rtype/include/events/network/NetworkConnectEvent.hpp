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
             * @param username The username of the player
             * @param endpoint The endpoint of the player (optional)
             */
            NetworkConnectEvent(enums::EventOrigin origin, const std::string &username, const game::network::Endpoint &endpoint = game::network::Endpoint());

            /**
             * @brief Destroy the Network Connect Event object
             */
            ~NetworkConnectEvent() = default;

            /**
             * @brief Get the Data object
             *
             * @return The string object
             */
            auto getUsername(void) const -> std::string;

            /**
             * @brief Get the Endpoint object
             *
             * @return The endpoint object
             */
            auto getEndpoint(void) const -> game::network::Endpoint;

            /**
             * @brief Set the Data object
             *
             * @param data The string object
             */
            auto setUsername(const std::string &username) -> void = delete;

        private:
            /**
             * @brief The string object
             */
            std::string _username;

            /**
             * @brief The endpoint object
             */
            game::network::Endpoint _endpoint;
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
