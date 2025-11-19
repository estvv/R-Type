/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** IRectangle
*/

#pragma once

#include "utils/ColorRGBA.hpp"

namespace renderer::shapes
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
            virtual auto draw(utils::ColorRGBA color) -> void = 0;
    };
}
