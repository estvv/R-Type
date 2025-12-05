/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Ray2D
*/

#include "math/Ray2D.hpp"

namespace engine::math
{
    auto operator<<(std::ostream &os, const Ray2D &ray) -> std::ostream &
    {
        return os << "Ray2D: (Origin: (" << ray.getOrigin().getX() << ", " << ray.getOrigin().getY() << "), Direction: (" << ray.getDirection().getX() << ", " << ray.getDirection().getY() << "))";
    }

    Ray2D::Ray2D(void) :
        _origin(Point2D(0.0, 0.0)), _direction(Vector2D(1.0, 0.0))
    {
    }

    Ray2D::Ray2D(const Point2D &origin, const Vector2D &direction) :
        _origin(origin), _direction(direction)
    {
    }

    Ray2D::Ray2D(const Ray2D &ray) :
        _origin(ray._origin), _direction(ray._direction)
    {
    }

    Ray2D::Ray2D(Ray2D &&ray) :
        _origin(std::move(ray._origin)), _direction(std::move(ray._direction))
    {
    }

    auto Ray2D::operator=(const Ray2D &ray) -> Ray2D &
    {
        if (this != &ray) {
            this->_origin = ray._origin;
            this->_direction = ray._direction;
        }
        return *this;
    }

    auto Ray2D::operator=(Ray2D &&ray) -> Ray2D &
    {
        if (this != &ray) {
            this->_origin = std::move(ray._origin);
            this->_direction = std::move(ray._direction);
        }
        return *this;
    }

    auto Ray2D::operator==(const Ray2D &ray) const -> bool
    {
        return this->_origin == ray._origin && this->_direction == ray._direction;
    }

    auto Ray2D::operator!=(const Ray2D &ray) const -> bool
    {
        return !(*this == ray);
    }

    auto Ray2D::getOrigin(void) const -> Point2D
    {
        return this->_origin;
    }

    auto Ray2D::getDirection(void) const -> Vector2D
    {
        return this->_direction;
    }

    auto Ray2D::setOrigin(const Point2D &origin) -> void
    {
        this->_origin = origin;
    }

    auto Ray2D::setDirection(const Vector2D &direction) -> void
    {
        this->_direction = direction;
    }

    auto Ray2D::pointAt(double t) const -> Point2D
    {
        return this->_origin + (this->_direction * t);
    }
}
