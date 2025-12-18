/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** SendMessageEvent
*/

#pragma once

#include <string>
#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class SendMessageEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Send Message Event object
             *
             * @param origin The origin of the event
             * @param message The message to send
             */
            SendMessageEvent(enums::EventOrigin origin, uint32_t senderNetworkId, const std::string &message);

            /**
             * @brief Destroy the Send Message Event object
             */
            ~SendMessageEvent() = default;

            /**
             * @brief Get the Sender Network ID object
             *
             * @return The sender network ID
             */
            auto getSenderNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Message object
             *
             * @return The message to send
             */
            auto getMessage(void) const -> const std::string &;

            /**
             * @brief Set the Sender Network ID object
             *
             * @param senderNetworkId The sender network ID
             */
            auto setSenderNetworkId(uint32_t senderNetworkId) -> void = delete;

            /**
             * @brief Set the Message object
             *
             * @param message The message to send
             */
            auto setMessage(const std::string &message) -> void = delete;

        private:
            /**
             * @brief The sender network ID
             */
            uint32_t _senderNetworkId;

            /**
             * @brief The message to send
             */
            std::string _message;
    };

    /**
     * @brief Overload the << operator for SendMessageEvent
     *
     * @param os The output stream
     * @param event The SendMessageEvent to output
     * @return std::ostream& The output stream
     */
    auto operator<<(std::ostream &os, const SendMessageEvent &event) -> std::ostream &;
}
