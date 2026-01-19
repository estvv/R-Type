/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Vector2D
*/

#pragma once

#include "math/Vector2D.hpp"

namespace engine::math
{
    template <typename T>
    auto operator<<(std::ostream &os, const Vector2D<T> &vector) -> std::ostream &
    {
        return os << "Vector2D: (" << vector.getX() << ", " << vector.getY() << ")";
    }

    template <typename T>
    Vector2D<T>::Vector2D(void) :
        _x(0), _y(0)
    {
    }

    template <typename T>
    Vector2D<T>::Vector2D(T x, T y) :
        _x(x), _y(y)
    {
    }

    template <typename T>
    Vector2D<T>::Vector2D(Vector2D &&vector) noexcept :
        _x(vector._x), _y(vector._y)
    {
    }

    template <typename T>
    auto Vector2D<T>::operator=(const Vector2D &vector) -> Vector2D &
    {
        if (this != &vector) {
            this->_x = vector._x;
            this->_y = vector._y;
        }
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator=(Vector2D &&vector) noexcept -> Vector2D &
    {
        if (this != &vector) {
            this->_x = vector._x;
            this->_y = vector._y;
        }
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator==(const Vector2D &vector) const -> bool
    {
        return this->_x == vector._x && this->_y == vector._y;
    }

    template <typename T>
    auto Vector2D<T>::operator!=(const Vector2D &vector) const -> bool
    {
        return this->_x != vector._x || this->_y != vector._y;
    }

    template <typename T>
    auto Vector2D<T>::operator+(T value) const -> Vector2D
    {
        return {this->_x + value, this->_y + value};
    }

    template <typename T>
    auto Vector2D<T>::operator+(const Vector2D &vector) const -> Vector2D
    {
        return {this->_x + vector._x, this->_y + vector._y};
    }

    template <typename T>
    auto Vector2D<T>::operator+=(const Vector2D &vector) -> Vector2D &
    {
        this->_x += vector._x;
        this->_y += vector._y;
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator+=(T value) -> Vector2D &
    {
        this->_x += value;
        this->_y += value;
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator-(void) const -> Vector2D
    {
        return {-this->_x, -this->_y};
    }

    template <typename T>
    auto Vector2D<T>::operator-(T value) const -> Vector2D
    {
        return {this->_x - value, this->_y - value};
    }

    template <typename T>
    auto Vector2D<T>::operator-(const Vector2D &vector) const -> Vector2D
    {
        return {this->_x - vector._x, this->_y - vector._y};
    }

    template <typename T>
    auto Vector2D<T>::operator-=(T value) -> Vector2D &
    {
        this->_x -= value;
        this->_y -= value;
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator-=(const Vector2D &vector) -> Vector2D &
    {
        this->_x -= vector._x;
        this->_y -= vector._y;
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator*(T value) const -> Vector2D
    {
        return {this->_x * value, this->_y * value};
    }

    template <typename T>
    auto Vector2D<T>::operator*(const Vector2D &vector) const -> Vector2D
    {
        return {this->_x * vector._x, this->_y * vector._y};
    }

    template <typename T>
    auto Vector2D<T>::operator*=(T value) -> Vector2D &
    {
        this->_x *= value;
        this->_y *= value;
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator*=(const Vector2D &vector) -> Vector2D &
    {
        this->_x *= vector._x;
        this->_y *= vector._y;
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator/(T value) const -> Vector2D
    {
        return {this->_x / value, this->_y / value};
    }

    template <typename T>
    auto Vector2D<T>::operator/(const Vector2D &vector) const -> Vector2D
    {
        return {this->_x / vector._x, this->_y / vector._y};
    }

    template <typename T>
    auto Vector2D<T>::operator/=(T value) -> Vector2D &
    {
        this->_x /= value;
        this->_y /= value;
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::operator/=(const Vector2D &vector) -> Vector2D &
    {
        this->_x /= vector._x;
        this->_y /= vector._y;
        return *this;
    }

    template <typename T>
    auto Vector2D<T>::getX(void) const -> T
    {
        return this->_x;
    }

    template <typename T>
    auto Vector2D<T>::getY(void) const -> T
    {
        return this->_y;
    }

    template <typename T>
    auto Vector2D<T>::setX(T x) -> void
    {
        this->_x = x;
    }

    template <typename T>
    auto Vector2D<T>::setY(T y) -> void
    {
        this->_y = y;
    }

    template <typename T>
    auto Vector2D<T>::dot(const Vector2D &vector) const -> T
    {
        return (this->_x * vector._x) + (this->_y * vector._y);
    }

    template <typename T>
    auto Vector2D<T>::normalized(void) const -> Vector2D
    {
        float len = this->length();

        if (len == 0) {
            return {0.0, 0.0};
        }
        return {this->_x / len, this->_y / len};
    }

    template <typename T>
    auto Vector2D<T>::length(void) const -> float
    {
        return std::sqrt((this->_x * this->_x) + (this->_y * this->_y));
    }

    template <typename T>
    auto Vector2D<T>::lengthSquared(void) const -> T
    {
        return (this->_x * this->_x) + (this->_y * this->_y);
    }

    template <typename T>
    auto Vector2D<T>::distance(const Vector2D &vector) const -> T
    {
        T dx = this->_x - vector._x;
        T dy = this->_y - vector._y;

        return std::sqrt((dx * dx) + (dy * dy));
    }

    template <typename T>
    auto Vector2D<T>::distanceSquared(const Vector2D &vector) const -> T
    {
        T dx = this->_x - vector._x;
        T dy = this->_y - vector._y;

        return (dx * dx) + (dy * dy);
    }

    template <typename T>
    auto Vector2D<T>::rotate(T angle) -> void
    {
        T rad = static_cast<T>(angle * (M_PI / 180.0));
        T cosA = std::cos(rad);
        T sinA = std::sin(rad);
        T oldX = this->_x;
        T oldY = this->_y;

        this->_x = (oldX * cosA) - (oldY * sinA);
        this->_y = (oldX * sinA) + (oldY * cosA);
    }

    template <typename T>
    auto Vector2D<T>::rotated(T angle) const -> Vector2D
    {
        T rad = static_cast<T>(angle * (M_PI / 180.0));
        T cosA = std::cos(rad);
        T sinA = std::sin(rad);

        return {(this->_x * cosA) - (this->_y * sinA), (this->_x * sinA) + (this->_y * cosA)};
    }

    template <typename T>
    auto Vector2D<T>::angle(void) const -> T
    {
        return static_cast<T>(std::atan2(this->_y, this->_x) * (180.0 / M_PI));
    }

    template <typename T>
    auto Vector2D<T>::cross(const Vector2D &vector) const -> T
    {
        return (this->_x * vector._y) - (this->_y * vector._x);
    }
}
