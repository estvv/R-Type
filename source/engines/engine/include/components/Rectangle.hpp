/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Rectangle
*/

#pragma once

#include "math/ColorRGBA.hpp"

namespace engine::components
{
    /**
     * @brief Represents a Rectangle for game world
     */
    class Rectangle
    {
        public:
            /**
             * @brief Construct a new Rectangle component
             *
             * @param width Rectangle width
             * @param height Rectangle height
             */
            Rectangle(float width, float height, engine::math::ColorRGBA color = engine::math::DEFAULT_WHITE);

            /**
             * @brief Copy constructor
             *
             * @param other The Rectangle component to copy from
             */
            Rectangle(const Rectangle &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Rectangle component to move from
             */
            Rectangle(Rectangle &&other) noexcept;

            /**
             * @brief Destroy the Rectangle component
             */
            ~Rectangle() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The Rectangle component to copy from
             * @return Reference to the assigned Rectangle component
             */
            auto operator=(const Rectangle &other) -> Rectangle &;

            /**
             * @brief Move assignment operator
             *
             * @param other The Rectangle component to move from
             * @return Reference to the assigned Rectangle component
             */
            auto operator=(Rectangle &&other) noexcept -> Rectangle &;

            /**
             * @brief Get the Height of the Rectangle
             *
             * @return float Rectangle height
             */
            auto getHeight(void) const -> float;

            /**
             * @brief Get the Width of the Rectangle
             *
             * @return float Rectangle width
             */
            auto getWidth(void) const -> float;

            /**
             * @brief Get the Color of the Rectangle
             *
             * @return rgba Rectangle color
             */
            auto getColor(void) const -> engine::math::ColorRGBA;

            /**
             * @brief Set the Width of the Rectangle
             *
             * @param width New width
             */
            auto setHeight(float height) -> void;

            /**
             * @brief Set the Height of the Rectangle
             *
             * @param height New height
             */
            auto setWidth(float width) -> void;

            /**
             * @brief Set the Color of the Rectangle
             *
             * @param color New color
             */
            auto setColor(engine::math::ColorRGBA color) -> void;

        private:
            /**
             * @brief Rectangle width
             */
            float _width;

            /**
             * @brief Rectangle height
             */
            float _height;

            /**
             * @brief Rectangle color
             */
            engine::math::ColorRGBA _color;
    };
}
