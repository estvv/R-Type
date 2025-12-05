/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Rectangle
*/

#pragma once

#include <cmath>
#include <ostream>
#include "math/Vector2D.hpp"
#include "math/Point2D.hpp"
#include "math/Circle2D.hpp"

namespace engine::math
{
    class Vector2D;
    class Point2D;
    class Circle2D;

    class Rectangle2D
    {
        public:
            Rectangle2D(void);
            Rectangle2D(double x, double y, double w, double h);
            Rectangle2D(const Point2D &origin, const Vector2D &size);
            Rectangle2D(const Rectangle2D &rect);
            Rectangle2D(Rectangle2D &&rect);

            ~Rectangle2D() = default;

            auto operator=(const Rectangle2D &rect) -> Rectangle2D &;
            auto operator=(Rectangle2D &&rect) -> Rectangle2D &;

            auto operator==(const Rectangle2D &rect) const -> bool;
            auto operator!=(const Rectangle2D &rect) const -> bool;

            auto operator+(const Vector2D &v) const -> Rectangle2D;
            auto operator+=(const Vector2D &v) -> Rectangle2D &;
            auto operator-(const Vector2D &v) const -> Rectangle2D;
            auto operator-=(const Vector2D &v) -> Rectangle2D &;
            auto operator*(double scale) const -> Rectangle2D;
            auto operator*=(double scale) -> Rectangle2D &;

            auto getOrigin(void) const -> Point2D;
            auto getSize(void) const -> Vector2D;
            auto getLeft(void) const -> double;
            auto getRight(void) const -> double;
            auto getTop(void) const -> double;
            auto getBottom(void) const -> double;
            auto getCenter(void) const -> Point2D;

            auto setOrigin(const Point2D &origin) -> void;
            auto setSize(const Vector2D &size) -> void;

            auto contains(const Point2D &point) const -> bool;
            auto contains(const Rectangle2D &rect) const -> bool;
            auto intersects(const Rectangle2D &rect) const -> bool;
            auto intersects(const Circle2D &circle) const -> bool;
            auto getIntersection(const Rectangle2D &rect) const -> Rectangle2D;
            auto move(double dx, double dy) -> void;
            auto area(void) const -> double;

        private:
            Point2D _origin;
            Vector2D _size;
    };

    auto operator<<(std::ostream &os, const Rectangle2D &rect) -> std::ostream &;
}
