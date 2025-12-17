/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PongEvent
*/

#pragma once

#include <string>
#include "events/Event.hpp"
#include "network/Endpoint.hpp"

namespace rtype::events
{
    class PongEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Pong Event object
             *
             * @param origin The origin of the event
             * @param sender The endpoint of the sender
             * @param ms The int object
             */
            PongEvent(EventOrigin origin, const game::network::Endpoint &sender, int ms);

            /**
             * @brief Destroy the Pong Event object
             */
            ~PongEvent() = default;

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
            auto getMS(void) const -> int;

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
            auto setMS(int ms) -> void = delete;

        private:
            /**
             * @brief The endpoint of the sender
             */
            game::network::Endpoint _sender;

            /**
             * @brief The string object
             */
            int _ms;
    };

    /**
     * @brief Overload the output stream operator for PongEvent
     *
     * @param os The output stream
     * @param event The PongEvent object
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const PongEvent &event) -> std::ostream &;
}
