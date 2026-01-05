/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Hitbox
*/

#include "components/Hitbox.hpp"

namespace engine::components
{
    Hitbox::Hitbox(float width, float height, float xOffset, float yOffset, HITBOX_TYPE type) :
        _size(width, height), _offset(xOffset, yOffset), _type(type), _active(true)
    {
    }

    Hitbox::Hitbox(engine::math::Vector2D<float> size, engine::math::Vector2D<float> offset, HITBOX_TYPE type) :
        _size(size), _offset(offset), _type(type), _active(true)
    {
    }

    Hitbox::Hitbox(Hitbox &&other) noexcept :
        _size(std::move(other._size)), _offset(std::move(other._offset)), _type(other._type), _active(other._active)
    {
        other._size = engine::math::Vector2D<float>(0.0F, 0.0F);
        other._offset = engine::math::Vector2D<float>(0.0F, 0.0F);
        other._type = HITBOX_TYPE::NONE;
        other._active = false;
    }

    auto Hitbox::operator=(const Hitbox &other) -> Hitbox &
    {
        if (this != &other) {
            this->_size = other._size;
            this->_offset = other._offset;
            this->_type = other._type;
            this->_active = other._active;
        }
        return *this;
    }

    auto Hitbox::operator=(Hitbox &&other) noexcept -> Hitbox &
    {
        if (this != &other) {
            this->_size = std::move(other._size);
            this->_offset = std::move(other._offset);
            this->_type = other._type;
            this->_active = other._active;

            other._size = engine::math::Vector2D<float>(0.0F, 0.0F);
            other._offset = engine::math::Vector2D<float>(0.0F, 0.0F);
            other._type = HITBOX_TYPE::NONE;
            other._active = false;
        }
        return *this;
    }

    auto Hitbox::getWidth(void) const -> float
    {
        return this->_size.getX();
    }

    auto Hitbox::getHeight(void) const -> float
    {
        return this->_size.getY();
    }

    auto Hitbox::getSize(void) const -> engine::math::Vector2D<float>
    {
        return this->_size;
    }

    auto Hitbox::getType(void) const -> HITBOX_TYPE
    {
        return this->_type;
    }

    auto Hitbox::getXOffset(void) const -> float
    {
        return this->getOffset().getX();
    }

    auto Hitbox::getYOffset(void) const -> float
    {
        return this->getOffset().getY();
    }

    auto Hitbox::getOffset(void) const -> engine::math::Vector2D<float>
    {
        return this->_offset;
    }

    auto Hitbox::isActive(void) const -> bool
    {
        return this->_active;
    }

    // Setters
    auto Hitbox::setWidth(float width) -> void
    {
        this->_size.setX(width);
    }

    auto Hitbox::setHeight(float height) -> void
    {
        this->_size.setY(height);
    }

    auto Hitbox::setSize(const engine::math::Vector2D<float> &size) -> void
    {
        this->_size = size;
    }

    auto Hitbox::setXOffset(float xOffset) -> void
    {
        this->_offset.setX(xOffset);
    }

    auto Hitbox::setYOffset(float yOffset) -> void
    {
        this->_offset.setY(yOffset);
    }

    auto Hitbox::setOffset(const engine::math::Vector2D<float> &offset) -> void
    {
        this->_offset = offset;
    }

    auto Hitbox::setType(HITBOX_TYPE type) -> void
    {
        this->_type = type;
    }

    auto Hitbox::setActive(bool active) -> void
    {
        this->_active = active;
    }
}
