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
        _size(width, height), _offset(xOffset, yOffset), _type(type), _active(true)
    {
    }
    Collider::Collider(engine::math::Vector2D<float> size, engine::math::Vector2D<float> offset, HITBOX_TYPE type) :
        _size(size), _offset(offset), _type(type), _active(true)
    {
    }

    Collider::Collider(const Collider &other) :
        _size(other._size), _offset(other._offset), _type(other._type), _active(other._active)
    {
    }

    Collider::Collider(Collider &&other) noexcept :
        _size(std::move(other._size)), _offset(std::move(other._offset)), _type(other._type), _active(other._active)
    {
        other._size = engine::math::Vector2D<float>(0.0F, 0.0F);
        other._offset = engine::math::Vector2D<float>(0.0F, 0.0F);
        other._type = HITBOX_TYPE::NONE;
        other._active = false;
    }

    auto Collider::operator=(const Collider &other) -> Collider &
    {
        if (this != &other) {
            this->_size = other._size;
            this->_offset = other._offset;
            this->_type = other._type;
            this->_active = other._active;
        }
        return *this;
    }

    auto Collider::operator=(Collider &&other) noexcept -> Collider &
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

    auto Collider::getWidth(void) const -> float
    {
        return this->_size.getX();
    }

    auto Collider::getHeight(void) const -> float
    {
        return this->_size.getY();
    }

    auto Collider::getSize(void) const -> engine::math::Vector2D<float>
    {
        return this->_size;
    }

    auto Collider::getType(void) const -> HITBOX_TYPE
    {
        return this->_type;
    }

    auto Collider::getXOffset(void) const -> float
    {
        return this->getOffset().getX();
    }

    auto Collider::getYOffset(void) const -> float
    {
        return this->getOffset().getY();
    }

    auto Collider::getOffset(void) const -> engine::math::Vector2D<float>
    {
        return this->_offset;
    }

    auto Collider::isActive(void) const -> bool
    {
        return this->_active;
    }

    // Setters
    auto Collider::setWidth(float width) -> void
    {
        this->_size.setX(width);
    }

    auto Collider::setHeight(float height) -> void
    {
        this->_size.setY(height);
    }

    auto Collider::setSize(const engine::math::Vector2D<float> &size) -> void
    {
        this->_size = size;
    }

    auto Collider::setXOffset(float xOffset) -> void
    {
        this->_offset.setX(xOffset);
    }

    auto Collider::setYOffset(float yOffset) -> void
    {
        this->_offset.setY(yOffset);
    }

    auto Collider::setOffset(const engine::math::Vector2D<float> &offset) -> void
    {
        this->_offset = offset;
    }

    auto Collider::setType(HITBOX_TYPE type) -> void
    {
        this->_type = type;
    }

    auto Collider::setActive(bool active) -> void
    {
        this->_active = active;
    }
}
