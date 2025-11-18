/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibRectangle
*/

#pragma once

#include "interfaces/renderer/shapes/IRectangle.hpp"
#include "raylib.h"

namespace renderer::raylib::shapes
{
    class RaylibRectangle : public virtual renderer::shapes::IRectangle
    {
        public:
            /**
             * @brief Construct a new Raylib Rectangle object
             *
             * @param x x value
             * @param y y value
             * @param w width value
             * @param h height value
             */
            RaylibRectangle(float x, float y, float w, float h);

            /**
             * @brief Destroy the Raylib Rectangle object
             */
            ~RaylibRectangle() override = default;

            /**
             * @brief Draw the rectangle
             *
             * @param color color to draw
             */
            auto draw(utils::ColorRGBA color) -> void override;

        private:
            /**
             * @brief The Raylib Rectangle instance
             */
            Rectangle _rectangle;
    };
}
