/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Vector2D
*/

#pragma once

#include <cmath>
#include <ostream>

namespace engine::math
{
    class Vector2D
    {
        public:
            Vector2D(void);
            Vector2D(double x, double y);
            Vector2D(const Vector2D &vector);
            Vector2D(Vector2D &&vector);

            ~Vector2D() = default;

            auto operator=(const Vector2D &vector) -> Vector2D &;
            auto operator=(Vector2D &&vector) -> Vector2D &;

            auto operator==(const Vector2D &vector) const -> bool;
            auto operator!=(const Vector2D &vector) const -> bool;


            auto operator+(double value) const -> Vector2D;
            auto operator+(const Vector2D &vector) const -> Vector2D;
            auto operator+=(double value) -> Vector2D &;
            auto operator+=(const Vector2D &vector) -> Vector2D &;

            auto operator-(void) const -> Vector2D;
            auto operator-(double value) const -> Vector2D;
            auto operator-(const Vector2D &vector) const -> Vector2D;
            auto operator-=(double value) -> Vector2D &;
            auto operator-=(const Vector2D &vector) -> Vector2D &;

            auto operator*(double value) const -> Vector2D;
            auto operator*(const Vector2D &vector) const -> Vector2D;
            auto operator*=(double value) -> Vector2D &;
            auto operator*=(const Vector2D &vector) -> Vector2D &;

            auto operator/(double value) const -> Vector2D;
            auto operator/(const Vector2D &value) const -> Vector2D;
            auto operator/=(double value) -> Vector2D &;
            auto operator/=(const Vector2D &value) -> Vector2D &;

            auto setX(double x) -> void;
            auto setY(double y) -> void;

            auto getX(void) const -> double;
            auto getY(void) const -> double;

            auto dot(const Vector2D &vector) const -> double;
            auto normalized(void) const -> Vector2D;
            auto length(void) const -> double;
            auto lengthSquared(void) const -> double;
            auto distance(const Vector2D &vector) const -> double;
            auto distanceSquared(const Vector2D &vector) const -> double;
            auto rotate(double angle) -> void;
            auto rotated(double angle) const -> Vector2D;
            auto angle(void) const -> double;
            auto cross(const Vector2D &vector) const -> double;

        private:
            double _x;
            double _y;
    };

    auto operator<<(std::ostream &os, const Vector2D &vector) -> std::ostream &;
}
