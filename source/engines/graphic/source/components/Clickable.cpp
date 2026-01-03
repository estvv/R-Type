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

    Clickable::Clickable(const Clickable &clickable) :
        _callback(clickable._callback)
    {
    }

    Clickable::Clickable(Clickable &&clickable) noexcept :
        _callback(std::move(clickable._callback))
    {
        clickable._callback.clear();
    }

    auto Clickable::operator=(const Clickable &clickable) -> Clickable &
    {
        if (this != &clickable) {
            this->_callback = clickable._callback;
        }
        return *this;
    }

    auto Clickable::operator=(Clickable &&clickable) noexcept -> Clickable &
    {
        if (this != &clickable) {
            this->_callback = std::move(clickable._callback);
            clickable._callback.clear();
        }
        return *this;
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
