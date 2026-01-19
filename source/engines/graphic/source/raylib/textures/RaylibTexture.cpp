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
        Rectangle src = {0, 0, static_cast<float>(this->_texture.width), static_cast<float>(this->_texture.height)};
        Rectangle dest = {static_cast<float>(x), static_cast<float>(y), static_cast<float>(w), static_cast<float>(h)};

        DrawTexturePro(this->_texture, src, dest, {0, 0}, 0.0F, WHITE);
    }

    auto RaylibTexture::draw(int srcX, int srcY, int srcW, int srcH, int destX, int destY, int destW, int destH, float rotation) -> void
    {
        Rectangle src = {static_cast<float>(srcX), static_cast<float>(srcY), static_cast<float>(srcW), static_cast<float>(srcH)};
        Vector2 origin = {static_cast<float>(destW) / 2.0F, static_cast<float>(destH) / 2.0F};
        Rectangle dest = {static_cast<float>(destX) + origin.x, static_cast<float>(destY) + origin.y, static_cast<float>(destW), static_cast<float>(destH)};

        DrawTexturePro(this->_texture, src, dest, origin, rotation, WHITE);
    }
}
