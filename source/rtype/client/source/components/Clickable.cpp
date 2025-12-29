/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Clickable
*/

#include "components/Clickable.hpp"

namespace client::components
{
    Clickable::Clickable(const std::string &callback)
        : _callback(callback)
    {
    }

    auto Clickable::operator=(const Clickable &other) -> Clickable &
    {
        if (this != &other) {
            this->_callback = other._callback;
        }
        return *this;
    }

    auto Clickable::operator=(Clickable &&other) noexcept -> Clickable &
    {
        if (this != &other) {
            this->_callback = std::move(other._callback);
        }
        return *this;
    }

    auto Clickable::operator==(const Clickable &other) const noexcept -> bool
    {
        return this->_callback == other._callback;
    }

    auto Clickable::operator!=(const Clickable &other) const noexcept -> bool
    {
        return !(*this == other);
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
