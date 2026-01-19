/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Rectangle
*/

#pragma once

#include <cmath>
#include <ostream>
#include "math/Point2D.hpp"
#include "math/Vector2D.hpp"

namespace engine::math
{
    template <typename T>
    class Rectangle2D
    {
        public:
            /**
             * @brief Construct a new Rectangle2D object
             */
            Rectangle2D(void);

            /**
             * @brief Construct a new Rectangle2D object
             *
             * @param x The x coordinate of the rectangle's origin
             * @param y The y coordinate of the rectangle's origin
             * @param w The width of the rectangle
             * @param h The height of the rectangle
             */
            Rectangle2D(T x, T y, T w, T h);

            /**
             * @brief Construct a new Rectangle2D object
             *
             * @param origin The origin point of the rectangle
             * @param size The size vector of the rectangle
             */
            Rectangle2D(const Point2D<T> &origin, const Vector2D<T> &size);

            /**
             * @brief Construct a new Rectangle2D object (copy constructor)
             *
             * @param rect The rectangle to copy
             */
            Rectangle2D(const Rectangle2D &rect) = default;

            /**
             * @brief Construct a new Rectangle2D object (move constructor)
             *
             * @param rect The rectangle to move
             */
            Rectangle2D(Rectangle2D &&rect) noexcept;

            /**
             * @brief Destroy the Rectangle2D object
             */
            ~Rectangle2D() = default;

            /**
             * @brief Assign a Rectangle2D object (copy assignment)
             *
             * @param rect The rectangle to copy
             * @return Reference to the assigned Rectangle2D object
             */
            auto operator=(const Rectangle2D &rect) -> Rectangle2D &;

            /**
             * @brief Assign a Rectangle2D object (move assignment)
             *
             * @param rect The rectangle to move
             * @return Reference to the assigned Rectangle2D object
             */
            auto operator=(Rectangle2D &&rect) noexcept -> Rectangle2D &;

            /**
             * @brief Equality comparison operator
             *
             * @param rect The rectangle to compare
             * @return true if the rectangles are equal, false otherwise
             */
            auto operator==(const Rectangle2D &rect) const -> bool;

            /**
             * @brief Inequality comparison operator
             *
             * @param rect The rectangle to compare
             * @return true if the rectangles are not equal, false otherwise
             */
            auto operator!=(const Rectangle2D &rect) const -> bool;

            /**
             * @brief Addition operator with a vector
             *
             * @param v The vector to add
             * @return A new Rectangle2D object after addition
             */
            auto operator+(const Vector2D<T> &v) const -> Rectangle2D;

            /**
             * @brief Addition assignment operator with a vector
             *
             * @param v The vector to add
             * @return Reference to the modified Rectangle2D object
             */
            auto operator+=(const Vector2D<T> &v) -> Rectangle2D &;

            /**
             * @brief Subtraction operator with a vector
             *
             * @param v The vector to subtract
             * @return A new Rectangle2D object after subtraction
             */
            auto operator-(const Vector2D<T> &v) const -> Rectangle2D;

            /**
             * @brief Subtraction assignment operator with a vector
             *
             * @param v The vector to subtract
             * @return Reference to the modified Rectangle2D object
             */
            auto operator-=(const Vector2D<T> &v) -> Rectangle2D &;

            /**
             * @brief Multiplication operator with a scalar
             *
             * @param scale The scalar value to multiply
             * @return A new Rectangle2D object after multiplication
             */
            auto operator*(T scale) const -> Rectangle2D;

            /**
             * @brief Multiplication assignment operator with a scalar
             *
             * @param scale The scalar value to multiply
             * @return Reference to the modified Rectangle2D object
             */
            auto operator*=(T scale) -> Rectangle2D &;

            /**
             * @brief Division operator with a scalar
             *
             * @param scale The scalar value to divide
             * @return A new Rectangle2D object after division
             */
            auto getOrigin(void) const -> Point2D<T>;

            /**
             * @brief Get the size vector of the rectangle
             *
             * @return The size vector of the rectangle
             */
            auto getSize(void) const -> Vector2D<T>;

            /**
             * @brief Get the left edge x coordinate of the rectangle
             *
             * @return The left edge x coordinate
             */
            auto getLeft(void) const -> T;

            /**
             * @brief Get the right edge x coordinate of the rectangle
             *
             * @return The right edge x coordinate
             */
            auto getRight(void) const -> T;

            /**
             * @brief Get the top edge y coordinate of the rectangle
             *
             * @return The top edge y coordinate
             */
            auto getTop(void) const -> T;

            /**
             * @brief Get the bottom edge y coordinate of the rectangle
             *
             * @return The bottom edge y coordinate
             */
            auto getBottom(void) const -> T;

            /**
             * @brief Get the center point of the rectangle
             *
             * @return The center point of the rectangle
             */
            auto getCenter(void) const -> Point2D<T>;

            /**
             * @brief Set the origin point of the rectangle
             *
             * @param origin The new origin point
             */
            auto setOrigin(const Point2D<T> &origin) -> void;

            /**
             * @brief Set the size vector of the rectangle
             *
             * @param size The new size vector
             */
            auto setSize(const Vector2D<T> &size) -> void;

            /**
             * @brief Check if the rectangle contains a point
             *
             * @param point The point to check
             * @return true if the rectangle contains the point, false otherwise
             */
            auto contains(const Point2D<T> &point) const -> bool;

            /**
             * @brief Check if the rectangle contains another rectangle
             *
             * @param rect The rectangle to check
             * @return true if the rectangle contains the other rectangle, false otherwise
             */
            auto contains(const Rectangle2D<T> &rect) const -> bool;

            /**
             * @brief Check if the rectangle intersects with another rectangle
             *
             * @param rect The rectangle to check
             * @return true if the rectangles intersect, false otherwise
             */
            auto intersects(const Rectangle2D<T> &rect) const -> bool;

            /**
             * @brief Get the intersection rectangle between this and another rectangle
             *
             * @param rect The rectangle to intersect with
             * @return The intersection rectangle
             */
            auto getIntersection(const Rectangle2D<T> &rect) const -> Rectangle2D<T>;

            /**
             * @brief Move the rectangle by a given offset
             *
             * @param dx The offset in the x direction
             * @param dy The offset in the y direction
             */
            auto move(T dx, T dy) -> void;

            /**
             * @brief Get the area of the rectangle
             *
             * @return The area of the rectangle
             */
            auto area(void) const -> T;

        private:
            /**
             * @brief The origin point of the rectangle
             */
            Point2D<T> _origin;

            /**
             * @brief The size vector of the rectangle
             */
            Vector2D<T> _size;
    };

    /**
     * @brief Stream insertion operator for Rectangle2D
     *
     * @param os The output stream
     * @param rect The rectangle to insert into the stream
     * @return Reference to the output stream
     */
    template <typename T>
    auto operator<<(std::ostream &os, const Rectangle2D<T> &rect) -> std::ostream &;
}
