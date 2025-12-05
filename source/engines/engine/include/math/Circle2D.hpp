/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Circle2D
*/

#pragma once

#include <cmath>
#include <ostream>
#include "math/Point2D.hpp"
#include "math/Vector2D.hpp"
#include "math/Rectangle2D.hpp"
#include "math/Math.hpp"

namespace engine::math
{
    class Vector2D;
    class Point2D;
    class Rectangle2D;

    class Circle2D
    {
        public:
            Circle2D(void);
            Circle2D(const Point2D &origin, double radius);
            Circle2D(double x, double y, double radius);
            Circle2D(const Circle2D &circle);
            Circle2D(Circle2D &&circle);

            ~Circle2D() = default;

            auto operator=(const Circle2D &point) -> Circle2D &;
            auto operator=(Circle2D &&point) -> Circle2D &;

            auto operator==(const Circle2D &point) const -> bool;
            auto operator!=(const Circle2D &point) const -> bool;

            auto operator+(const Vector2D &vector) const -> Circle2D;
            auto operator+(double value) const -> Circle2D = delete;
            auto operator+=(const Vector2D &vector) -> Circle2D &;

            auto operator-(const Vector2D &vector) const -> Circle2D;
            auto operator-(double value) const -> Circle2D = delete;
            auto operator-=(const Vector2D &vector) -> Circle2D &;

            auto operator*(double scale) const -> Circle2D;
            auto operator*=(double scale) -> Circle2D &;

            auto operator/(double scale) const -> Circle2D;
            auto operator/=(double scale) -> Circle2D &;


            auto getOrigin(void) const -> Point2D;
            auto getRadius(void) const -> double;
            auto getBoundingBox(void) const -> Rectangle2D;

            auto setOrigin(const Point2D &origin) -> void;
            auto setRadius(double radius) -> void;

            auto contains(const Point2D &point) const -> bool;

            auto intersects(const Circle2D &circle) const -> bool;
            auto intersects(const Rectangle2D &rect) const -> bool;


            auto move(double dx, double dy) -> void;

            auto diameter(void) const -> double;
            auto area(void) const -> double;


        private:
            Point2D _origin;
            double _radius;
    };

    auto operator<<(std::ostream &os, const Circle2D &circle) -> std::ostream &;
}
