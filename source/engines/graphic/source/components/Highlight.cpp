/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Highlight.cpp
*/

#include "components/Highlight.hpp"

namespace graphic::components
{
    Highlight::Highlight(bool enabled) :
        _enabled(enabled)
    {
    }

    Highlight::Highlight(Highlight &&other) noexcept :
        _enabled(other._enabled)
    {
        other._enabled = false;
    }

    auto Highlight::operator=(const Highlight &other) -> Highlight &
    {
        if (this != &other) {
            this->_enabled = other._enabled;
        }

        return *this;
    }

    auto Highlight::operator=(Highlight &&other) noexcept -> Highlight &
    {
        if (this != &other) {
            this->_enabled = other._enabled;
            other._enabled = false;
        }

        return *this;
    }

    auto Highlight::isEnabled(void) const -> bool
    {
        return this->_enabled;
    }

    auto Highlight::setEnabled(bool enabled) -> void
    {
        this->_enabled = enabled;
    }
}
