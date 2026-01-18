/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Rectangle
*/

#include "components/Rectangle.hpp"

namespace engine::components
{
    Rectangle::Rectangle(float width, float height, engine::math::ColorRGBA color) :
        _width(width), _height(height), _color(color)
    {
    }

    Rectangle::Rectangle(Rectangle &&other) noexcept :
        _width(other._width), _height(other._height), _color(std::move(other._color))
    {
        other._width = 0;
        other._height = 0;
        other._color = engine::math::DEFAULT_WHITE;
    }

    auto Rectangle::operator=(const Rectangle &other) -> Rectangle &
    {
        if (this != &other) {
            this->_width = other._width;
            this->_height = other._height;
            this->_color = other._color;
        }

        return *this;
    }

    auto Rectangle::operator=(Rectangle &&other) noexcept -> Rectangle &
    {
        if (this != &other) {
            this->_width = other._width;
            this->_height = other._height;
            this->_color = other._color;

            other._width = 0;
            other._height = 0;
            other._color = engine::math::DEFAULT_WHITE;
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

    auto Rectangle::getColor(void) const -> engine::math::ColorRGBA
    {
        return this->_color;
    }

    auto Rectangle::setHeight(float height) -> void
    {
        this->_height = height;
    }

    auto Rectangle::setWidth(float width) -> void
    {
        this->_width = width;
    }

    auto Rectangle::setColor(engine::math::ColorRGBA color) -> void
    {
        this->_color = color;
    }
}
