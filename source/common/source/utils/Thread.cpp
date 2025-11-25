/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Thread
*/

#include "utils/Thread.hpp"

namespace utils
{
    Thread::~Thread(void)
    {
        stop();
    }

    auto Thread::stop(void) -> void
    {
        if (this->_thread.joinable()) {
            this->_thread.join();
        }
    }
}
