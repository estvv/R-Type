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

    Text::Text(const Text &other) :
        _text(other._text), _fontSize(other._fontSize), _color(other._color), _bgColor(other._bgColor)
    {
    }

    Text::Text(Text &&other) noexcept :
        _text(std::move(other._text)), _fontSize(other._fontSize), _color(std::move(other._color)), _bgColor(std::move(other._bgColor))
    {
        other._text.clear();
        other._fontSize = 0;
        other._color = engine::math::ColorRGBA(0.0F, 0.0F, 0.0F, 0.0F);
        other._bgColor = engine::math::ColorRGBA(0.0F, 0.0F, 0.0F, 0.0F);
    }

    auto Text::operator=(const Text &other) -> Text &
    {
        if (this != &other) {
            this->_text = other._text;
            this->_fontSize = other._fontSize;
            this->_color = other._color;
            this->_bgColor = other._bgColor;
        }
        return *this;
    }

    auto Text::operator=(Text &&other) noexcept -> Text &
    {
        if (this != &other) {
            this->_text = std::move(other._text);
            this->_fontSize = other._fontSize;
            this->_color = std::move(other._color);
            this->_bgColor = std::move(other._bgColor);

            other._text.clear();
            other._fontSize = 0;
            other._color = engine::math::ColorRGBA(0.0F, 0.0F, 0.0F, 0.0F);
            other._bgColor = engine::math::ColorRGBA(0.0F, 0.0F, 0.0F, 0.0F);
        }
        return *this;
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
