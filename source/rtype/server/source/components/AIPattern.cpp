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

    AIPattern::AIPattern(const AIPattern &other) :
        _minY(other._minY), _maxY(other._maxY), _frequency(other._frequency), _timer(other._timer)
    {
    }

    AIPattern::AIPattern(AIPattern &&other) noexcept :
        _minY(other._minY), _maxY(other._maxY), _frequency(other._frequency), _timer(other._timer)
    {
        other._minY = 0.0F;
        other._maxY = 0.0F;
        other._frequency = 0.0F;
        other._timer = 0.0F;
    }

    auto AIPattern::operator=(const AIPattern &other) -> AIPattern &
    {
        if (this != &other) {
            this->_minY = other._minY;
            this->_maxY = other._maxY;
            this->_frequency = other._frequency;
            this->_timer = other._timer;
        }
        return *this;
    }

    auto AIPattern::operator=(AIPattern &&other) noexcept -> AIPattern &
    {
        if (this != &other) {
            this->_minY = other._minY;
            this->_maxY = other._maxY;
            this->_frequency = other._frequency;
            this->_timer = other._timer;

            other._minY = 0.0F;
            other._maxY = 0.0F;
            other._frequency = 0.0F;
            other._timer = 0.0F;
        }
        return *this;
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
