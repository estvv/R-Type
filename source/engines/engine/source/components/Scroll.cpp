/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Scroll
*/

#include "components/Scroll.hpp"

namespace engine::components
{
    Scroll::Scroll(float speed, float offset, float stopX) :
        _speed(speed), _offset(offset), _stopX(stopX)
    {
    }

    Scroll::Scroll(Scroll &&other) noexcept
    {
        if (this != &other) {
            this->_speed = other._speed;
            this->_offset = other._offset;
            this->_stopX = other._stopX;

            other._speed = 0;
            other._offset = 0;
            other._stopX = 0;
        }
    }

    auto Scroll::operator=(const Scroll &other) -> Scroll &
    {
        if (this != &other) {
            this->_speed = other._speed;
            this->_offset = other._offset;
            this->_stopX = other._stopX;
        }
        return *this;
    }

    auto Scroll::operator=(Scroll &&other) noexcept -> Scroll &
    {
        if (this != &other) {
            this->_speed = other._speed;
            this->_offset = other._offset;
            this->_stopX = other._stopX;

            other._speed = 0;
            other._offset = 0;
            other._stopX = 0;
        }
        return *this;
    }

    auto Scroll::getSpeed(void) const -> float
    {
        return this->_speed;
    }

    auto Scroll::getOffset(void) const -> float
    {
        return this->_offset;
    }

    auto Scroll::getStopX(void) const -> float
    {
        return this->_stopX;
    }

    auto Scroll::setSpeed(float speed) -> void
    {
        this->_speed = speed;
    }

    auto Scroll::setOffset(float offset) -> void
    {
        this->_offset = offset;
    }

    auto Scroll::setStopX(float stopX) -> void
    {
        this->_stopX = stopX;
    }

    auto Scroll::update(float deltaTime) -> void
    {
        if (this->_offset >= this->_stopX) {
            this->_offset = this->_stopX;
        } else {
            this->_offset += this->_speed * deltaTime;
        }
    }
}
