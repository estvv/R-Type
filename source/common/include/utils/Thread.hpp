/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Thread
*/

#pragma once

#include <functional>
#include <thread>
#include <utility>

namespace utils
{
    class Thread
    {
        public:
            Thread(void) = default;

            ~Thread(void);

            Thread(const Thread &)            = delete;
            Thread &operator=(const Thread &) = delete;

            Thread(Thread &&)            = default;
            Thread &operator=(Thread &&) = default;

            template <typename Function, typename... Args>
            auto start(Function &&func, Args &&...args) -> void;

            void stop(void);

        private:
            std::thread _thread;
    };
}

#include "utils/Thread.tpp"
