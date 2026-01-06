/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** Scroll
*/

#include "components/Scroll.hpp"

namespace engine::components
{
    Scroll::Scroll(float speed, float offset) :
        _speed(speed), _offset(offset)
    {
    }

    Scroll::Scroll(Scroll &&other) noexcept :
        _speed(other._speed), _offset(other._offset)
    {
    }

    auto Scroll::operator=(const Scroll &other) -> Scroll &
    {
        if (this != &other) {
            this->_speed = other._speed;
            this->_offset = other._offset;
        }
        return *this;
    }

    auto Scroll::operator=(Scroll &&other) noexcept -> Scroll &
    {
        if (this != &other) {
            this->_speed = other._speed;
            this->_offset = other._offset;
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

    auto Scroll::setSpeed(float speed) -> void
    {
        this->_speed = speed;
    }

    auto Scroll::setOffset(float offset) -> void
    {
        this->_offset = offset;
    }

    auto Scroll::update(float deltaTime) -> void
    {
        this->_offset += this->_speed * deltaTime;
    }
}
