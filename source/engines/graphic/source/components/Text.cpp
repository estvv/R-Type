/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Text
*/

#include "components/Text.hpp"

namespace graphic::components
{
    Text::Text(const std::string &text, int fontSize, engine::math::ColorRGBA color, engine::math::ColorRGBA bgColor) :
        _text(text), _fontSize(fontSize), _color(color), _bgColor(bgColor)
    {
    }

    auto Text::getText(void) const -> std::string
    {
        return this->_text;
    }

    auto Text::getFontSize(void) const -> int
    {
        return this->_fontSize;
    }

    auto Text::getColor(void) const -> engine::math::ColorRGBA
    {
        return this->_color;
    }

    auto Text::getBackgroundColor(void) const -> engine::math::ColorRGBA
    {
        return this->_bgColor;
    }

    auto Text::setText(const std::string &text) -> void
    {
        this->_text = text;
    }

    auto Text::setFontSize(int fontSize) -> void
    {
        this->_fontSize = fontSize;
    }

    auto Text::setColor(engine::math::ColorRGBA color) -> void
    {
        this->_color = color;
    }

    auto Text::setBackgroundColor(engine::math::ColorRGBA bgColor) -> void
    {
        this->_bgColor = bgColor;
    }
}
