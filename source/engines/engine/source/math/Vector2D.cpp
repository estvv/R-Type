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

    Vector2D::Vector2D(float x, float y) :
        _x(x), _y(y)
    {
    }

    Vector2D::Vector2D(Vector2D &&vector) noexcept :
        _x(vector._x), _y(vector._y)
    {
    }

    auto Vector2D::operator=(const Vector2D &vector) -> Vector2D &
    {
        if (this != &vector) {
            this->_x = vector._x;
            this->_y = vector._y;
        }
        return *this;
    }

    auto Vector2D::operator=(Vector2D &&vector) noexcept -> Vector2D &
    {
        if (this != &vector) {
            this->_x = vector._x;
            this->_y = vector._y;
        }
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

    auto Vector2D::operator+(float value) const -> Vector2D
    {
        return {this->_x + value, this->_y + value};
    }

    auto Vector2D::operator+(const Vector2D &vector) const -> Vector2D
    {
        return {this->_x + vector._x, this->_y + vector._y};
    }

    auto Vector2D::operator+=(const Vector2D &vector) -> Vector2D &
    {
        this->_x += vector._x;
        this->_y += vector._y;
        return *this;
    }

    auto Vector2D::operator+=(float value) -> Vector2D &
    {
        this->_x += value;
        this->_y += value;
        return *this;
    }

    auto Vector2D::operator-(void) const -> Vector2D
    {
        return {-this->_x, -this->_y};
    }

    auto Vector2D::operator-(float value) const -> Vector2D
    {
        return {this->_x - value, this->_y - value};
    }

    auto Vector2D::operator-(const Vector2D &vector) const -> Vector2D
    {
        return {this->_x - vector._x, this->_y - vector._y};
    }

    auto Vector2D::operator-=(float value) -> Vector2D &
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

    auto Vector2D::operator*(float value) const -> Vector2D
    {
        return {this->_x * value, this->_y * value};
    }

    auto Vector2D::operator*(const Vector2D &vector) const -> Vector2D
    {
        return {this->_x * vector._x, this->_y * vector._y};
    }

    auto Vector2D::operator*=(float value) -> Vector2D &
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

    auto Vector2D::operator/(float value) const -> Vector2D
    {
        return {this->_x / value, this->_y / value};
    }

    auto Vector2D::operator/(const Vector2D &vector) const -> Vector2D
    {
        return {this->_x / vector._x, this->_y / vector._y};
    }

    auto Vector2D::operator/=(float value) -> Vector2D &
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

    auto Vector2D::getX(void) const -> float
    {
        return this->_x;
    }

    auto Vector2D::getY(void) const -> float
    {
        return this->_y;
    }

    auto Vector2D::setX(float x) -> void
    {
        this->_x = x;
    }

    auto Vector2D::setY(float y) -> void
    {
        this->_y = y;
    }

    auto Vector2D::dot(const Vector2D &vector) const -> float
    {
        return (this->_x * vector._x) + (this->_y * vector._y);
    }

    auto Vector2D::normalized(void) const -> Vector2D
    {
        float len = this->length();

        if (len == 0) {
            return {0.0, 0.0};
        }
        return {this->_x / len, this->_y / len};
    }

    auto Vector2D::length(void) const -> float
    {
        return std::sqrt((this->_x * this->_x) + (this->_y * this->_y));
    }

    auto Vector2D::lengthSquared(void) const -> float
    {
        return (this->_x * this->_x) + (this->_y * this->_y);
    }

    auto Vector2D::distance(const Vector2D &vector) const -> float
    {
        float dx = this->_x - vector._x;
        float dy = this->_y - vector._y;

        return std::sqrt((dx * dx) + (dy * dy));
    }

    auto Vector2D::distanceSquared(const Vector2D &vector) const -> float
    {
        float dx = this->_x - vector._x;
        float dy = this->_y - vector._y;

        return (dx * dx) + (dy * dy);
    }

    auto Vector2D::rotate(float angle) -> void
    {
        float rad = static_cast<float>(angle * (M_PI / 180.0));
        float cosA = std::cos(rad);
        float sinA = std::sin(rad);

        this->_x = (this->_x * cosA) - (this->_y * sinA);
        this->_y = (this->_x * sinA) + (this->_y * cosA);
    }

    auto Vector2D::rotated(float angle) const -> Vector2D
    {
        float rad = static_cast<float>(angle * (M_PI / 180.0));
        float cosA = std::cos(rad);
        float sinA = std::sin(rad);

        return {(this->_x * cosA) - (this->_y * sinA), (this->_x * sinA) + (this->_y * cosA)};
    }

    auto Vector2D::angle(void) const -> float
    {
        return static_cast<float>(std::atan2(this->_y, this->_x) * (180.0 / M_PI));
    }

    auto Vector2D::cross(const Vector2D &vector) const -> float
    {
        return (this->_x * vector._y) - (this->_y * vector._x);
    }
}
