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
    class RaylibRectangle : public renderer::shapes::IRectangle
    {
        public:
            // Constructors
            RaylibRectangle(float x, float y, float w, float h);

            // Destructors
            ~RaylibRectangle() override = default;

            // Publics methods
            void draw(utils::ColorRGBA color) override;

        private:
            // Privates attributes
            Rectangle _rectangle;
    };
};
