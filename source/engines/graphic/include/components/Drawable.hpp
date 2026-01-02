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
             * @brief Copy constructor
             *
             * @param other The other Drawable to copy from
             */
            Drawable(const Drawable &other) = default;

            /**
             * @brief Construct a new Drawable object
             *
             * @param other The other Drawable to move from
             */
            Drawable(Drawable &&other) noexcept;

            /**
             * @brief Construct a new Drawable object
             *
             * @param other The other Drawable to copy from
             */
            ~Drawable() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The other Drawable to copy from
             * @return Reference to this Drawable
             */
            auto operator=(const Drawable &other) -> Drawable &;

            /**
             * @brief Move assignment operator
             *
             * @param other The other Drawable to move from
             * @return Reference to this Drawable
             */
            auto operator=(Drawable &&other) noexcept -> Drawable &;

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
             * @brief Set the X object
             *
             * @param x The new x position of the drawable
             */
            auto setX(float x) -> void;

            /**
             * @brief Set the Y object
             *
             * @param y The new y position of the drawable
             */
            auto setY(float y) -> void;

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

            /**
             * @brief Set the X object
             *
             * @param x The new x position of the drawable
             */
            auto setX(float x) -> void;

            /**
             * @brief Set the Y object
             *
             * @param y The new y position of the drawable
             */
            auto setY(float y) -> void;

            /**
             * @brief Set the Looking Right object
             *
             * @param flippedX Whether the drawable is looking right or not
             */
            auto setFlippedX(bool flippedX) -> void;

            /**
             * @brief Set the Looking Up object
             *
             * @param flippedY Whether the drawable is looking up or not
             */
            auto setFlippedY(bool flippedY) -> void;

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

            /**
             * @brief Whether the drawable is looking right or not
             */
            bool _flippedX = false;

            /**
             * @brief Whether the drawable is looking up or not
             */
            bool _flippedY = false;
    };
}
