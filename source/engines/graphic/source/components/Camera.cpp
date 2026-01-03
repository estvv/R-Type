/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Camera
*/

#include "components/Camera.hpp"

namespace graphic::components
{
    Camera::Camera(float zoom, const engine::math::Vector2D<float> &offset, float rotation) :
        _zoom(zoom), _offset(offset), _rotation(rotation)
    {
    }

    Camera::Camera(float zoom, float offsetX, float offsetY, float rotation) :
        _zoom(zoom), _offset(engine::math::Vector2D(offsetX, offsetY)), _rotation(rotation)
    {
    }

    Camera::Camera(const Camera &camera) :
        _zoom(camera._zoom), _offset(camera._offset), _rotation(camera._rotation)
    {
    }

    Camera::Camera(Camera &&camera) noexcept :
        _zoom(camera._zoom), _offset(std::move(camera._offset)), _rotation(camera._rotation)
    {
        camera._zoom = 0.0F;
        camera._offset = engine::math::Vector2D<float>();
        camera._rotation = 0.0F;
    }

    auto Camera::operator=(const Camera &camera) -> Camera &
    {
        if (this != &camera) {
            this->_zoom = camera._zoom;
            this->_offset = camera._offset;
            this->_rotation = camera._rotation;
        }
        return *this;
    }

    auto Camera::operator=(Camera &&camera) noexcept -> Camera &
    {
        if (this != &camera) {
            this->_zoom = camera._zoom;
            this->_offset = std::move(camera._offset);
            this->_rotation = camera._rotation;

            camera._zoom = 0.0F;
            camera._offset = engine::math::Vector2D<float>();
            camera._rotation = 0.0F;
        }
        return *this;
    }

    auto Camera::getZoom(void) const -> float
    {
        return this->_zoom;
    }

    auto Camera::getOffset(void) const -> engine::math::Vector2D<float>
    {
        return this->_offset;
    }

    auto Camera::getRotation(void) const -> float
    {
        return this->_rotation;
    }

    auto Camera::setZoom(float zoom) -> void
    {
        this->_zoom = zoom;
    }

    auto Camera::setOffset(const engine::math::Vector2D<float> &offset) -> void
    {
        this->_offset = offset;
    }

    auto Camera::setRotation(float rotation) -> void
    {
        this->_rotation = rotation;
    }
}
