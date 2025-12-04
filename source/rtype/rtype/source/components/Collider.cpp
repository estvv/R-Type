/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Collider
*/

#include "components/Collider.hpp"

namespace rtype::components
{
    Collider::Collider(float width, float height) :
        _width(width), _height(height), _tag(0), _active(true)
    {
    }

    auto Collider::operator=(const Collider &other) -> Collider &
    {
        if (this != &other) {
            this->_width  = other._width;
            this->_height = other._height;
            this->_tag    = other._tag;
            this->_active = other._active;
        }
        return *this;
    }

    auto Collider::operator=(Collider &&other) noexcept -> Collider &
    {
        if (this != &other) {
            this->_width  = other._width;
            this->_height = other._height;
            this->_tag    = other._tag;
            this->_active = other._active;
        }
        return *this;
    }

    auto Collider::operator==(const Collider &other) const noexcept -> bool
    {
        return this->_width == other._width && this->_height == other._height && this->_tag == other._tag && this->_active == other._active;
    }

    auto Collider::operator!=(const Collider &other) const noexcept -> bool
    {
        return !(*this == other);
    }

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

    auto Collider::isActive(void) const noexcept -> bool
    {
        return this->_active;
    }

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
}
