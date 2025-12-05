/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Vector2D
*/

#include "math/Vector2D.hpp"

namespace engine::math
{
    auto operator<<(std::ostream &os, const Vector2D &vector) -> std::ostream &
    {
        return os << "Vector2D: (" << vector.getX() << ", " << vector.getY() << ")";
    }

    Vector2D::Vector2D(void) :
        _x(0), _y(0)
    {
    }

    Vector2D::Vector2D(double x, double y) :
        _x(x), _y(y)
    {
    }

    Vector2D::Vector2D(const Vector2D &vector) :
        _x(vector._x), _y(vector._y)
    {
    }

    Vector2D::Vector2D(Vector2D &&vector) :
        _x(std::move(vector._x)), _y(std::move(vector._y))
    {
    }

    auto Vector2D::operator=(const Vector2D &vector) -> Vector2D &
    {
        this->_x = vector._x;
        this->_y = vector._y;
        return *this;
    }

    auto Vector2D::operator=(Vector2D &&vector) -> Vector2D &
    {
        this->_x = vector._x;
        this->_y = vector._y;
        return *this;
    }

    auto Vector2D::operator==(const Vector2D &vector) const -> bool
    {
        return this->_x == vector._x && this->_y == vector._y;
    }

    auto Vector2D::operator!=(const Vector2D &vector) const -> bool
    {
        return this->_x != vector._x || this->_y != vector._y;
    }

    auto Vector2D::operator+(double value) const -> Vector2D
    {
        return Vector2D(this->_x + value, this->_y + value);
    }

    auto Vector2D::operator+(const Vector2D &vector) const -> Vector2D
    {
        return Vector2D(this->_x + vector._x, this->_y + vector._y);
    }

    auto Vector2D::operator+=(const Vector2D &vector) -> Vector2D &
    {
        this->_x += vector._x;
        this->_y += vector._y;
        return *this;
    }

    auto Vector2D::operator+=(double value) -> Vector2D &
    {
        this->_x += value;
        this->_y += value;
        return *this;
    }

    auto Vector2D::operator-(void) const -> Vector2D
    {
        return Vector2D(-this->_x, -this->_y);
    }

    auto Vector2D::operator-(double value) const -> Vector2D
    {
        return Vector2D(this->_x - value, this->_y - value);
    }

    auto Vector2D::operator-(const Vector2D &vector) const -> Vector2D
    {
        return Vector2D(this->_x - vector._x, this->_y - vector._y);
    }

    auto Vector2D::operator-=(double value) -> Vector2D &
    {
        this->_x -= value;
        this->_y -= value;
        return *this;
    }

    auto Vector2D::operator-=(const Vector2D &vector) -> Vector2D &
    {
        this->_x -= vector._x;
        this->_y -= vector._y;
        return *this;
    }

    auto Vector2D::operator*(double value) const -> Vector2D
    {
        return Vector2D(this->_x * value, this->_y * value);
    }

    auto Vector2D::operator*(const Vector2D &vector) const -> Vector2D
    {
        return Vector2D(this->_x * vector._x, this->_y * vector._y);
    }

    auto Vector2D::operator*=(double value) -> Vector2D &
    {
        this->_x *= value;
        this->_y *= value;
        return *this;
    }

    auto Vector2D::operator*=(const Vector2D &vector) -> Vector2D &
    {
        this->_x *= vector._x;
        this->_y *= vector._y;
        return *this;
    }

    auto Vector2D::operator/(double value) const -> Vector2D
    {
        return Vector2D(this->_x / value, this->_y / value);
    }

    auto Vector2D::operator/(const Vector2D &vector) const -> Vector2D
    {
        return Vector2D(this->_x / vector._x, this->_y / vector._y);
    }

    auto Vector2D::operator/=(double value) -> Vector2D &
    {
        this->_x /= value;
        this->_y /= value;
        return *this;
    }

    auto Vector2D::operator/=(const Vector2D &vector) -> Vector2D &
    {
        this->_x /= vector._x;
        this->_y /= vector._y;
        return *this;
    }

    auto Vector2D::getX(void) const -> double
    {
        return this->_x;
    }

    auto Vector2D::getY(void) const -> double
    {
        return this->_y;
    }

    auto Vector2D::setX(double x) -> void
    {
        this->_x = x;
    }

    auto Vector2D::setY(double y) -> void
    {
        this->_y = y;
    }

    auto Vector2D::dot(const Vector2D &vector) const -> double
    {
        return this->_x * vector._x + this->_y * vector._y;
    }

    auto Vector2D::normalized(void) const -> Vector2D
    {
        double len = this->length();

        if (len == 0) {
            return Vector2D(0.0, 0.0);
        }
        return Vector2D(this->_x / len, this->_y / len);
    }

    auto Vector2D::length(void) const -> double
    {
        return std::sqrt(this->_x * this->_x + this->_y * this->_y);
    }

    auto Vector2D::lengthSquared(void) const -> double
    {
        return this->_x * this->_x + this->_y * this->_y;
    }

    auto Vector2D::distance(const Vector2D &vector) const -> double
    {
        double dx = this->_x - vector._x;
        double dy = this->_y - vector._y;

        return std::sqrt(dx * dx + dy * dy);
    }

    auto Vector2D::distanceSquared(const Vector2D &vector) const -> double
    {
        double dx = this->_x - vector._x;
        double dy = this->_y - vector._y;

        return dx * dx + dy * dy;
    }

    auto Vector2D::rotate(double angle) -> void
    {
        double rad = angle * (M_PI / 180.0);
        double cosA = std::cos(rad);
        double sinA = std::sin(rad);

        this->_x = this->_x * cosA - this->_y * sinA;
        this->_y = this->_x * sinA + this->_y * cosA;
    }

    auto Vector2D::rotated(double angle) const -> Vector2D
    {
        double rad = angle * (M_PI / 180.0);
        double cosA = std::cos(rad);
        double sinA = std::sin(rad);

        return Vector2D(
            this->_x * cosA - this->_y * sinA,
            this->_x * sinA + this->_y * cosA
        );
    }

    auto Vector2D::angle(void) const -> double
    {
        return std::atan2(this->_y, this->_x) * (180.0 / M_PI);
    }

    auto Vector2D::cross(const Vector2D &vector) const -> double
    {
        return this->_x * vector._y - this->_y * vector._x;
    }
}
