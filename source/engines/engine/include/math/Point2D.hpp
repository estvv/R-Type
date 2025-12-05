/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Point2D
*/

#pragma once

#include <cmath>
#include <ostream>
#include "math/Vector2D.hpp"

namespace engine::math
{
    class Point2D
    {
        public:
            Point2D(void);
            Point2D(double x, double y);
            Point2D(const Point2D &point);
            Point2D(Point2D &&point);

            ~Point2D() = default;

            auto operator=(const Point2D &point) -> Point2D &;
            auto operator=(Point2D &&point) -> Point2D &;

            auto operator==(const Point2D &point) const -> bool;
            auto operator!=(const Point2D &point) const -> bool;

            auto operator+(const Vector2D &vector) const -> Point2D;
            auto operator+=(const Vector2D &vector) -> Point2D &;

            auto operator-(const Vector2D &vector) const -> Point2D;
            auto operator-=(const Vector2D &vector) -> Point2D &;

            auto setX(double x) -> void;
            auto setY(double y) -> void;

            auto getX(void) const -> double;
            auto getY(void) const -> double;

            auto distance(const Point2D &point) const -> double;
            auto distanceSquared(const Point2D &point) const -> double;

            auto move(double dx, double dy) -> void;

        private:
            double _x;
            double _y;
    };

    auto operator<<(std::ostream &os, const Point2D &point) -> std::ostream &;
}
