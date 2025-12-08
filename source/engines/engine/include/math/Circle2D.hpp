/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Circle2D
*/

#pragma once

#include <cmath>
#include <ostream>
#include "math/Math.hpp"
#include "math/Point2D.hpp"
#include "math/Rectangle2D.hpp"
#include "math/Vector2D.hpp"

namespace engine::math
{
    /**
     * @brief Class representing a 2D circle
     */
    class Vector2D;

    /**
     * @brief Class representing a 2D point
     */
    class Point2D;

    /**
     * @brief Class representing a 2D rectangle
     */
    class Rectangle2D;

    class Circle2D
    {
        public:
            /**
             * @brief Construct a new Circle2D object
             */
            Circle2D(void);

            /**
             * @brief Construct a new Circle2D object
             *
             * @param origin The origin point of the circle
             * @param radius The radius of the circle
             */
            Circle2D(const Point2D &origin, double radius);

            /**
             * @brief Construct a new Circle2D object
             *
             * @param x The x coordinate of the circle's origin
             * @param y The y coordinate of the circle's origin
             * @param radius The radius of the circle
             */
            Circle2D(double x, double y, double radius);

            /**
             * @brief Construct a new Circle2D object (copy constructor)
             *
             * @param circle The circle to copy
             */
            Circle2D(const Circle2D &circle) = default;

            /**
             * @brief Construct a new Circle2D object (move constructor)
             *
             * @param circle The circle to move
             */
            Circle2D(Circle2D &&circle) noexcept;

            /**
             * @brief Destroy the Circle2D object
             */
            ~Circle2D() = default;

            /**
             * @brief Assign a Circle2D object (copy assignment)
             *
             * @param circle The circle to copy
             * @return Reference to the assigned Circle2D object
             */
            auto operator=(const Circle2D &circle) -> Circle2D &;

            /**
             * @brief Assign a Circle2D object (move assignment)
             *
             * @param circle The circle to move
             * @return Reference to the assigned Circle2D object
             */
            auto operator=(Circle2D &&circle) noexcept -> Circle2D &;

            /**
             * @brief Equality comparison operator
             *
             * @param circle The circle to compare
             * @return true if the circles are equal, false otherwise
             */
            auto operator==(const Circle2D &circle) const -> bool;

            /**
             * @brief Inequality comparison operator
             *
             * @param circle The circle to compare
             * @return true if the circles are not equal, false otherwise
             */
            auto operator!=(const Circle2D &circle) const -> bool;

            /**
             * @brief Addition operator with a vector
             *
             * @param vector The vector to add
             * @return A new Circle2D object after addition
             */
            auto operator+(const Vector2D &vector) const -> Circle2D;

            /**
             * @brief Addition operator with a scalar (deleted)
             *
             * @param value The scalar value to add
             * @return A new Circle2D object after addition
             */
            auto operator+(double value) const -> Circle2D = delete;

            /**
             * @brief Addition assignment operator with a vector
             *
             * @param vector The vector to add
             * @return Reference to the modified Circle2D object
             */
            auto operator+=(const Vector2D &vector) -> Circle2D &;

            /**
             * @brief Subtraction operator with a vector
             *
             * @param vector The vector to subtract
             * @return A new Circle2D object after subtraction
             */
            auto operator-(const Vector2D &vector) const -> Circle2D;

            /**
             * @brief Subtraction operator with a scalar (deleted)
             *
             * @param value The scalar value to subtract
             * @return A new Circle2D object after subtraction
             */
            auto operator-(double value) const -> Circle2D = delete;

            /**
             * @brief Subtraction assignment operator with a vector
             *
             * @param vector The vector to subtract
             * @return Reference to the modified Circle2D object
             */
            auto operator-=(const Vector2D &vector) -> Circle2D &;

            /**
             * @brief Multiplication operator with a scalar
             *
             * @param scale The scalar value to multiply
             * @return A new Circle2D object after multiplication
             */
            auto operator*(double scale) const -> Circle2D;

            /**
             * @brief Multiplication assignment operator with a scalar
             *
             * @param scale The scalar value to multiply
             * @return Reference to the modified Circle2D object
             */
            auto operator*=(double scale) -> Circle2D &;

            /**
             * @brief Division operator with a scalar
             *
             * @param scale The scalar value to divide
             * @return A new Circle2D object after division
             */
            auto operator/(double scale) const -> Circle2D;

            /**
             * @brief Division assignment operator with a scalar
             *
             * @param scale The scalar value to divide
             * @return Reference to the modified Circle2D object
             */
            auto operator/=(double scale) -> Circle2D &;

            /**
             * @brief Get the origin point of the circle
             *
             * @return The origin point of the circle
             */
            auto getOrigin(void) const -> Point2D;

            /**
             * @brief Get the radius of the circle
             *
             * @return The radius of the circle
             */
            auto getRadius(void) const -> double;

            /**
             * @brief Get the bounding box of the circle
             *
             * @return The bounding box as a Rectangle2D object
             */
            auto getBoundingBox(void) const -> Rectangle2D;

            /**
             * @brief Set the origin point of the circle
             *
             * @param origin The new origin point
             */
            auto setOrigin(const Point2D &origin) -> void;

            /**
             * @brief Set the radius of the circle
             *
             * @param radius The new radius
             */
            auto setRadius(double radius) -> void;

            /**
             * @brief Check if the circle contains a point
             *
             * @param point The point to check
             * @return true if the circle contains the point, false otherwise
             */
            auto contains(const Point2D &point) const -> bool;

            /**
             * @brief Check if the circle contains another circle
             *
             * @param circle The circle to check
             * @return true if the circle contains the other circle, false otherwise
             */
            auto intersects(const Circle2D &circle) const -> bool;

            /**
             * @brief Check if the circle intersects with a rectangle
             *
             * @param rect The rectangle to check
             * @return true if the circle intersects with the rectangle, false otherwise
             */
            auto intersects(const Rectangle2D &rect) const -> bool;

            /**
             * @brief Move the circle by a given offset
             *
             * @param dx The offset in the x direction
             * @param dy The offset in the y direction
             */
            auto move(double dx, double dy) -> void;

            /**
             * @brief Get the diameter of the circle
             *
             * @return The diameter of the circle
             */
            auto diameter(void) const -> double;

            /**
             * @brief Get the area of the circle
             *
             * @return The area of the circle
             */
            auto area(void) const -> double;

        private:
            /**
             * @brief The origin point of the circle
             */
            Point2D _origin;

            /**
             * @brief The radius of the circle
             */
            double _radius;
    };

    /**
     * @brief Stream insertion operator for Circle2D
     *
     * @param os The output stream
     * @param circle The circle to insert into the stream
     * @return Reference to the output stream
     */
    auto operator<<(std::ostream &os, const Circle2D &circle) -> std::ostream &;
}
