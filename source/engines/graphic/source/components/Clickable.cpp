/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Clickable
*/

#include "components/Clickable.hpp"

namespace graphic::components
{
    Clickable::Clickable(const std::string &callback) :
        _callback(callback)
    {
    }

    auto Clickable::getCallback(void) const -> const std::string &
    {
        return this->_callback;
    }

    auto Clickable::setCallback(const std::string &callback) -> void
    {
        this->_callback = callback;
    }
}
