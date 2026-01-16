/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Viewport
*/

#pragma once

#include "math/Vector2D.hpp"

namespace engine::components
{
    /**
     * @brief Represents Viewport
     */
    class Viewport
    {
        public:
            /**
             * @brief Construct a new Viewport component
             *
             * @param width Width Viewport
             * @param height Height Viewport
             */
            Viewport(float width, float height);

            /**
             * @brief Copy constructor
             *
             * @param other The Viewport component to copy from
             */
            Viewport(const Viewport &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Viewport component to move from
             */
            Viewport(Viewport &&other) noexcept;

            /**
             * @brief Destroy the Viewport component
             */
            ~Viewport() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The Viewport component to copy from
             * @return Reference to the assigned Viewport component
             */
            auto operator=(const Viewport &other) -> Viewport &;

            /**
             * @brief Move assignment operator
             *
             * @param other The Viewport component to move from
             * @return Reference to the assigned Viewport component
             */
            auto operator=(Viewport &&other) noexcept -> Viewport &;

            /**
             * @brief Get the speed
             *
             * @return The speed
             */
            auto getSize(void) const -> engine::math::Vector2D<float>;

            /**
             * @brief Get the width
             *
             * @return The width
             */
            auto getWidth(void) const -> float;

            /**
             * @brief Get the height
             *
             * @return The height
             */
            auto getHeight(void) const -> float;

            /**
             * @brief Set the Viewport
             *
             * @param size The new size
             */
            auto setSize(const engine::math::Vector2D<float> &size) -> void;

            /**
             * @brief Set the width
             *
             * @param width The new width
             */
            auto setWidth(float width) -> void;

            /**
             * @brief Set the height
             *
             * @param height The new height
             */
            auto setHeight(float height) -> void;

        private:
            /**
             * @brief size vector
             */
            engine::math::Vector2D<float> _size;
    };
}
