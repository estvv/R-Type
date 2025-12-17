/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drawable
*/

#include "components/Drawable.hpp"

namespace graphic::components
{
    Drawable::Drawable(const std::string &key, float x, float y, float w, float h) :
        _key(key), _position(x, y), _width(w), _height(h)
    {
    }

    Drawable::Drawable(Drawable &&other) noexcept :
        _key(std::move(other._key)), _position(std::move(other._position)), _width(other._width), _height(other._height)
    {
    }

    auto Drawable::operator=(const Drawable &other) -> Drawable &
    {
        if (this != &other) {
            this->_key = other._key;
            this->_position = other._position;
            this->_width = other._width;
            this->_height = other._height;
        }
        return *this;
    }

    auto Drawable::operator=(Drawable &&other) noexcept -> Drawable &
    {
        if (this != &other) {
            this->_key = std::move(other._key);
            this->_position = std::move(other._position);
            this->_width = other._width;
            this->_height = other._height;
        }
        return *this;
    }

    auto Drawable::operator==(const Drawable &other) const noexcept -> bool
    {
        return this->_key == other._key && this->_position == other._position && this->_width == other._width && this->_height == other._height;
    }

    auto Drawable::operator!=(const Drawable &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Drawable::getKey(void) const -> std::string
    {
        return this->_key;
    }

    auto Drawable::getX(void) const -> float
    {
        return this->_position.getX();
    }

    auto Drawable::getY(void) const -> float
    {
        return this->_position.getY();
    }

    auto Drawable::getWidth(void) const -> float
    {
        return this->_width;
    }

    auto Drawable::getHeight(void) const -> float
    {
        return this->_height;
    }
}
