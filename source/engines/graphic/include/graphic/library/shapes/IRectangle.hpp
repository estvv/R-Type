/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IRectangle
*/

#pragma once

#include "utils/ColorRGBA.hpp"

namespace graphic::library::shapes
{
    class IRectangle
    {
        public:
            /**
             * @brief Destroy the IRectangle object
             */
            virtual ~IRectangle() = default;

            /**
             * @brief Draw the rectangle with a color
             *
             * @param color Color to use
             */
            virtual auto draw(engine::utils::ColorRGBA color) -> void = 0;
    };
}
