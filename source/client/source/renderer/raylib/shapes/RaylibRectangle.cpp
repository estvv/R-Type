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
        DrawRectangleRec(this->_rectangle, Color({.r = static_cast<unsigned char>(color.getR() * COLOR_MAX),
                                                  .g = static_cast<unsigned char>(color.getG() * COLOR_MAX),
                                                  .b = static_cast<unsigned char>(color.getB() * COLOR_MAX),
                                                  .a = static_cast<unsigned char>(color.getA() * COLOR_MAX)}));
    }
}
