/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Rectangle
*/

#include "components/Rectangle.hpp"

namespace engine::components
{
    Rectangle::Rectangle(float width, float height) :
        _width(width), _height(height)
    {
    }

    Rectangle::Rectangle(Rectangle &&other) noexcept :
        _width(other._width), _height(other._height)
    {
        other._width = 0;
        other._height = 0;
    }

    auto Rectangle::operator=(const Rectangle &other) -> Rectangle &
    {
        if (this != &other) {
            this->_width = other._width;
            this->_height = other._height;
        }
        return *this;
    }

    auto Rectangle::operator=(Rectangle &&other) noexcept -> Rectangle &
    {
        if (this != &other) {
            this->_width = other._width;
            this->_height = other._height;

            other._width = 0;
            other._height = 0;
        }
        return *this;
    }

    auto Rectangle::getHeight(void) const -> float
    {
        return this->_height;
    }

    auto Rectangle::getWidth(void) const -> float
    {
        return this->_width;
    }

    auto Rectangle::setHeight(float height) -> void
    {
        this->_height = height;
    }

    auto Rectangle::setWidth(float width) -> void
    {
        this->_width = width;
    }
}
