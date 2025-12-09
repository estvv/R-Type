/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConnectEvent
*/

#pragma once

#include <string>
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class ConnectEvent
    {
        public:
            /**
             * @brief Construct a new Ping Event object
             *
             * @param sender The endpoint of the sender
             * @param ms The int object
             */
            ConnectEvent(const game::network::Endpoint &sender, std::string playerUsername);

            /**
             * @brief Destroy the Ping Event object
             */
            ~ConnectEvent() = default;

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
            auto setPlayerUsername(std::string playerUsername) -> void = delete;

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
}
