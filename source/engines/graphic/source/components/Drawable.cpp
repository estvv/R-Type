/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drawable
*/

#include "components/Drawable.hpp"

namespace graphic::components
{
    Drawable::Drawable(const std::string &key, float width, float height) :
        _width(width), _height(height), _key(key)
    {
    }

    Drawable::Drawable(Drawable &&other) noexcept :
        _width(other._width), _height(other._height), _key(other._key)
    {
    }

    auto Drawable::operator=(const Drawable &other) -> Drawable &
    {
        if (this != &other) {
            this->_key = other._key;
            this->_width   = other._width;
            this->_height  = other._height;
        }
        return *this;
    }

    auto Drawable::operator=(Drawable &&other) noexcept -> Drawable &
    {
        if (this != &other) {
            this->_key = std::move(other._key);
            this->_width   = std::move(other._width);
            this->_height  = std::move(other._height);
        }
        return *this;
    }

    auto Drawable::operator==(const Drawable &other) const noexcept -> bool
    {
        return this->_key == other._key && this->_width == other._width && this->_height == other._height;
    }

    auto Drawable::operator!=(const Drawable &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Drawable::getKey(void) const -> std::string
    {
        return this->_key;
    }

    auto Drawable::getWidth(void) const -> float
    {
        return this->_width;
    }

    auto Drawable::getHeight(void) const -> float
    {
        return this->_height;
    }

    auto Drawable::setWidth(float width) -> void
    {
        this->_width = width;
    }

    auto Drawable::setHeight(float height) -> void
    {
        this->_height = height;
    }
}
