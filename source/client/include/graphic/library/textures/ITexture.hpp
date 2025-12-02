/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ITexture
*/

#pragma once

namespace graphic::library::textures
{
    class ITexture
    {
        public:
            /**
             * @brief Destroy the ITexture object
             */
            virtual ~ITexture() = default;

            /**
             * @brief Draw the texture at given position and size
             *
             * @param x x position to draw the texture
             * @param y y position to draw the texture
             * @param w width to draw the texture
             * @param h height to draw the texture
             */
            virtual auto draw(int x, int y, int w, int h) -> void = 0;
    };
}
