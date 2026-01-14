/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Focusable.cpp
*/

#include "components/Focusable.hpp"

namespace graphic::components
{
    Focusable::Focusable(bool focused) :
        _focused(focused)
    {
    }

    Focusable::Focusable(Focusable &&other) noexcept :
        _focused(other._focused)
    {
        other._focused = false;
    }

    auto Focusable::operator=(const Focusable &other) -> Focusable &
    {
        if (this != &other) {
            this->_focused = other._focused;
        }

        return *this;
    }

    auto Focusable::operator=(Focusable &&other) noexcept -> Focusable &
    {
        if (this != &other) {
            this->_focused = other._focused;
            other._focused = false;
        }

        return *this;
    }

    auto Focusable::isFocused(void) const -> bool
    {
        return this->_focused;
    }

    auto Focusable::setFocused(bool focused) -> void
    {
        this->_focused = focused;
    }
}
