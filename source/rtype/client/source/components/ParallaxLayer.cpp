/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ParallaxLayer
*/

#include "components/ParallaxLayer.hpp"

namespace rtype::components
{
    ParallaxLayer::ParallaxLayer(float speed) :
        _speed(speed)
    {
    }

    auto ParallaxLayer::operator=(const ParallaxLayer &other) -> ParallaxLayer &
    {
        if (this != &other) {
            this->_speed = other._speed;
        }
        return *this;
    }

    auto ParallaxLayer::operator=(ParallaxLayer &&other) noexcept -> ParallaxLayer &
    {
        if (this != &other) {
            this->_speed = other._speed;
        }
        return *this;
    }

    auto ParallaxLayer::operator==(const ParallaxLayer &other) const noexcept -> bool
    {
        return this->_speed == other._speed;
    }

    auto ParallaxLayer::operator!=(const ParallaxLayer &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto ParallaxLayer::getSpeed(void) const noexcept -> float
    {
        return this->_speed;
    }

    auto ParallaxLayer::setSpeed(float speed) -> void
    {
        this->_speed = speed;
    }
}
