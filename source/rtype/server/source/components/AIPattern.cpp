/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** AIPattern
*/

#include "components/AIPattern.hpp"

namespace server::components
{
    AIPattern::AIPattern(AIPatternType type) :
        _type(type), _startX(-1.0F), _startY(-1.0F), _trackerTime(0.0)
    {
    }

    AIPattern::AIPattern(AIPattern &&other) noexcept :
        _type(other._type), _startX(other._startX), _startY(other._startY), _trackerTime(other._trackerTime)
    {
        other._type = AIPatternType::NONE;
        other._startX = -1.0F;
        other._startY = -1.0F;
        other._trackerTime = 0.0;
    }

    auto AIPattern::operator=(const AIPattern &other) -> AIPattern &
    {
        if (this != &other) {
            this->_type = other._type;
            this->_startX = other._startX;
            this->_startY = other._startY;
            this->_trackerTime = other._trackerTime;
        }
        return *this;
    }

    auto AIPattern::operator=(AIPattern &&other) noexcept -> AIPattern &
    {
        if (this != &other) {
            this->_type = other._type;
            this->_startX = other._startX;
            this->_startY = other._startY;
            this->_trackerTime = other._trackerTime;

            other._type = AIPatternType::NONE;
            other._startX = -1.0F;
            other._startY = -1.0F;
            other._trackerTime = 0.0;
        }
        return *this;
    }

    auto AIPattern::operator|(AIPatternType other) -> AIPatternType
    {
        return static_cast<AIPatternType>(static_cast<uint8_t>(this->_type) | static_cast<uint8_t>(other));
    }

    auto AIPattern::operator&(AIPatternType other) -> bool
    {
        return (static_cast<uint8_t>(this->_type) & static_cast<uint8_t>(other)) != 0;
    }

    auto AIPattern::operator|=(AIPatternType other) -> AIPatternType &
    {
        this->_type = static_cast<AIPatternType>(static_cast<uint8_t>(this->_type) | static_cast<uint8_t>(other));
        return this->_type;
    }

    auto AIPattern::getType(void) const -> AIPatternType
    {
        return this->_type;
    }

    auto AIPattern::getStartX(void) const -> float
    {
        return this->_startX;
    }

    auto AIPattern::getStartY(void) const -> float
    {
        return this->_startY;
    }

    auto AIPattern::setStartX(float x) -> void
    {
        this->_startX = x;
    }

    auto AIPattern::setStartY(float y) -> void
    {
        this->_startY = y;
    }

    auto AIPattern::getTrackingTime(void) const -> double
    {
        return this->_trackerTime;
    }

    auto AIPattern::addTrackerTime(double time) -> void
    {
        this->_trackerTime += time;
    }

    auto AIPattern::resetTrackingTime(void) -> void
    {
        this->_trackerTime = 0.0;
    }
}
