/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Collider
*/

#include "components/Collider.hpp"

namespace rtype::components
{
    Collider::Collider(float width, float height, float xOffset, float yOffset, HITBOX_TYPE type) :
        _width(width), _height(height), _tag(0), _active(true), _xOffset(xOffset), _yOffset(yOffset), _type(type)
    {
    }

    auto Collider::operator=(const Collider &other) -> Collider &
    {
        if (this != &other) {
            this->_width = other._width;
            this->_height = other._height;
            this->_tag = other._tag;
            this->_active = other._active;
            this->_xOffset = other._xOffset;
            this->_yOffset = other._yOffset;
            this->_type = other._type;
        }
        return *this;
    }

    auto Collider::operator=(Collider &&other) noexcept -> Collider &
    {
        if (this != &other) {
            this->_width = other._width;
            this->_height = other._height;
            this->_tag = other._tag;
            this->_active = other._active;
            this->_xOffset = other._xOffset;
            this->_yOffset = other._yOffset;
            this->_type = other._type;
        }
        return *this;
    }

    auto Collider::operator==(const Collider &other) const noexcept -> bool
    {
        return this->_width == other._width && this->_height == other._height && this->_tag == other._tag && this->_active == other._active && this->_xOffset == other._xOffset &&
               this->_yOffset == other._yOffset && this->_type == other._type;
    }

    auto Collider::operator!=(const Collider &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    // Getters
    auto Collider::getWidth(void) const noexcept -> float
    {
        return this->_width;
    }

    auto Collider::getHeight(void) const noexcept -> float
    {
        return this->_height;
    }

    auto Collider::getTag(void) const noexcept -> int
    {
        return this->_tag;
    }

    auto Collider::getType(void) const noexcept -> HITBOX_TYPE
    {
        return this->_type;
    }

    auto Collider::getXOffset(void) const noexcept -> float
    {
        return this->_xOffset;
    }

    auto Collider::getYOffset(void) const noexcept -> float
    {
        return this->_yOffset;
    }

    // Setters
    auto Collider::setWidth(float width) -> void
    {
        this->_width = width;
    }

    auto Collider::setHeight(float height) -> void
    {
        this->_height = height;
    }

    auto Collider::setTag(int tag) -> void
    {
        this->_tag = tag;
    }

    auto Collider::setActive(bool active) -> void
    {
        this->_active = active;
    }

    auto Collider::setType(HITBOX_TYPE type) -> void
    {
        this->_type = type;
    }

    auto Collider::setXOffset(float xOffset) -> void
    {
        this->_xOffset = xOffset;
    }

    auto Collider::setYOffset(float yOffset) -> void
    {
        this->_yOffset = yOffset;
    }

    auto Collider::isActive(void) const noexcept -> bool
    {
        return this->_active;
    }
}
