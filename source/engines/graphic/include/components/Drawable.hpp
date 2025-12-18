/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drawable
*/

#pragma once

#include <memory>
#include <string>
#include "math/Point2D.hpp"

namespace graphic::components
{
    class Drawable
    {
        public:
            /**
             * @brief Construct a new Drawable object
             *
             * @param key The key to the texture of the drawable
             * @param x The x position of the drawable
             * @param y The y position of the drawable
             * @param w The width of the drawable
             * @param h The height of the drawable
             */
            Drawable(const std::string &key, float x, float y, float w, float h);

            /**
             * @brief Construct a new Drawable object
             *
             * @param other The other Drawable to copy from
             */
            ~Drawable() = default;

            /**
             * @brief Copy constructor
             *
             * @param other The other Drawable to copy from
             */
            Drawable(const Drawable &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The other Drawable to move from
             */
            Drawable(Drawable &&other) noexcept;

            /**
             * @brief Copy assignment operator
             *
             * @param other The other Drawable to copy from
             * @return Drawable& Reference to this Drawable
             */
            auto operator=(const Drawable &other) -> Drawable &;

            /**
             * @brief Move assignment operator
             *
             * @param other The other Drawable to move from
             * @return Drawable& Reference to this Drawable
             */
            auto operator=(Drawable &&other) noexcept -> Drawable &;

            /**
             * @brief Equality operator
             *
             * @param other The other Drawable to compare with
             * @return true If the Drawables are equal
             * @return false If the Drawables are not equal
             */
            auto operator==(const Drawable &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other The other Drawable to compare with
             * @return true If the Drawables are not equal
             * @return false If the Drawables are equal
             */
            auto operator!=(const Drawable &other) const noexcept -> bool;

            /**
             * @brief Get the Texture object
             *
             * @return The texture of the drawable
             */
            auto getKey(void) const -> std::string;

            /**
             * @brief Get the Width object
             *
             * @return float The width of the drawable
             */
            auto getWidth(void) const -> float;

            /**
             * @brief Get the Height object
             *
             * @return float The height of the drawable
             */
            auto getHeight(void) const -> float;

            /**
             * @brief Get the X object
             *
             * @return float The x position of the drawable
             */
            auto getX(void) const -> float;

            /**
             * @brief Get the Y object
             *
             * @return float The y position of the drawable
             */
            auto getY(void) const -> float;

            /**
             * @brief Set the Texture object
             *
             * @param texture The new texture of the drawable
             */
            auto setKey(const std::string &key) -> void = delete;

            /**
             * @brief Set the Width object
             *
             * @param width The new width of the drawable
             */
            auto setWidth(float width) -> void = delete;

            /**
             * @brief Set the Height object
             *
             * @param height The new height of the drawable
             */
            auto setHeight(float height) -> void = delete;

        private:
            /**
             * @brief The key to the texture of the drawable
             */
            std::string _key;

            /**
             * @brief The position of the drawable
             */
            engine::math::Point2D<float> _position;

            /**
             * @brief The width of the drawable
             */
            float _width;

            /**
             * @brief The height of the drawable
             */
            float _height;
    };
}
