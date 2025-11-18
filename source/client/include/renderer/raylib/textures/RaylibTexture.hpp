/*
** EPITECH PROJECT, 2025
** r-type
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
    class RaylibTexture : public renderer::textures::ITexture
    {
        public:
            RaylibTexture(const std::string &file)
            {
                this->_texture = LoadTexture(file.c_str());
            }

            ~RaylibTexture() override
            {
                UnloadTexture(this->_texture);
            }

            void draw(int x, int y, int w, int h) override
            {
                Rectangle src = {0, 0, (float)_texture.width, (float)_texture.height};
                Rectangle dest = {(float)x, (float)y, (float)w, (float)h};

                DrawTexturePro(_texture, src, dest, {0, 0}, 0.0f, WHITE);
            }

        private:
            Texture2D _texture;
    };
};
