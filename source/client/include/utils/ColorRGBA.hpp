/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ColorRGBA
*/

#pragma once

namespace utils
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
            ColorRGBA operator+(const ColorRGBA &other) const;

            /**
             * @brief Operator overloads
             *
             * @param other other ColorRGBA
             * @return result of subtraction
             */
            ColorRGBA operator-(const ColorRGBA &other) const;

            /**
             * @brief Operator overloads
             *
             * @param coeff value to multiply
             * @return result of multiplication
             */
            ColorRGBA operator*(float coeff) const;

            /**
             * @brief Operator overloads
             *
             * @param coeff value to divide
             * @return result of division
             */
            ColorRGBA operator/(float coeff) const;

            /**
             * @brief Get the red value
             *
             * @return red value
             */
            auto getR(void) const -> float;

            /**
             * @brief Get the green value
             *
             * @return green value
             */
            auto getG(void) const -> float;

            /**
             * @brief Get the blue value
             *
             * @return blue value
             */
            auto getB(void) const -> float;

            /**
             * @brief Get the alpha value
             *
             * @return alpha value
             */
            auto getA(void) const -> float;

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
};
