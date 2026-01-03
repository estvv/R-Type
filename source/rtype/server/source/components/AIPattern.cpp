/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** AIPattern
*/

#include "components/AIPattern.hpp"

namespace server::components
{
    AIPattern::AIPattern(float minY, float maxY, float frequency) :
        _minY(minY), _maxY(maxY), _frequency(frequency), _timer(0)
    {
    }

    auto AIPattern::getMinY(void) const -> float
    {
        return this->_minY;
    }

    auto AIPattern::getMaxY(void) const -> float
    {
        return this->_maxY;
    }

    auto AIPattern::getFrequency(void) const -> float
    {
        return this->_frequency;
    }

    auto AIPattern::getTimer(void) const -> float
    {
        return this->_timer;
    }

    auto AIPattern::setTimer(float timer) -> void
    {
        this->_timer = timer;
    }

    auto AIPattern::decreaseTimer(float dt) -> void
    {
        this->_timer -= dt;
    }
}
