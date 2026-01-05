/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** Animation
*/

#include "components/Animation.hpp"

namespace graphic::components
{
    Animation::Animation(int width, int height, int nbFrame, float speed, bool loop, int offsetX, int offsetY) :
        _width(width), _height(height), _nbFrame(nbFrame), _speed(speed), _loop(loop), _offsetX(offsetX), _offsetY(offsetY)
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
            this->_offsetX = other._offsetX;
            this->_offsetY = other._offsetY;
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
            this->_offsetX = other._offsetX;
            this->_offsetY = other._offsetY;
        }
        return *this;
    }

    auto Animation::operator==(const Animation &other) const noexcept -> bool
    {
        return this->_width == other._width && this->_height == other._height && this->_nbFrame == other._nbFrame && this->_speed == other._speed && this->_loop == other._loop &&
               this->currentFrame == other.currentFrame && this->elapsedTime == other.elapsedTime && this->currentX == other.currentX && this->currentY == other.currentY &&
               this->_offsetX == other._offsetX && this->_offsetY == other._offsetY;
    }

    auto Animation::operator!=(const Animation &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Animation::getWidth(void) const -> int
    {
        return this->_width;
    }

    auto Animation::getHeight(void) const -> int
    {
        return this->_height;
    }

    auto Animation::getNbFrame(void) const -> int
    {
        return this->_nbFrame;
    }

    auto Animation::getSpeed(void) const -> float
    {
        return this->_speed;
    }

    auto Animation::getCurrentFrame(void) const -> int
    {
        return this->currentFrame;
    }

    auto Animation::getElapsedTime(void) const -> float
    {
        return this->elapsedTime;
    }

    auto Animation::getCurrentX(void) const -> float
    {
        return this->currentX;
    }

    auto Animation::getCurrentY(void) const -> float
    {
        return this->currentY;
    }

    auto Animation::getOffsetX(void) const -> int
    {
        return this->_offsetX;
    }

    auto Animation::getOffsetY(void) const -> int
    {
        return this->_offsetY;
    }

    auto Animation::isLooping(void) const -> bool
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

    auto Animation::setOffsetX(int offsetX) -> void
    {
        this->_offsetX = offsetX;
    }

    auto Animation::setOffsetY(int offsetY) -> void
    {
        this->_offsetY = offsetY;
    }
}
