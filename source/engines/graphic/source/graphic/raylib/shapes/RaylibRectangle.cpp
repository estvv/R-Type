/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibRectangle
*/

#include "graphic/raylib/shapes/RaylibRectangle.hpp"

namespace graphic::raylib::shapes
{
    RaylibRectangle::RaylibRectangle(float x, float y, float w, float h) :
        _rectangle{x, y, w, h}
    {
    }

    auto RaylibRectangle::draw(engine::utils::ColorRGBA color) -> void
    {
        DrawRectangleRec(this->_rectangle, Color({.r = static_cast<unsigned char>(color.getR() * COLOR_MAX),
                                                  .g = static_cast<unsigned char>(color.getG() * COLOR_MAX),
                                                  .b = static_cast<unsigned char>(color.getB() * COLOR_MAX),
                                                  .a = static_cast<unsigned char>(color.getA() * COLOR_MAX)}));
    }
}
