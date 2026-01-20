/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameUpdateMetadataEvent
*/

#pragma once

#include <ostream>
#include "events/Event.hpp"

namespace rtype::events
{
    class GameUpdateMetadataEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Ready Event object
             */
            GameUpdateMetadataEvent(enums::EventOrigin origin, uint32_t networkId, uint32_t score, uint16_t latency, const std::string &username, int16_t life);

            /**
             * @brief Destroy the Ready Event object
             */
            ~GameUpdateMetadataEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return The network ID
             */
            auto getNetworkId(void) const -> uint32_t;

            /**
             * @brief Get the Score object
             *
             * @return The score
             */
            auto getScore(void) const -> uint32_t;

            /**
             * @brief Get the Latency object
             *
             * @return The latency
             */
            auto getLatency(void) const -> uint16_t;

            /**
             * @brief Get the Username object
             *
             * @return The username
             */
            auto getUsername(void) const -> const std::string &;

            /**
             * @brief Get the Life object
             *
             * @return The life
             */
            auto getLife(void) const -> int16_t;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId The network ID
             */
            auto setNetworkId(uint32_t networkId) -> void = delete;

            /**
             * @brief Set the Score object
             *
             * @param score The score
             */
            auto setScore(uint32_t score) -> void = delete;

            /**
             * @brief Set the Latency object
             *
             * @param latency The latency
             */
            auto setLatency(uint16_t latency) -> void = delete;

            /**
             * @brief Set the Username object
             *
             * @param username The username
             */
            auto setUsername(const std::string &username) -> void = delete;

            /**
             * @brief Set the Life object
             *
             * @param life The life
             */
            auto setLife(int16_t life) -> void = delete;

        private:
            /**
             * @brief The network ID
             */
            uint32_t _networkId;

            /**
             * @brief The score
             */
            uint32_t _score;

            /**
             * @brief The latency
             */
            uint16_t _latency;

            /**
             * @brief The username
             */
            std::string _username;

            /**
             * @brief The life
             */
            int16_t _life;
    };

    /**
     * @brief Overload the << operator for GameUpdateMetadataEvent
     *
     * @param os The output stream
     * @param event The GameUpdateMetadataEvent to output
     * @return The output stream
     */
    auto operator<<(std::ostream &os, const GameUpdateMetadataEvent &event) -> std::ostream &;
}
