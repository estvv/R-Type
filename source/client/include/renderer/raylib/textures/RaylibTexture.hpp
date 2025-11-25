/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibTexture
*/

#pragma once

#include <memory>
#include <string>
#include "interfaces/renderer/textures/ITexture.hpp"
#include "raylib.h"

namespace renderer::raylib::textures
{
    class RaylibTexture : public virtual renderer::textures::ITexture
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

        private:
            Texture2D _texture;
    };
}
