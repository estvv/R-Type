/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Hoverable.cpp
*/

#include "components/Hoverable.hpp"

namespace graphic::components
{
    Hoverable::Hoverable(bool hovered) :
        _hovered(hovered)
    {
    }

    Hoverable::Hoverable(Hoverable &&other) noexcept :
        _hovered(other._hovered)
    {
        other._hovered = false;
    }

    auto Hoverable::operator=(const Hoverable &other) -> Hoverable &
    {
        if (this != &other) {
            this->_hovered = other._hovered;
        }

        return *this;
    }

    auto Hoverable::operator=(Hoverable &&other) noexcept -> Hoverable &
    {
        if (this != &other) {
            this->_hovered = other._hovered;
            other._hovered = false;
        }

        return *this;
    }

    auto Hoverable::isHovered(void) const -> bool
    {
        return this->_hovered;
    }

    auto Hoverable::setHovered(bool hovered) -> void
    {
        this->_hovered = hovered;
    }
}
