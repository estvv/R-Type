/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Rectangle2D
*/

#include "math/Rectangle2D.hpp"

namespace engine::math
{
    auto operator<<(std::ostream &os, const Rectangle2D &rect) -> std::ostream &
    {
        return os << "Rectangle2D: (Origin: (" << rect.getOrigin().getX() << ", " << rect.getOrigin().getY() << "), Size: (" << rect.getSize().getX() << ", " << rect.getSize().getY() << "))";
    }

    Rectangle2D::Rectangle2D(void) :
        _origin(Point2D(0, 0)), _size(Vector2D(0, 0))
    {
    }

    Rectangle2D::Rectangle2D(double x, double y, double w, double h) :
        _origin(Point2D(x, y)), _size(Vector2D(w, h))
    {
    }

    Rectangle2D::Rectangle2D(const Point2D &origin, const Vector2D &size) :
        _origin(origin), _size(size)
    {
    }

    Rectangle2D::Rectangle2D(const Rectangle2D &rect) :
        _origin(rect._origin), _size(rect._size)
    {
    }

    Rectangle2D::Rectangle2D(Rectangle2D &&rect) :
        _origin(std::move(rect._origin)), _size(std::move(rect._size))
    {
    }

    auto Rectangle2D::operator=(const Rectangle2D &rect) -> Rectangle2D &
    {
        this->_origin = rect._origin;
        this->_size = rect._size;
        return *this;
    }

    auto Rectangle2D::operator=(Rectangle2D &&rect) -> Rectangle2D &
    {
        this->_origin = rect._origin;
        this->_size = rect._size;
        return *this;
    }

    auto Rectangle2D::operator==(const Rectangle2D &rect) const -> bool
    {
        return this->_origin == rect._origin && this->_size == rect._size;
    }

    auto Rectangle2D::operator!=(const Rectangle2D &rect) const -> bool
    {
        return !(*this == rect);
    }

    auto Rectangle2D::operator+(const Vector2D &v) const -> Rectangle2D
    {
        Rectangle2D result(*this);
        result._origin = result._origin + v;
        return result;
    }

    auto Rectangle2D::operator+=(const Vector2D &v) -> Rectangle2D &
    {
        this->_origin = this->_origin + v;
        return *this;
    }

    auto Rectangle2D::operator-(const Vector2D &v) const -> Rectangle2D
    {
        Rectangle2D result(*this);
        result._origin = result._origin - v;
        return result;
    }

    auto Rectangle2D::operator-=(const Vector2D &v) -> Rectangle2D &
    {
        this->_origin = this->_origin - v;
        return *this;
    }

    auto Rectangle2D::operator*(double scale) const -> Rectangle2D
    {
        Rectangle2D result(*this);
        result._size = Vector2D(this->_size.getX() * scale, this->_size.getY() * scale);
        return result;
    }

    auto Rectangle2D::operator*=(double scale) -> Rectangle2D &
    {
        this->_size = Vector2D(this->_size.getX() * scale, this->_size.getY() * scale);
        return *this;
    }

    auto Rectangle2D::getOrigin(void) const -> Point2D
    {
        return this->_origin;
    }

    auto Rectangle2D::getSize(void) const -> Vector2D
    {
        return this->_size;
    }

    auto Rectangle2D::getLeft(void) const -> double
    {
        return this->_origin.getX();
    }

    auto Rectangle2D::getRight(void) const -> double
    {
        return this->_origin.getX() + this->_size.getX();
    }

    auto Rectangle2D::getTop(void) const -> double
    {
        return this->_origin.getY();
    }

    auto Rectangle2D::getBottom(void) const -> double
    {
        return this->_origin.getY() + this->_size.getY();
    }

    auto Rectangle2D::getCenter(void) const -> Point2D
    {
        return Point2D(this->getLeft() + this->_size.getX() / 2.0, this->getTop() + this->_size.getY() / 2.0);
    }

    auto Rectangle2D::setOrigin(const Point2D &origin) -> void
    {
        this->_origin = origin;
    }

    auto Rectangle2D::setSize(const Vector2D &size) -> void
    {
        this->_size = size;
    }

    auto Rectangle2D::contains(const Point2D &point) const -> bool
    {
        return (point.getX() >= this->getLeft() && point.getX() <= this->getRight() && point.getY() >= this->getTop() && point.getY() <= this->getBottom());
    }

    auto Rectangle2D::contains(const Rectangle2D &rect) const -> bool
    {
        return (rect.getLeft() >= this->getLeft() && rect.getRight() <= this->getRight() && rect.getTop() >= this->getTop() && rect.getBottom() <= this->getBottom());
    }

    auto Rectangle2D::intersects(const Rectangle2D &rect) const -> bool
    {
        return !(rect.getLeft() > this->getRight() || rect.getRight() < this->getLeft() || rect.getTop() > this->getBottom() || rect.getBottom() < this->getTop());
    }

    auto Rectangle2D::getIntersection(const Rectangle2D &rect) const -> Rectangle2D
    {
        double left = std::max(this->getLeft(), rect.getLeft());
        double right = std::min(this->getRight(), rect.getRight());
        double top =  std::max(this->getTop(), rect.getTop());
        double bottom = std::min(this->getBottom(), rect.getBottom());

        if (left < right && top < bottom) {
            return Rectangle2D(Point2D(left, top), Vector2D(right - left, bottom - top));
        } else {
            return Rectangle2D();
        }
    }

    auto Rectangle2D::intersects(const Circle2D &circle) const -> bool
    {
        double closestX = clamp(circle.getOrigin().getX(), this->getLeft(), this->getRight());
        double closestY = clamp(circle.getOrigin().getY(), this->getTop(), this->getBottom());

        double distanceX = circle.getOrigin().getX() - closestX;
        double distanceY = circle.getOrigin().getY() - closestY;

        double distanceSquared = (distanceX * distanceX) + (distanceY * distanceY);

        return distanceSquared < (circle.getRadius() * circle.getRadius());
    }

    auto Rectangle2D::move(double dx, double dy) -> void
    {
        this->_origin.setX(this->_origin.getX() + dx);
        this->_origin.setY(this->_origin.getY() + dy);
    }

    auto Rectangle2D::area(void) const -> double
    {
        return this->_size.getX() * this->_size.getY();
    }
}
