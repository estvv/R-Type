/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Point2D
*/

#pragma once

#include "math/Point2D.hpp"

namespace engine::math
{
    template <typename T>
    auto operator<<(std::ostream &os, const Point2D<T> &point) -> std::ostream &
    {
        return os << "Point2D: (" << point.getX() << ", " << point.getY() << ")";
    }

    template <typename T>
    Point2D<T>::Point2D(void) :
        _x(0), _y(0)
    {
    }

    template <typename T>
    Point2D<T>::Point2D(T x, T y) :
        _x(x), _y(y)
    {
    }

    template <typename T>
    Point2D<T>::Point2D(Point2D &&point) noexcept :
        _x(point._x), _y(point._y)
    {
    }

    template <typename T>
    auto Point2D<T>::operator=(const Point2D &point) -> Point2D &
    {
        if (this != &point) {
            this->_x = point._x;
            this->_y = point._y;
        }
        return *this;
    }

    template <typename T>
    auto Point2D<T>::operator=(Point2D &&point) noexcept -> Point2D &
    {
        if (this != &point) {
            this->_x = point._x;
            this->_y = point._y;
        }
        return *this;
    }

    template <typename T>
    auto Point2D<T>::operator==(const Point2D &point) const -> bool
    {
        return this->_x == point._x && this->_y == point._y;
    }

    template <typename T>
    auto Point2D<T>::operator!=(const Point2D &point) const -> bool
    {
        return this->_x != point._x || this->_y != point._y;
    }

    template <typename T>
    auto Point2D<T>::operator+(const Vector2D<T> &vector) const -> Point2D
    {
        return {this->_x + vector.getX(), this->_y + vector.getY()};
    }

    template <typename T>
    auto Point2D<T>::operator+=(const Vector2D<T> &vector) -> Point2D &
    {
        this->_x += vector.getX();
        this->_y += vector.getY();
        return *this;
    }

    template <typename T>
    auto Point2D<T>::operator-(const Vector2D<T> &vector) const -> Point2D
    {
        return {this->_x - vector.getX(), this->_y - vector.getY()};
    }

    template <typename T>
    auto Point2D<T>::operator-=(const Vector2D<T> &vector) -> Point2D &
    {
        this->_x -= vector.getX();
        this->_y -= vector.getY();
        return *this;
    }

    template <typename T>
    auto Point2D<T>::getX(void) const -> T
    {
        return this->_x;
    }

    template <typename T>
    auto Point2D<T>::getY(void) const -> T
    {
        return this->_y;
    }

    template <typename T>
    auto Point2D<T>::setX(T x) -> void
    {
        this->_x = x;
    }

    template <typename T>
    auto Point2D<T>::setY(T y) -> void
    {
        this->_y = y;
    }

    template <typename T>
    auto Point2D<T>::distance(const Point2D &point) const -> float
    {
        float dx = this->_x - point._x;
        float dy = this->_y - point._y;

        return std::sqrt((dx * dx) + (dy * dy));
    }

    template <typename T>
    auto Point2D<T>::distanceSquared(const Point2D &point) const -> T
    {
        float dx = this->_x - point._x;
        float dy = this->_y - point._y;

        return (dx * dx) + (dy * dy);
    }

    template <typename T>
    auto Point2D<T>::move(T dx, T dy) -> void
    {
        this->_x += dx;
        this->_y += dy;
    }
}
