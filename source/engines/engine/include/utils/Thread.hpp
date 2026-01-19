/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Thread
*/

#pragma once

#include <functional>
#include <thread>
#include <utility>

namespace engine::utils
{
    /**
     * @brief Thread class for managing threads
     */
    class Thread
    {
        public:
            /**
             * @brief Construct a new Thread object
             */
            Thread(void) = default;

            /**
             * @brief Destroy the Thread object
             */
            ~Thread();

            /**
             * @brief Construct a new Thread object
             */
            Thread(const Thread &) = delete;

            /**
             * @brief Construct a new Thread object
             */
            Thread(Thread &&) = default;

            /**
             * @brief Assignment operator
             *
             * @return Thread& reference to the assigned Thread object
             */
            auto operator=(const Thread &) -> Thread & = delete;

            /**
             * @brief Move assignment operator
             *
             * @return Thread& reference to the assigned Thread object
             */
            auto operator=(Thread &&) -> Thread & = default;

            /**
             * @brief Start the thread with the given function and arguments
             *
             * @tparam Function Type of the function to run in the thread
             * @tparam Args Types of the arguments to pass to the function
             * @param func The function to run in the thread
             * @param args The arguments to pass to the function
             */
            template <typename Function, typename... Args>
            auto start(Function &&func, Args &&...args) -> void;

            /**
             * @brief Stop the thread by joining it
             */
            auto stop(void) -> void;

        private:
            /**
             * @brief The thread instance
             */
            std::thread _thread;
    };
}

#include "utils/Thread.tpp"
