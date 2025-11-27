/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Mutex
*/

#pragma once

#include <mutex>

namespace utils
{
    class Mutex
    {
        public:
            Mutex(void) = default;
            ~Mutex()    = default;

            auto lock(void) -> void;
            auto unlock(void) -> void;
            auto tryLock(void) -> bool;
            auto getInstance(void) -> std::mutex &;

        private:
            std::mutex _mutex;
    };

    class ScopedLock
    {
        public:
            ScopedLock(Mutex &mutex);

            ~ScopedLock() = default;

        private:
            std::lock_guard<std::mutex> _lock;
    };
}
