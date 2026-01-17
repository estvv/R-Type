/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibTexture
*/

#pragma once

#include <memory>
#include <string>
#include "library/textures/ITexture.hpp"
#include "raylib.h"

namespace graphic::raylib::textures
{
    class RaylibTexture : public virtual library::textures::ITexture
    {
        public:
            /**
             * @brief Construct a new Raylib Texture object
             *
             * @param file The texture file path
             */
            RaylibTexture(const std::string &file);

            /**
             * @brief Destroy the Raylib Texture object
             */
            ~RaylibTexture() override;

            /**
             * @brief Draw the texture
             *
             * @param x The x position
             * @param y The y position
             * @param w The width
             * @param h The height
             */
            auto draw(int x, int y, int w, int h) -> void override;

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
            auto draw(int srcX, int srcY, int srcW, int srcH, int destX, int destY, int destW, int destH, float rotation) -> void override;

        private:
            Texture2D _texture;
    };
}
