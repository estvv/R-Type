/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ColorRGBA
*/

#pragma once

#define COLOR_MAX 255

#include <ostream>

namespace engine::math
{
    class ColorRGBA
    {
        public:
            /**
             * @brief Construct a new Color R G B A object
             *
             * @param r red value
             * @param g green value
             * @param b blue value
             * @param a alpha value
             */
            ColorRGBA(float r, float g, float b, float a);

            /**
             * @brief Construct a new Color R G B A object by copy
             *
             * @param other other ColorRGBA
             */
            ColorRGBA(const ColorRGBA &other);

            /**
             * @brief Construct a new Color R G B A object by move
             *
             * @param other other ColorRGBA
             */
            ColorRGBA(ColorRGBA &&other);

            /**
             * @brief Destroy the Color R G B A object
             */
            ~ColorRGBA() = default;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return reference to this ColorRGBA
             */
            auto operator=(const ColorRGBA &other) -> ColorRGBA &;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return reference to this ColorRGBA
             */
            auto operator=(ColorRGBA &&other) -> ColorRGBA &;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return true if equal
             * @return false if not equal
             */
            auto operator==(const ColorRGBA &other) const -> bool;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return true if not equal
             * @return false if equal
             */
            auto operator!=(const ColorRGBA &other) const -> bool;

            /**
             * @brief Operator overloads
             *
             * @param value value to add
             * @return result of addition
             */
            auto operator+(float value) -> ColorRGBA;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return result of addition
             */
            auto operator+(const ColorRGBA &other) const -> ColorRGBA;

            /**
             * @brief Operator overloads
             *
             * @param value value to add
             * @return reference to this ColorRGBA
             */
            auto operator+=(float value) -> ColorRGBA &;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return reference to this ColorRGBA
             */
            auto operator+=(const ColorRGBA &other) -> ColorRGBA &;

            /**
             * @brief Operator overloads
             *
             * @param value value to subtract
             * @return result of subtraction
             */
            auto operator-(float value) -> ColorRGBA;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return result of subtraction
             */
            auto operator-(const ColorRGBA &other) const -> ColorRGBA;

            /**
             * @brief Operator overloads
             *
             * @param value value to subtract
             * @return reference to this ColorRGBA
             */
            auto operator-=(float value) -> ColorRGBA &;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return reference to this ColorRGBA
             */
            auto operator-=(const ColorRGBA &other) -> ColorRGBA &;

            /**
             * @brief Operator overloads
             *
             * @param coeff value to multiply
             * @return result of multiplication
             */
            auto operator*(float coeff) const -> ColorRGBA;

            /**
             * @brief Operator overloads
             *
             * @param coeff value to multiply
             * @return reference to this ColorRGBA
             */
            auto operator*=(float coeff) -> ColorRGBA &;

            /**
             * @brief Operator overloads
             *
             * @param coeff value to divide
             * @return result of division
             */
            auto operator/(float coeff) const -> ColorRGBA;

            /**
             * @brief Operator overloads
             *
             * @param coeff value to divide
             * @return reference to this ColorRGBA
             */
            auto operator/=(float coeff) -> ColorRGBA &;

            /**
             * @brief Get the red value
             *
             * @return red value
             */
            [[nodiscard]] auto getR(void) const -> float;

            /**
             * @brief Get the green value
             *
             * @return green value
             */
            [[nodiscard]] auto getG(void) const -> float;

            /**
             * @brief Get the blue value
             *
             * @return blue value
             */
            [[nodiscard]] auto getB(void) const -> float;

            /**
             * @brief Get the alpha value
             *
             * @return alpha value
             */
            [[nodiscard]] auto getA(void) const -> float;

            /**
             * @brief Set the red value
             *
             * @param r red value
             */
            auto setR(float r) -> void;

            /**
             * @brief Set the green value
             *
             * @param g green value
             */
            auto setG(float g) -> void;

            /**
             * @brief Set the blue value
             *
             * @param b blue value
             */
            auto setB(float b) -> void;

            /**
             * @brief Set the alpha value
             *
             * @param a alpha value
             */
            auto setA(float a) -> void;

            /**
             * @brief Linearly interpolate between two colors
             *
             * @param start starting color
             * @param end ending color
             * @param t interpolation factor (0.0 to 1.0)
             * @return interpolated ColorRGBA
             */
            static auto lerp(const ColorRGBA &start, const ColorRGBA &end, float t) -> ColorRGBA;

        private:
            /**
             * @brief Red value
             */
            float _r;

            /**
             * @brief Green value
             */
            float _g;

            /**
             * @brief Blue value
             */
            float _b;

            /**
             * @brief Alpha value
             */
            float _a;
    };

    /**
     * @brief Overload of the stream insertion operator for ColorRGBA
     *
     * @param os output stream
     * @param color ColorRGBA to output
     * @return reference to the output stream
     */
    auto operator<<(std::ostream &os, const ColorRGBA &color) -> std::ostream &;

    /**
     * @brief Predefined White color
     */
    static const ColorRGBA DEFAULT_WHITE = ColorRGBA(COLOR_MAX, COLOR_MAX, COLOR_MAX, COLOR_MAX);

    /**
     * @brief Predefined Black color
     */
    static const ColorRGBA DEFAULT_BLACK = ColorRGBA(0, 0, 0, COLOR_MAX);

    /**
     * @brief Predefined Red color
     */
    static const ColorRGBA DEFAULT_RED = ColorRGBA(COLOR_MAX, 0, 0, COLOR_MAX);

    /**
     * @brief Predefined Green color
     */
    static const ColorRGBA DEFAULT_GREEN = ColorRGBA(0, COLOR_MAX, 0, COLOR_MAX);

    /**
     * @brief Predefined Blue color
     */
    static const ColorRGBA DEFAULT_BLUE = ColorRGBA(0, 0, COLOR_MAX, COLOR_MAX);

    /**
     * @brief Predefined Transparent color
     */
    static const ColorRGBA DEFAULT_TRANSPARENT = ColorRGBA(0, 0, 0, 0);

    /**
     * @brief Predefined Yellow color
     */
    static const ColorRGBA DEFAULT_YELLOW = ColorRGBA(COLOR_MAX, COLOR_MAX, 0, COLOR_MAX);

    /**
     * @brief Predefined Cyan color
     */
    static const ColorRGBA DEFAULT_CYAN = ColorRGBA(0, COLOR_MAX, COLOR_MAX, COLOR_MAX);

    /**
     * @brief Predefined Magenta color
     */
    static const ColorRGBA DEFAULT_MAGENTA = ColorRGBA(COLOR_MAX, 0, COLOR_MAX, COLOR_MAX);

    /**
     * @brief Predefined Gray color
     */
    static const ColorRGBA DEFAULT_GRAY = ColorRGBA(128, 128, 128, COLOR_MAX);
}
