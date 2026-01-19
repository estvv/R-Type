/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibTexture
*/

#include "raylib/textures/RaylibTexture.hpp"

namespace graphic::raylib::textures
{
    RaylibTexture::RaylibTexture(const std::string &file) :
        _texture(LoadTexture(file.c_str()))
    {
    }

    RaylibTexture::~RaylibTexture()
    {
        UnloadTexture(this->_texture);
    }

    auto RaylibTexture::draw(int x, int y, int w, int h) -> void
    {
        Rectangle src = {0, 0, (float)this->_texture.width, (float)this->_texture.height};
        Rectangle dest = {(float)x, (float)y, (float)w, (float)h};

        DrawTexturePro(this->_texture, src, dest, {0, 0}, 0.0F, WHITE);
    }

    auto RaylibTexture::draw(int srcX, int srcY, int srcW, int srcH, int destX, int destY, int destW, int destH, float rotation) -> void
    {
        Rectangle src = {(float)srcX, (float)srcY, (float)srcW, (float)srcH};
        Vector2 origin = {(float)destW / 2.0f, (float)destH / 2.0f};
        Rectangle dest = {(float)destX + origin.x, (float)destY + origin.y, (float)destW, (float)destH};

        DrawTexturePro(this->_texture, src, dest, origin, rotation, WHITE);
    }
}
