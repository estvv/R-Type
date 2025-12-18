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
    template <typename T>
    class Point2D
    {
        public:
            /**
             * @brief Construct a new Point2D object
             */
            Point2D(void);

            /**
             * @brief Construct a new Point2D object
             *
             * @param x The x coordinate of the point
             * @param y The y coordinate of the point
             */
            Point2D(T x, T y);

            /**
             * @brief Construct a new Point2D object (copy constructor)
             *
             * @param point The point to copy
             */
            Point2D(const Point2D &point) = default;

            /**
             * @brief Construct a new Point2D object (move constructor)
             *
             * @param point The point to move
             */
            Point2D(Point2D &&point) noexcept;

            /**
             * @brief Destroy the Point2D object
             */
            ~Point2D() = default;

            /**
             * @brief Assign a Point2D object (copy assignment)
             *
             * @param point The point to copy
             * @return Reference to the assigned Point2D object
             */
            auto operator=(const Point2D &point) -> Point2D &;

            /**
             * @brief Assign a Point2D object (move assignment)
             *
             * @param point The point to move
             * @return Reference to the assigned Point2D object
             */
            auto operator=(Point2D &&point) noexcept -> Point2D &;

            /**
             * @brief Equality operator
             *
             * @param point The point to compare
             * @return true if the points are equal, false otherwise
             */
            auto operator==(const Point2D &point) const -> bool;

            /**
             * @brief Inequality operator
             *
             * @param point The point to compare
             * @return true if the points are not equal, false otherwise
             */
            auto operator!=(const Point2D &point) const -> bool;

            /**
             * @brief Addition operator with a vector
             *
             * @param vector The vector to add
             * @return A new Point2D object after addition
             */
            auto operator+(const Vector2D<T> &vector) const -> Point2D;

            /**
             * @brief Addition assignment operator with a vector
             *
             * @param vector The vector to add
             * @return Reference to the modified Point2D object
             */
            auto operator+=(const Vector2D<T> &vector) -> Point2D &;

            /**
             * @brief Subtraction operator with a vector
             *
             * @param vector The vector to subtract
             * @return A new Point2D object after subtraction
             */
            auto operator-(const Vector2D<T> &vector) const -> Point2D;

            /**
             * @brief Subtraction assignment operator with a vector
             *
             * @param vector The vector to subtract
             * @return Reference to the modified Point2D object
             */
            auto operator-=(const Vector2D<T> &vector) -> Point2D &;

            /**
             * @brief Get the x coordinate of the point
             *
             * @return The x coordinate of the point
             */
            auto getX(void) const -> T;

            /**
             * @brief Get the y coordinate of the point
             *
             * @return The y coordinate of the point
             */
            auto getY(void) const -> T;

            /**
             * @brief Set the x coordinate of the point
             *
             * @param x The new x coordinate
             */
            auto setX(T x) -> void;

            /**
             * @brief Set the y coordinate of the point
             *
             * @param y The new y coordinate
             */
            auto setY(T y) -> void;

            /**
             * @brief Calculate the distance between this point and another point
             *
             * @param point The other point
             * @return The distance between the two points
             */
            auto distance(const Point2D &point) const -> float;

            /**
             * @brief Calculate the squared distance between this point and another point
             *
             * @param point The other point
             * @return The squared distance between the two points
             */
            auto distanceSquared(const Point2D &point) const -> T;

            /**
             * @brief Move the point by a given offset
             *
             * @param dx The offset in the x direction
             * @param dy The offset in the y direction
             */
            auto move(T dx, T dy) -> void;

        private:
            /**
             * @brief The x coordinate of the point
             */
            T _x;

            /**
             * @brief The y coordinate of the point
             */
            T _y;
    };

    /**
     * @brief Stream insertion operator for Point2D
     *
     * @param os The output stream
     * @param point The point to insert into the stream
     * @return Reference to the output stream
     */
    template <typename T>
    auto operator<<(std::ostream &os, const Point2D<T> &point) -> std::ostream &;
}

#include "math/Point2D.tpp"
