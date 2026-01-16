/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Rectangle2D
*/

#pragma once

#include "math/Rectangle2D.hpp"

namespace engine::math
{
    template <typename T>
    auto operator<<(std::ostream &os, const Rectangle2D<T> &rect) -> std::ostream &
    {
        return os << "Rectangle2D: (Origin: (" << rect.getOrigin().getX() << ", " << rect.getOrigin().getY() << "), Size: (" << rect.getSize().getX() << ", " << rect.getSize().getY() << "))";
    }

    template <typename T>
    Rectangle2D<T>::Rectangle2D(void) :
        _origin(Point2D(0, 0)), _size(Vector2D(0, 0))
    {
    }

    template <typename T>
    Rectangle2D<T>::Rectangle2D(T x, T y, T w, T h) :
        _origin(Point2D(x, y)), _size(Vector2D(w, h))
    {
    }

    template <typename T>
    Rectangle2D<T>::Rectangle2D(const Point2D<T> &origin, const Vector2D<T> &size) :
        _origin(origin), _size(size)
    {
    }

    template <typename T>
    Rectangle2D<T>::Rectangle2D(Rectangle2D &&rect) noexcept :
        _origin(std::move(rect._origin)), _size(std::move(rect._size))
    {
    }

    template <typename T>
    auto Rectangle2D<T>::operator=(const Rectangle2D &rect) -> Rectangle2D &
    {
        if (this != &rect) {
            this->_origin = rect._origin;
            this->_size = rect._size;
        }
        return *this;
    }

    template <typename T>
    auto Rectangle2D<T>::operator=(Rectangle2D &&rect) noexcept -> Rectangle2D &
    {
        if (this != &rect) {
            this->_origin = std::move(rect._origin);
            this->_size = std::move(rect._size);
        }
        return *this;
    }

    template <typename T>
    auto Rectangle2D<T>::operator==(const Rectangle2D &rect) const -> bool
    {
        return this->_origin == rect._origin && this->_size == rect._size;
    }

    template <typename T>
    auto Rectangle2D<T>::operator!=(const Rectangle2D &rect) const -> bool
    {
        return !(*this == rect);
    }

    template <typename T>
    auto Rectangle2D<T>::operator+(const Vector2D<T> &v) const -> Rectangle2D
    {
        Rectangle2D result(*this);

        result._origin = result._origin + v;
        return result;
    }

    template <typename T>
    auto Rectangle2D<T>::operator+=(const Vector2D<T> &v) -> Rectangle2D &
    {
        this->_origin = this->_origin + v;
        return *this;
    }

    template <typename T>
    auto Rectangle2D<T>::operator-(const Vector2D<T> &v) const -> Rectangle2D
    {
        Rectangle2D result(*this);

        result._origin = result._origin - v;
        return result;
    }

    template <typename T>
    auto Rectangle2D<T>::operator-=(const Vector2D<T> &v) -> Rectangle2D &
    {
        this->_origin = this->_origin - v;
        return *this;
    }

    template <typename T>
    auto Rectangle2D<T>::operator*(T scale) const -> Rectangle2D
    {
        Rectangle2D result(*this);

        result._size = Vector2D(this->_size.getX() * scale, this->_size.getY() * scale);
        return result;
    }

    template <typename T>
    auto Rectangle2D<T>::operator*=(T scale) -> Rectangle2D &
    {
        this->_size = Vector2D(this->_size.getX() * scale, this->_size.getY() * scale);
        return *this;
    }

    template <typename T>
    auto Rectangle2D<T>::getOrigin(void) const -> Point2D<T>
    {
        return this->_origin;
    }

    template <typename T>
    auto Rectangle2D<T>::getSize(void) const -> Vector2D<T>
    {
        return this->_size;
    }

    template <typename T>
    auto Rectangle2D<T>::getLeft(void) const -> T
    {
        return this->_origin.getX();
    }

    template <typename T>
    auto Rectangle2D<T>::getRight(void) const -> T
    {
        return this->_origin.getX() + this->_size.getX();
    }

    template <typename T>
    auto Rectangle2D<T>::getTop(void) const -> T
    {
        return this->_origin.getY();
    }

    template <typename T>
    auto Rectangle2D<T>::getBottom(void) const -> T
    {
        return this->_origin.getY() + this->_size.getY();
    }

    template <typename T>
    auto Rectangle2D<T>::getCenter(void) const -> Point2D<T>
    {
        return {(this->getLeft() + this->_size.getX()) / 2.0F, (this->getTop() + this->_size.getY()) / 2.0F};
    }

    template <typename T>
    auto Rectangle2D<T>::setOrigin(const Point2D<T> &origin) -> void
    {
        this->_origin = origin;
    }

    template <typename T>
    auto Rectangle2D<T>::setSize(const Vector2D<T> &size) -> void
    {
        this->_size = size;
    }

    template <typename T>
    auto Rectangle2D<T>::contains(const Point2D<T> &point) const -> bool
    {
        return (point.getX() >= this->getLeft() && point.getX() <= this->getRight() && point.getY() >= this->getTop() && point.getY() <= this->getBottom());
    }

    template <typename T>
    auto Rectangle2D<T>::contains(const Rectangle2D &rect) const -> bool
    {
        return (rect.getLeft() >= this->getLeft() && rect.getRight() <= this->getRight() && rect.getTop() >= this->getTop() && rect.getBottom() <= this->getBottom());
    }

    template <typename T>
    auto Rectangle2D<T>::intersects(const Rectangle2D &rect) const -> bool
    {
        return (rect.getLeft() > this->getRight()) || (rect.getRight() < this->getLeft()) || (rect.getTop() > this->getBottom()) || (rect.getBottom() < this->getTop());
    }

    template <typename T>
    auto Rectangle2D<T>::getIntersection(const Rectangle2D &rect) const -> Rectangle2D
    {
        T left = std::max(this->getLeft(), rect.getLeft());
        T right = std::min(this->getRight(), rect.getRight());
        T top = std::max(this->getTop(), rect.getTop());
        T bottom = std::min(this->getBottom(), rect.getBottom());

        if (left < right && top < bottom) {
            return {Point2D(left, top), Vector2D(right - left, bottom - top)};
        }
        return {};
    }

    template <typename T>
    auto Rectangle2D<T>::move(T dx, T dy) -> void
    {
        this->_origin.setX(this->_origin.getX() + dx);
        this->_origin.setY(this->_origin.getY() + dy);
    }

    template <typename T>
    auto Rectangle2D<T>::area(void) const -> T
    {
        return this->_size.getX() * this->_size.getY();
    }
}
