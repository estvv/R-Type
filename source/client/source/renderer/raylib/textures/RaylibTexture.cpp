/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibTexture
*/

#include "renderer/raylib/textures/RaylibTexture.hpp"

namespace renderer::raylib::textures
{
    RaylibTexture::RaylibTexture(const std::string &file)
    {
        this->_texture = LoadTexture(file.c_str());
    }

    RaylibTexture::~RaylibTexture()
    {
        UnloadTexture(this->_texture);
    }

    void RaylibTexture::draw(int x, int y, int w, int h)
    {
        Rectangle src = {0, 0, (float)_texture.width, (float)_texture.height};
        Rectangle dest = {(float)x, (float)y, (float)w, (float)h};

        DrawTexturePro(_texture, src, dest, {0, 0}, 0.0f, WHITE);
    }
}
