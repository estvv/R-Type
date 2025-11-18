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
            virtual ~IRectangle() = default;
            virtual void draw(utils::ColorRGBA color) = 0;
    };
};
