/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Timer
*/

#pragma once

#include <chrono>

namespace engine
{
    /**
     * @brief A simple Timer class for measuring elapsed time
     */
    class Timer
    {
        public:
            /**
             * @brief Construct a new Timer object
             */
            Timer();

            /**
             * @brief Destroy the Timer object
             */
            ~Timer() = default;

            /**
             * @brief Restart the timer
             */
            auto restart(void) -> void;

            /**
             * @brief Get the elapsed time in seconds since the last restart
             *
             * @return double Elapsed time in seconds
             */
            auto getSeconds(void) const -> double;

            /**
             * @brief Get the elapsed time in milliseconds since the last restart
             *
             * @return double Elapsed time in milliseconds
             */
            auto getMilliseconds(void) const -> double;

        private:
            /**
             * @brief Time point representing the start time of the timer
             */
            std::chrono::time_point<std::chrono::high_resolution_clock> _start;
    };
}
