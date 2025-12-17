/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Mutex
*/

#pragma once

#include <mutex>

namespace engine::utils
{
    /**
     * @brief Mutex class for thread synchronization
     */
    class Mutex
    {
        public:
            /**
             * @brief Construct a new Mutex object
             */
            Mutex(void) = default;

            /**
             * @brief Destroy the Mutex object
             */
            ~Mutex() = default;

            /**
             * @brief Lock the mutex
             */
            auto lock(void) -> void;

            /**
             * @brief Unlock the mutex
             */
            auto unlock(void) -> void;

            /**
             * @brief Try to lock the mutex
             * @return true if the mutex was locked, false otherwise
             */
            auto tryLock(void) -> bool;

            /**
             * @brief Get the underlying mutex instance
             * @return std::mutex& reference to the underlying mutex
             */
            auto getInstance(void) -> std::mutex &;

        private:
            /**
             * @brief The underlying mutex instance
             */
            std::mutex _mutex;
    };

    /**
     * @brief Scoped lock class for automatic mutex locking and unlocking
     */
    class ScopedLock
    {
        public:
            /**
             * @brief Construct a new Scoped Lock object
             *
             * @param mutex The mutex to lock
             */
            ScopedLock(Mutex &mutex);

            /**
             * @brief Destroy the Scoped Lock object
             */
            ~ScopedLock() = default;

        private:
            /**
             * @brief The lock guard instance
             */
            std::lock_guard<std::mutex> _lock;
    };
}
