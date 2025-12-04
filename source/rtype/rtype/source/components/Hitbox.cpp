/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Hitbox.cpp
*/

#include "components/Hitbox.hpp"

namespace rtype::components
{
    Hitbox::Hitbox(float width, float height, HITBOX_TYPE type) :
        _width(width), _height(height), _type(type)
    {
    }

    auto Hitbox::operator=(const Hitbox &other) -> Hitbox &
    {
        if (this != &other) {
            this->_width  = other._width;
            this->_height = other._height;
            this->_type   = other._type;
        }

        return *this;
    }

    auto Hitbox::operator=(Hitbox &&other) noexcept -> Hitbox &
    {
        if (this != &other) {
            this->_width  = other._width;
            this->_height = other._height;
            this->_type   = other._type;
        }

        return *this;
    }

    auto Hitbox::operator==(const Hitbox &other) const noexcept -> bool
    {
        return this->_width == other._width && this->_height == other._height && this->_type == other._type;
    }

    auto Hitbox::operator!=(const Hitbox &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Hitbox::getWidth(void) const noexcept -> float
    {
        return this->_width;
    }

    auto Hitbox::setWidth(float width) -> void
    {
        this->_width = width;
    }

    auto Hitbox::getHeight(void) const noexcept -> float
    {
        return this->_height;
    }

    auto Hitbox::setHeight(float height) -> void
    {
        this->_height = height;
    }

    auto Hitbox::getType(void) const noexcept -> HITBOX_TYPE
    {
        return this->_type;
    }

    auto Hitbox::setType(HITBOX_TYPE type) -> void
    {
        this->_type = type;
    }
}
