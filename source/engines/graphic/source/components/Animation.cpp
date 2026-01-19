/*
** EPITECH PROJECT, 2026
** RTYPE_second
** File description:
** Animation
*/

#include "components/Animation.hpp"

namespace graphic::components
{
    Animation::Animation(std::string key, int width, int height, int nbFrame, float speed, bool loop, int offsetX, int offsetY) :
        _key(std::move(key)), _width(width), _height(height), _nbFrame(nbFrame), _speed(speed), _loop(loop), _offsetX(offsetX), _offsetY(offsetY)
    {
    }

    auto Animation::operator=(const Animation &other) -> Animation &
    {
        if (this != &other) {
            this->_key = other._key;
            this->_width = other._width;
            this->_height = other._height;
            this->_nbFrame = other._nbFrame;
            this->_speed = other._speed;
            this->_loop = other._loop;
            this->_currentFrame = other._currentFrame;
            this->_elapsedTime = other._elapsedTime;
            this->_currentX = other._currentX;
            this->_currentY = other._currentY;
            this->_offsetX = other._offsetX;
            this->_offsetY = other._offsetY;
            this->_currentState = other._currentState;
            this->_animations = other._animations;
        }
        return *this;
    }

    auto Animation::operator=(Animation &&other) noexcept -> Animation &
    {
        if (this != &other) {
            this->_key = std::move(other._key);
            this->_width = other._width;
            this->_height = other._height;
            this->_nbFrame = other._nbFrame;
            this->_speed = other._speed;
            this->_loop = other._loop;
            this->_currentFrame = other._currentFrame;
            this->_elapsedTime = other._elapsedTime;
            this->_currentX = other._currentX;
            this->_currentY = other._currentY;
            this->_offsetX = other._offsetX;
            this->_offsetY = other._offsetY;
            this->_currentState = other._currentState;
            this->_animations = other._animations;
        }
        return *this;
    }

    auto Animation::operator==(const Animation &other) const noexcept -> bool
    {
        return this->_key == other._key && this->_width == other._width && this->_height == other._height && this->_nbFrame == other._nbFrame && this->_speed == other._speed &&
               this->_loop == other._loop && this->_currentFrame == other._currentFrame && this->_elapsedTime == other._elapsedTime && this->_currentX == other._currentX &&
               this->_currentY == other._currentY && this->_offsetX == other._offsetX && this->_offsetY == other._offsetY && this->_currentState == other._currentState &&
               this->_animations == other._animations;
    }

    auto Animation::operator!=(const Animation &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Animation::addAnimation(std::uint8_t state, float x, float y, float width, float height, int framesCount, float duration, bool loop) -> void
    {
        float finalSpeed = duration / static_cast<float>(framesCount);

        std::vector<float> data = {x, y, width, height, static_cast<float>(framesCount), duration, finalSpeed, static_cast<float>(loop)};

        this->_animations[state] = data;
    }

    auto Animation::getAnimation(std::uint8_t state) const -> std::vector<float>
    {
        if (this->_animations.find(state) == this->_animations.end()) {
            return {};
        }

        return this->_animations.at(state);
    }

    auto Animation::playAnimation(std::uint8_t state) -> void
    {
        if (this->_animations.find(state) == this->_animations.end()) {
            return;
        }

        this->_currentState = state;

        const std::vector<float> &data = this->_animations[state];

        this->_width = static_cast<int>(data[2]);
        this->_height = static_cast<int>(data[3]);
        this->_nbFrame = static_cast<int>(data[4]);
        this->_speed = data[6];
        this->_loop = static_cast<bool>(data[7]);
        this->_offsetX = static_cast<int>(data[0]);
        this->_offsetY = static_cast<int>(data[1]);

        this->_currentFrame = 0;
        this->_elapsedTime = 0.0F;
        this->_currentX = static_cast<float>(this->_offsetX);
        this->_currentY = static_cast<float>(this->_offsetY);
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
        return this->_currentFrame;
    }

    auto Animation::getElapsedTime(void) const -> float
    {
        return this->_elapsedTime;
    }

    auto Animation::getCurrentX(void) const -> float
    {
        return this->_currentX;
    }

    auto Animation::getCurrentY(void) const -> float
    {
        return this->_currentY;
    }

    auto Animation::getOffsetX(void) const -> int
    {
        return this->_offsetX;
    }

    auto Animation::getOffsetY(void) const -> int
    {
        return this->_offsetY;
    }

    auto Animation::getKey(void) const -> std::string
    {
        return this->_key;
    }

    auto Animation::getCurrentState(void) const -> std::uint8_t
    {
        return this->_currentState;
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
        this->_currentFrame = frame;
    }

    auto Animation::setElapsedTime(float time) -> void
    {
        this->_elapsedTime = time;
    }

    auto Animation::setCurrentX(float x) -> void
    {
        this->_currentX = x;
    }

    auto Animation::setCurrentY(float y) -> void
    {
        this->_currentY = y;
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

    auto Animation::setKey(const std::string &key) -> void
    {
        this->_key = key;
    }
}
