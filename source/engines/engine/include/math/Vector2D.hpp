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
            /**
             * @brief Construct a new Vector2D object
             */
            Vector2D(void);

            /**
             * @brief Construct a new Vector2D object
             *
             * @param x The x component of the vector
             * @param y The y component of the vector
             */
            Vector2D(double x, double y);

            /**
             * @brief Construct a new Vector2D object (copy constructor)
             *
             * @param vector The vector to copy
             */
            Vector2D(const Vector2D &vector) = default;

            /**
             * @brief Construct a new Vector2D object (move constructor)
             *
             * @param vector The vector to move
             */
            Vector2D(Vector2D &&vector) noexcept;

            /**
             * @brief Destroy the Vector2D object
             */
            ~Vector2D() = default;

            /**
             * @brief Assign a Vector2D object (copy assignment)
             *
             * @param vector The vector to copy
             * @return Reference to the assigned Vector2D object
             */
            auto operator=(const Vector2D &vector) -> Vector2D &;

            /**
             * @brief Assign a Vector2D object (move assignment)
             *
             * @param vector The vector to move
             * @return Reference to the assigned Vector2D object
             */
            auto operator=(Vector2D &&vector) noexcept -> Vector2D &;

            /**
             * @brief Equality comparison operator
             *
             * @param vector The vector to compare
             * @return true if the vectors are equal, false otherwise
             */
            auto operator==(const Vector2D &vector) const -> bool;

            /**
             * @brief Inequality comparison operator
             *
             * @param vector The vector to compare
             * @return true if the vectors are not equal, false otherwise
             */
            auto operator!=(const Vector2D &vector) const -> bool;

            /**
             * @brief Addition operator with a scalar or vector
             *
             * @param value The scalar value to add
             * @param vector The vector to add
             * @return A new Vector2D object after addition
             */
            auto operator+(double value) const -> Vector2D;

            /**
             * @brief Addition operator with a vector
             *
             * @param vector The vector to add
             * @return A new Vector2D object after addition
             */
            auto operator+(const Vector2D &vector) const -> Vector2D;

            /**
             * @brief Addition assignment operator with a scalar or vector
             *
             * @param value The scalar value to add
             * @param vector The vector to add
             * @return Reference to the modified Vector2D object
             */
            auto operator+=(double value) -> Vector2D &;

            /**
             * @brief Addition assignment operator with a vector
             *
             * @param vector The vector to add
             * @return Reference to the modified Vector2D object
             */
            auto operator+=(const Vector2D &vector) -> Vector2D &;

            /**
             * @brief Subtraction operator with a scalar or vector
             *
             * @param value The scalar value to subtract
             * @param vector The vector to subtract
             * @return A new Vector2D object after subtraction
             */
            auto operator-(void) const -> Vector2D;

            /**
             * @brief Subtraction operator with a scalar
             *
             * @param value The scalar value to subtract
             * @return A new Vector2D object after subtraction
             */
            auto operator-(double value) const -> Vector2D;

            /**
             * @brief Subtraction operator with a vector
             *
             * @param vector The vector to subtract
             * @return A new Vector2D object after subtraction
             */
            auto operator-(const Vector2D &vector) const -> Vector2D;

            /**
             * @brief Subtraction assignment operator with a scalar
             *
             * @param value The scalar value to subtract
             * @return Reference to the modified Vector2D object
             */
            auto operator-=(double value) -> Vector2D &;

            /**
             * @brief Subtraction assignment operator with a vector
             *
             * @param vector The vector to subtract
             * @return Reference to the modified Vector2D object
             */
            auto operator-=(const Vector2D &vector) -> Vector2D &;

            /**
             * @brief Multiplication operator with a scalar or vector
             *
             * @param value The scalar value to multiply
             * @param vector The vector to multiply
             * @return A new Vector2D object after multiplication
             */
            auto operator*(double value) const -> Vector2D;

            /**
             * @brief Multiplication operator with a vector
             *
             * @param vector The vector to multiply
             * @return A new Vector2D object after multiplication
             */
            auto operator*(const Vector2D &vector) const -> Vector2D;

            /**
             * @brief Multiplication assignment operator with a scalar or vector
             *
             * @param value The scalar value to multiply
             * @param vector The vector to multiply
             * @return Reference to the modified Vector2D object
             */
            auto operator*=(double value) -> Vector2D &;

            /**
             * @brief Multiplication assignment operator with a vector
             *
             * @param vector The vector to multiply
             * @return Reference to the modified Vector2D object
             */
            auto operator*=(const Vector2D &vector) -> Vector2D &;

            /**
             * @brief Division operator with a scalar or vector
             *
             * @param value The scalar value to divide
             * @param vector The vector to divide
             * @return A new Vector2D object after division
             */
            auto operator/(double value) const -> Vector2D;

            /**
             * @brief Division operator with a vector
             *
             * @param vector The vector to divide
             * @return A new Vector2D object after division
             */
            auto operator/(const Vector2D &vector) const -> Vector2D;

            /**
             * @brief Division assignment operator with a scalar or vector
             *
             * @param value The scalar value to divide
             * @param vector The vector to divide
             * @return Reference to the modified Vector2D object
             */
            auto operator/=(double value) -> Vector2D &;

            /**
             * @brief Division assignment operator with a vector
             *
             * @param vector The vector to divide
             * @return Reference to the modified Vector2D object
             */
            auto operator/=(const Vector2D &vector) -> Vector2D &;

            /**
             * @brief Set the x component of the vector
             *
             * @param x The new x component
             */
            auto setX(double x) -> void;

            /**
             * @brief Set the y component of the vector
             *
             * @param y The new y component
             */
            auto setY(double y) -> void;

            /**
             * @brief Get the x component of the vector
             *
             * @return The x component of the vector
             */
            auto getX(void) const -> double;

            /**
             * @brief Get the y component of the vector
             *
             * @return The y component of the vector
             */
            auto getY(void) const -> double;

            /**
             * @brief Calculate the dot product with another vector
             *
             * @param vector The other vector
             * @return The dot product result
             */
            auto dot(const Vector2D &vector) const -> double;

            /**
             * @brief Normalize the vector
             */
            auto normalized(void) const -> Vector2D;

            /**
             * @brief Get the length (magnitude) of the vector
             *
             * @return The length of the vector
             */
            auto length(void) const -> double;

            /**
             * @brief Get the squared length of the vector
             *
             * @return The squared length of the vector
             */
            auto lengthSquared(void) const -> double;

            /**
             * @brief Calculate the distance to another vector
             *
             * @param vector The other vector
             * @return The distance to the other vector
             */
            auto distance(const Vector2D &vector) const -> double;

            /**
             * @brief Calculate the squared distance to another vector
             *
             * @param vector The other vector
             * @return The squared distance to the other vector
             */
            auto distanceSquared(const Vector2D &vector) const -> double;

            /**
             * @brief Rotate the vector by a given angle (in radians)
             *
             * @param angle The angle to rotate by (in radians)
             */
            auto rotate(double angle) -> void;

            /**
             * @brief Get a rotated copy of the vector by a given angle (in radians)
             *
             * @param angle The angle to rotate by (in radians)
             * @return A new Vector2D object that is the rotated version
             */
            auto rotated(double angle) const -> Vector2D;

            /**
             * @brief Get the angle of the vector in radians
             *
             * @return The angle of the vector in radians
             */
            auto angle(void) const -> double;

            /**
             * @brief Calculate the cross product with another vector
             *
             * @param vector The other vector
             * @return The cross product result
             */
            auto cross(const Vector2D &vector) const -> double;

        private:
            /**
             * @brief The x component of the vector
             */
            double _x;

            /**
             * @brief The y component of the vector
             */
            double _y;
    };

    /**
     * @brief Stream insertion operator for Vector2D
     *
     * @param os The output stream
     * @param vector The vector to insert into the stream
     * @return Reference to the output stream
     */
    auto operator<<(std::ostream &os, const Vector2D &vector) -> std::ostream &;
}
