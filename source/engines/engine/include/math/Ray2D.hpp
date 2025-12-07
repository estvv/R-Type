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
            /**
             * @brief Construct a new Ray2D object
             */
            Ray2D(void);

            /**
             * @brief Construct a new Ray2D object
             *
             * @param origin The origin point of the ray
             * @param direction The direction vector of the ray
             */
            Ray2D(const Point2D &origin, const Vector2D &direction);

            /**
             * @brief Construct a new Ray2D object (copy constructor)
             *
             * @param ray The ray to copy
             */
            Ray2D(const Ray2D &ray) = default;

            /**
             * @brief Construct a new Ray2D object (move constructor)
             *
             * @param ray The ray to move
             */
            Ray2D(Ray2D &&ray) noexcept;

            /**
             * @brief Destroy the Ray2D object
             */
            ~Ray2D() = default;

            /**
             * @brief Assign a Ray2D object (copy assignment)
             *
             * @param ray The ray to copy
             * @return Reference to the assigned Ray2D object
             */
            auto operator=(const Ray2D &ray) -> Ray2D &;

            /**
             * @brief Assign a Ray2D object (move assignment)
             *
             * @param ray The ray to move
             * @return Reference to the assigned Ray2D object
             */
            auto operator=(Ray2D &&ray) noexcept -> Ray2D &;

            /**
             * @brief Equality operator
             *
             * @param ray The ray to compare
             * @return true if the rays are equal, false otherwise
             */
            auto operator==(const Ray2D &ray) const -> bool;

            /**
             * @brief Inequality operator
             *
             * @param ray The ray to compare
             * @return true if the rays are not equal, false otherwise
             */
            auto operator!=(const Ray2D &ray) const -> bool;

            /**
             * @brief Get the origin point of the ray
             *
             * @return The origin point of the ray
             */
            auto getOrigin(void) const -> Point2D;

            /**
             * @brief Get the direction vector of the ray
             *
             * @return The direction vector of the ray
             */
            auto getDirection(void) const -> Vector2D;

            /**
             * @brief Set the origin point of the ray
             *
             * @param origin The new origin point
             */
            auto setOrigin(const Point2D &origin) -> void;

            /**
             * @brief Set the direction vector of the ray
             *
             * @param direction The new direction vector
             */
            auto setDirection(const Vector2D &direction) -> void;

            /**
             * @brief Get a point at a given distance along the ray
             *
             * @param t The distance along the ray
             * @return The point at the given distance
             */
            auto pointAt(double t) const -> Point2D;

        private:
            /**
             * @brief The origin point of the ray
             */
            Point2D _origin;

            /**
             * @brief The direction vector of the ray
             */
            Vector2D _direction;
    };

    /**
     * @brief Stream insertion operator for Ray2D
     *
     * @param os The output stream
     * @param ray The ray to insert into the stream
     * @return Reference to the output stream
     */
    auto operator<<(std::ostream &os, const Ray2D &ray) -> std::ostream &;
};
