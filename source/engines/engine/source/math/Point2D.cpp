/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Point2D
*/

#include "math/Point2D.hpp"

namespace engine::math
{
    auto operator<<(std::ostream &os, const Point2D &point) -> std::ostream &
    {
        return os << "Point2D: (" << point.getX() << ", " << point.getY() << ")";
    }

    Point2D::Point2D(void) :
        _x(0), _y(0)
    {
    }

    Point2D::Point2D(double x, double y) :
        _x(x), _y(y)
    {
    }

    Point2D::Point2D(const Point2D &point) :
        _x(point._x), _y(point._y)
    {
    }

    Point2D::Point2D(Point2D &&point) :
        _x(point._x), _y(point._y)
    {
    }

    auto Point2D::operator=(const Point2D &point) -> Point2D &
    {
        if (this != &point) {
            this->_x = point._x;
            this->_y = point._y;
        }
        return *this;
    }

    auto Point2D::operator=(Point2D &&point) -> Point2D &
    {
        if (this != &point) {
            this->_x = std::move(point._x);
            this->_y = std::move(point._y);
        }
        return *this;
    }

    auto Point2D::operator==(const Point2D &point) const -> bool
    {
        return this->_x == point._x && this->_y == point._y;
    }

    auto Point2D::operator!=(const Point2D &point) const -> bool
    {
        return this->_x != point._x || this->_y != point._y;
    }

    auto Point2D::operator+(const Vector2D &vector) const -> Point2D
    {
        return Point2D(this->_x + vector.getX(), this->_y + vector.getY());
    }

    auto Point2D::operator+=(const Vector2D &vector) -> Point2D &
    {
        this->_x += vector.getX();
        this->_y += vector.getY();
        return *this;
    }

    auto Point2D::operator-(const Vector2D &vector) const -> Point2D
    {
        return Point2D(this->_x - vector.getX(), this->_y - vector.getY());
    }

    auto Point2D::operator-=(const Vector2D &vector) -> Point2D &
    {
        this->_x -= vector.getX();
        this->_y -= vector.getY();
        return *this;
    }

    auto Point2D::getX(void) const -> double
    {
        return this->_x;
    }

    auto Point2D::getY(void) const -> double
    {
        return this->_y;
    }

    auto Point2D::setX(double x) -> void
    {
        this->_x = x;
    }

    auto Point2D::setY(double y) -> void
    {
        this->_y = y;
    }

    auto Point2D::distance(const Point2D &point) const -> double
    {
        double dx = this->_x - point._x;
        double dy = this->_y - point._y;

        return std::sqrt(dx * dx + dy * dy);
    }

    auto Point2D::distanceSquared(const Point2D &point) const -> double
    {
        double dx = this->_x - point._x;
        double dy = this->_y - point._y;

        return dx * dx + dy * dy;
    }

    auto Point2D::move(double dx, double dy) -> void
    {
        this->_x += dx;
        this->_y += dy;
    }
}
