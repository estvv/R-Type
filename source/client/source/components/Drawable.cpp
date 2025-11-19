/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Drawable
*/

#include "components/Drawable.hpp"

namespace components
{
    Drawable::Drawable(std::shared_ptr<renderer::textures::ITexture> texture, float width, float height)
        : _texture(texture), _width(width), _height(height)
    {
    }

    Drawable::Drawable(const Drawable &other)
        : _texture(other._texture), _width(other._width), _height(other._height)
    {
    }

    Drawable::Drawable(Drawable &&other) noexcept
        : _texture(std::move(other._texture)), _width(other._width), _height(other._height)
    {
    }

    auto Drawable::operator=(const Drawable &other) -> Drawable &
    {
        if (this != &other) {
            this->_texture = other._texture;
            this->_width = other._width;
            this->_height = other._height;
        }
        return *this;
    }

    auto Drawable::operator=(Drawable &&other) noexcept -> Drawable &
    {
        if (this != &other) {
            this->_texture = std::move(other._texture);
            this->_width = other._width;
            this->_height = other._height;
        }
        return *this;
    }

    auto Drawable::operator==(const Drawable &other) const noexcept -> bool
    {
        return this->_texture == other._texture &&
               this->_width == other._width &&
               this->_height == other._height;
    }

    auto Drawable::operator!=(const Drawable &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Drawable::getWidth(void) const -> float
    {
        return this->_width;
    }

    auto Drawable::getHeight(void) const -> float
    {
        return this->_height;
    }

    auto Drawable::getTexture(void) const -> std::shared_ptr<renderer::textures::ITexture>
    {
        return this->_texture;
    }

    auto Drawable::setWidth(float width) -> void
    {
        this->_width = width;
    }

    auto Drawable::setHeight(float height) -> void
    {
        this->_height = height;
    }

    auto Drawable::setTexture(std::shared_ptr<renderer::textures::ITexture> texture) -> void
    {
        this->_texture = texture;
    }
}
