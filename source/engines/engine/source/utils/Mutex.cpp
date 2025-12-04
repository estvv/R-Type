/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Mutex
*/

#include "utils/Mutex.hpp"

namespace engine::utils
{
    auto Mutex::lock(void) -> void
    {
        this->_mutex.lock();
    }

    auto Mutex::unlock(void) -> void
    {
        this->_mutex.unlock();
    }

    auto Mutex::tryLock(void) -> bool
    {
        return this->_mutex.try_lock();
    }

    auto Mutex::getInstance(void) -> std::mutex &
    {
        return this->_mutex;
    }

    ScopedLock::ScopedLock(Mutex &mutex) :
        _lock(mutex.getInstance())
    {
    }
}
