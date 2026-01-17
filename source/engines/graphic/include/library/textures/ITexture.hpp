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

            /**
             * @brief Draw the texture with source and destination rectangles
             *
             * @param srcX The source x position
             * @param srcY The source y position
             * @param srcW The source width
             * @param srcH The source height
             * @param destX The destination x position
             * @param destY The destination y position
             * @param destW The destination width
             * @param destH The destination height
             */
            virtual auto draw(int srcX, int srcY, int srcW, int srcH, int destX, int destY, int destW, int destH, float rotation) -> void = 0;
    };
}
