/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Viewport
*/

#include "components/Viewport.hpp"

namespace engine::components
{
    Viewport::Viewport(float width, float height) :
        _size(width, height)
    {
    }

    Viewport::Viewport(Viewport &&other) noexcept :
        _size(std::move(other._size))
    {
    }

    auto Viewport::operator=(const Viewport &other) -> Viewport &
    {
        if (this != &other) {
            this->_size = other._size;
        }
        return *this;
    }

    auto Viewport::operator=(Viewport &&other) noexcept -> Viewport &
    {
        if (this != &other) {
            this->_size = std::move(other._size);

            other._size = engine::math::Vector2D<float>(0.0F, 0.0F);
        }
        return *this;
    }

    auto Viewport::getSize(void) const -> engine::math::Vector2D<float>
    {
        return this->_size;
    }

    auto Viewport::getWidth(void) const -> float
    {
        return this->_size.getX();
    }

    auto Viewport::getHeight(void) const -> float
    {
        return this->_size.getY();
    }

    auto Viewport::setWidth(float width) -> void
    {
        this->_size.setX(width);
    }

    auto Viewport::setHeight(float height) -> void
    {
        this->_size.setY(height);
    }

    auto Viewport::setSize(const engine::math::Vector2D<float> &size) -> void
    {
        this->_size = size;
    }
}
