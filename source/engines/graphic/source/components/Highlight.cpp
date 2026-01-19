/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Highlight.cpp
*/

#include "components/Highlight.hpp"

namespace graphic::components
{
    Highlight::Highlight(bool enabled, engine::math::ColorRGBA color) :
        _enabled(enabled), _color(color)
    {
    }

    Highlight::Highlight(Highlight &&other) noexcept :
        _enabled(other._enabled), _color(std::move(other._color))
    {
        other._enabled = false;
        other._color = engine::math::DEFAULT_WHITE;
    }

    auto Highlight::operator=(const Highlight &other) -> Highlight &
    {
        if (this != &other) {
            this->_enabled = other._enabled;
            this->_color = other._color;
        }

        return *this;
    }

    auto Highlight::operator=(Highlight &&other) noexcept -> Highlight &
    {
        if (this != &other) {
            this->_enabled = other._enabled;
            this->_color = other._color;

            other._enabled = false;
            other._color = engine::math::DEFAULT_WHITE;
        }

        return *this;
    }

    auto Highlight::isEnabled(void) const -> bool
    {
        return this->_enabled;
    }

    auto Highlight::getColor(void) const -> engine::math::ColorRGBA
    {
        return this->_color;
    }

    auto Highlight::setEnabled(bool enabled) -> void
    {
        this->_enabled = enabled;
    }

    auto Highlight::setColor(engine::math::ColorRGBA color) -> void
    {
        this->_color = color;
    }
}
