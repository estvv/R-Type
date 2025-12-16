/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EnemyAI.cpp
*/

#include "components/EntityAI.hpp"

namespace rtype::components
{
    EntityAI::EntityAI(float minY, float maxY, float frequency) :
        _minY(minY), _maxY(maxY), _frequency(frequency), _timer(0)
    {
    }

    auto EntityAI::getMinY() const -> float
    {
        return this->_minY;
    }

    auto EntityAI::getMaxY() const -> float
    {
        return this->_maxY;
    }

    auto EntityAI::getFrequency() const -> float
    {
        return this->_frequency;
    }

    auto EntityAI::getTimer() const -> float
    {
        return this->_timer;
    }

    auto EntityAI::setTimer(float timer) -> void
    {
        this->_timer = timer;
    }

    auto EntityAI::decreaseTimer(float dt) -> void
    {
        this->_timer -= dt;
    }
}
