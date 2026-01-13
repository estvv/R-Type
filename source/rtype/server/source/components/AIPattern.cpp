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
        _type(type), _startX(-1.0F), _startY(-1.0F), _trackerTime(0.0F)
    {
    }

    AIPattern::AIPattern(AIPatternType type, const std::map<AIPatternType, std::unordered_map<std::string, float>> &params) :
        _type(type), _startX(-1.0F), _startY(-1.0F), _params(params)
    {
    }

    AIPattern::AIPattern(AIPattern &&other) noexcept :
        _type(other._type), _startX(other._startX), _startY(other._startY), _trackerTime(other._trackerTime), _params(std::move(other._params))
    {
        other._type = AIPatternType::NONE;
        other._startX = -1.0F;
        other._startY = -1.0F;
        other._trackerTime = 0.0F;
    }

    auto AIPattern::operator=(const AIPattern &other) -> AIPattern &
    {
        if (this != &other) {
            this->_type = other._type;
            this->_startX = other._startX;
            this->_startY = other._startY;
            this->_trackerTime = other._trackerTime;
            this->_params = other._params;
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

            other._startY = -1.0F;
            other._trackerTime = 0.0F;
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

    auto AIPattern::getTrackingTime(void) const -> float
    {
        return this->_trackerTime;
    }

    auto AIPattern::addTrackerTime(float time) -> void
    {
        this->_trackerTime += time;
    }

    auto AIPattern::resetTrackingTime(void) -> void
    {
        this->_trackerTime = 0.0;
    }

    auto AIPattern::getParam(AIPatternType type, const std::string &key, float defaultValue) const -> float
    {
        if (this->_params.find(type) == this->_params.end()) {
            return defaultValue;
        }
        if (this->_params.at(type).find(key) == this->_params.at(type).end()) {
            return defaultValue;
        }
        return this->_params.at(type).at(key);
    }

    auto AIPattern::setParam(AIPatternType type, const std::string &key, float value) -> void
    {
        this->_params[type][key] = value;
    }
}
