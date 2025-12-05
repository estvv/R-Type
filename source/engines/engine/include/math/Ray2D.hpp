/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Ray2D
*/

#pragma once

#include <iostream>
#include "math/Point2D.hpp"

namespace engine::math
{
    class Ray2D
    {
        public:
            Ray2D(void);
            Ray2D(const Point2D &origin, const Vector2D &direction);
            Ray2D(const Ray2D &ray);
            Ray2D(Ray2D &&ray);

            ~Ray2D() = default;

            auto operator=(const Ray2D &ray) -> Ray2D &;
            auto operator=(Ray2D &&ray) -> Ray2D &;

            auto operator==(const Ray2D &ray) const -> bool;
            auto operator!=(const Ray2D &ray) const -> bool;

            auto getOrigin(void) const -> Point2D;
            auto getDirection(void) const -> Vector2D;

            auto setOrigin(const Point2D &origin) -> void;
            auto setDirection(const Vector2D &direction) -> void;

            auto pointAt(double t) const -> Point2D;

        private:
            Point2D _origin;
            Vector2D _direction;
    };

    std::ostream &operator<<(std::ostream &os, const Ray2D &ray);
};
