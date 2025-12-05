/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Circle2D
*/

#include "math/Circle2D.hpp"

namespace engine::math
{
    auto operator<<(std::ostream &os, const Circle2D &circle) -> std::ostream &
    {
        return os << "Circle2D: (Origin: " << circle.getOrigin() << ", Radius: " << circle.getRadius() << ")";
    }

    Circle2D::Circle2D(void) :
        _origin(Point2D()), _radius(0)
    {
    }

    Circle2D::Circle2D(const Point2D &origin, double radius) :
        _origin(origin), _radius(radius)
    {
    }

    Circle2D::Circle2D(double x, double y, double radius) :
        _origin(Point2D(x, y)), _radius(radius)
    {
    }

    Circle2D::Circle2D(const Circle2D &circle) :
        _origin(circle._origin), _radius(circle._radius)
    {
    }

    Circle2D::Circle2D(Circle2D &&circle) :
        _origin(std::move(circle._origin)), _radius(std::move(circle._radius))
    {
    }

    auto Circle2D::operator=(const Circle2D &circle) -> Circle2D &
    {
        if (this != &circle) {
            this->_origin = circle._origin;
            this->_radius = circle._radius;
        }
        return *this;
    }

    auto Circle2D::operator=(Circle2D &&circle) -> Circle2D &
    {
        if (this != &circle) {
            this->_origin = std::move(circle._origin);
            this->_radius = std::move(circle._radius);
        }
        return *this;
    }

    auto Circle2D::operator==(const Circle2D &circle) const -> bool
    {
        return this->_origin == circle._origin && this->_radius == circle._radius;
    }

    auto Circle2D::operator!=(const Circle2D &circle) const -> bool
    {
        return !(*this == circle);
    }

    auto Circle2D::operator+(const Vector2D &vector) const -> Circle2D
    {
        return Circle2D(this->_origin + vector, this->_radius);
    }

    auto Circle2D::operator+=(const Vector2D &vector) -> Circle2D &
    {
        this->_origin += vector;
        return *this;
    }

    auto Circle2D::operator-(const Vector2D &vector) const -> Circle2D
    {
        return Circle2D(this->_origin - vector, this->_radius);
    }

    auto Circle2D::operator-=(const Vector2D &vector) -> Circle2D &
    {
        this->_origin -= vector;
        return *this;
    }

    auto Circle2D::operator*(double scale) const -> Circle2D
    {
        return Circle2D(this->_origin, this->_radius * scale);
    }

    auto Circle2D::operator*=(double scale) -> Circle2D &
    {
        this->_radius *= scale;
        return *this;
    }

    auto Circle2D::operator/(double scale) const -> Circle2D
    {
        return Circle2D(this->_origin, this->_radius / scale);
    }

    auto Circle2D::operator/=(double scale) -> Circle2D &
    {
        this->_radius /= scale;
        return *this;
    }

    auto Circle2D::getOrigin(void) const -> Point2D
    {
        return this->_origin;
    }

    auto Circle2D::getRadius(void) const -> double
    {
        return this->_radius;
    }

    auto Circle2D::getBoundingBox(void) const -> Rectangle2D
    {
        return Rectangle2D(Point2D(this->_origin.getX() - this->_radius, this->_origin.getY() - this->_radius), Vector2D(this->_radius * 2, this->_radius * 2));
    }

    auto Circle2D::setOrigin(const Point2D &origin) -> void
    {
        this->_origin = origin;
    }

    auto Circle2D::setRadius(double radius) -> void
    {
        this->_radius = radius;
    }

    auto Circle2D::contains(const Point2D &point) const -> bool
    {
        double dx = point.getX() - this->_origin.getX();
        double dy = point.getY() - this->_origin.getY();
        double distanceSquared = dx * dx + dy * dy;

        return distanceSquared <= this->_radius * this->_radius;
    }

    auto Circle2D::intersects(const Circle2D &circle) const -> bool
    {
        double dx = circle._origin.getX() - this->_origin.getX();
        double dy = circle._origin.getY() - this->_origin.getY();
        double distanceSquared = dx * dx + dy * dy;
        double radiusSum = this->_radius + circle._radius;

        return distanceSquared <= radiusSum * radiusSum;
    }

    auto Circle2D::intersects(const Rectangle2D &rect) const -> bool
    {
        double closestX = clamp(this->_origin.getX(), rect.getLeft(), rect.getRight());
        double closestY = clamp(this->_origin.getY(), rect.getTop(), rect.getBottom());

        double distanceX = this->_origin.getX() - closestX;
        double distanceY = this->_origin.getY() - closestY;

        double distanceSquared = (distanceX * distanceX) + (distanceY * distanceY);

        return distanceSquared < (this->_radius * this->_radius);
    }

    auto Circle2D::move(double dx, double dy) -> void
    {
        this->_origin.move(dx, dy);
    }

    auto Circle2D::diameter(void) const -> double
    {
        return this->_radius * 2;
    }

    auto Circle2D::area(void) const -> double
    {
        return M_PI * this->_radius * this->_radius;
    }
}
