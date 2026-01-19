/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Thread
*/

#include "utils/Thread.hpp"

namespace engine::utils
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
