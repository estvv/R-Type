/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Timer
*/

#include "Timer.hpp"

namespace engine
{
    Timer::Timer(void)
    {
        this->restart();
    }

    auto Timer::restart(void) -> void
    {
        this->_start = std::chrono::high_resolution_clock::now();
    }

    auto Timer::getSeconds(void) const -> float
    {
        return this->getMilliseconds() / 1000.0;
    }

    auto Timer::getMilliseconds(void) const -> float
    {
        auto now = std::chrono::high_resolution_clock::now();
        std::chrono::duration<float, std::milli> elapsed = now - this->_start;

        return elapsed.count();
    }
}
