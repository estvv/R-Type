/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibRectangle
*/

#include "renderer/raylib/shapes/RaylibRectangle.hpp"

namespace renderer::raylib::shapes
{
    RaylibRectangle::RaylibRectangle(float x, float y, float w, float h) :
        _rectangle{x, y, w, h}
    {
    }

    auto RaylibRectangle::draw(utils::ColorRGBA color) -> void
    {
        DrawRectangleRec(this->_rectangle, Color({static_cast<unsigned char>(color.getR() * 255), static_cast<unsigned char>(color.getG() * 255), static_cast<unsigned char>(color.getB() * 255),
                                                  static_cast<unsigned char>(color.getA() * 255)}));
    }
}
