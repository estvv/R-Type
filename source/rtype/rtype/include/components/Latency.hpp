/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Latency.hpp
*/

#pragma once

#include <cstdint>

namespace rtype::components
{
    class Latency
    {
        public:
            /**
             * @brief Construct a new Latency object
             *
             * @param latency Initial latency value in milliseconds
             */
            Latency(uint16_t latency = 0);

            /**
             * @brief Destroy the Latency object
             */
            ~Latency() = default;

            /**
             * @brief Get the latency value
             *
             * @return The latency in ms
             */
            auto getLatency() const -> uint16_t;

            /**
             * @brief Set the latency value
             *
             * @param latency New latency value in ms
             */
            auto setLatency(uint16_t latency) -> void;

        private:
            /**
             * @brief The latency value
             */
            uint16_t _latency;
    };
}
