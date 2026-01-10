/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** Tracker
*/

#include "components/Tracker.hpp"

namespace rtype::components
{
    Tracker::Tracker(float followRate, float maxDistance, float speed) :
        _followRate(followRate), _maxDistance(maxDistance), _speed(speed)
    {
    }

    auto Tracker::getFollowRate(void) const -> float
    {
        return this->_followRate;
    }

    auto Tracker::getMaxDistance(void) const -> float
    {
        return this->_maxDistance;
    }

    auto Tracker::getSpeed(void) const -> float
    {
        return this->_speed;
    }
}
