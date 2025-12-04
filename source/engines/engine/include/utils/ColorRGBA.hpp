/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ColorRGBA
*/

#pragma once

#define COLOR_MAX 255

namespace engine::utils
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
             * @brief Destroy the Color R G B A object
             */
            ~ColorRGBA() = default;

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
             * @param other other ColorRGBA
             * @return result of addition
             */
            auto operator+(const ColorRGBA &other) const -> ColorRGBA;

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
             * @param coeff value to multiply
             * @return result of multiplication
             */
            auto operator*(float coeff) const -> ColorRGBA;

            /**
             * @brief Operator overloads
             *
             * @param coeff value to divide
             * @return result of division
             */
            auto operator/(float coeff) const -> ColorRGBA;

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
}
