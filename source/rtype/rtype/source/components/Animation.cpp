/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** Animation
*/

#include "components/Animation.hpp"

namespace rtype::components
{
    Animation::Animation(int width, int height, int nbFrame, float speed, bool loop) :
        _width(width), _height(height), _nbFrame(nbFrame), _speed(speed), _loop(loop)
    {
    }

    auto Animation::operator=(const Animation &other) -> Animation &
    {
        if (this != &other) {
            this->_width = other._width;
            this->_height = other._height;
            this->_nbFrame = other._nbFrame;
            this->_speed = other._speed;
            this->_loop = other._loop;
            this->currentFrame = other.currentFrame;
            this->elapsedTime = other.elapsedTime;
            this->currentX = other.currentX;
            this->currentY = other.currentY;
        }
        return *this;
    }

    auto Animation::operator=(Animation &&other) noexcept -> Animation &
    {
        if (this != &other) {
            this->_width = other._width;
            this->_height = other._height;
            this->_nbFrame = other._nbFrame;
            this->_speed = other._speed;
            this->_loop = other._loop;
            this->currentFrame = other.currentFrame;
            this->elapsedTime = other.elapsedTime;
            this->currentX = other.currentX;
            this->currentY = other.currentY;
        }
        return *this;
    }

    auto Animation::operator==(const Animation &other) const noexcept -> bool
    {
        return this->_width == other._width && this->_height == other._height && this->_nbFrame == other._nbFrame && this->_speed == other._speed && this->_loop == other._loop &&
               this->currentFrame == other.currentFrame && this->elapsedTime == other.elapsedTime && this->currentX == other.currentX && this->currentY == other.currentY;
    }

    auto Animation::operator!=(const Animation &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Animation::getWidth() const -> int
    {
        return this->_width;
    }

    auto Animation::getHeight() const -> int
    {
        return this->_height;
    }

    auto Animation::getNbFrame() const -> int
    {
        return this->_nbFrame;
    }

    auto Animation::getSpeed() const -> float
    {
        return this->_speed;
    }

    auto Animation::getCurrentFrame() const -> int
    {
        return this->currentFrame;
    }

    auto Animation::getElapsedTime() const -> float
    {
        return this->elapsedTime;
    }

    auto Animation::getCurrentX() const -> float
    {
        return this->currentX;
    }

    auto Animation::getCurrentY() const -> float
    {
        return this->currentY;
    }

    auto Animation::isLooping() const -> bool
    {
        return this->_loop;
    }

    auto Animation::setWidth(int width) -> void
    {
        this->_width = width;
    }

    auto Animation::setHeight(int height) -> void
    {
        this->_height = height;
    }

    auto Animation::setNbFrame(int nbFrame) -> void
    {
        this->_nbFrame = nbFrame;
    }

    auto Animation::setSpeed(float speed) -> void
    {
        this->_speed = speed;
    }

    auto Animation::setCurrentFrame(int frame) -> void
    {
        this->currentFrame = frame;
    }

    auto Animation::setElapsedTime(float time) -> void
    {
        this->elapsedTime = time;
    }

    auto Animation::setCurrentX(float x) -> void
    {
        this->currentX = x;
    }

    auto Animation::setCurrentY(float y) -> void
    {
        this->currentY = y;
    }

    auto Animation::setLooping(bool loop) -> void
    {
        this->_loop = loop;
    }
}
