/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** TextInput.cpp
*/

#include "components/TextInput.hpp"

namespace graphic::components
{
    TextInput::TextInput(std::size_t maxLen, const std::string &value) :
        _value(value), _maxLen(maxLen)
    {
    }

    TextInput::TextInput(TextInput &&other) noexcept :
        _value(std::move(other._value)), _maxLen(other._maxLen)
    {
        other._maxLen = 0;
    }

    auto TextInput::operator=(const TextInput &other) -> TextInput &
    {
        if (this != &other) {
            this->_value = other._value;
            this->_maxLen = other._maxLen;
        }

        return *this;
    }

    auto TextInput::operator=(TextInput &&other) noexcept -> TextInput &
    {
        if (this != &other) {
            this->_value = std::move(other._value);
            this->_maxLen = other._maxLen;
            other._maxLen = 0;
        }

        return *this;
    }

    auto TextInput::getValue(void) const -> const std::string &
    {
        return this->_value;
    }

    auto TextInput::setValue(const std::string &value) -> void
    {
        this->_value = value;
    }

    auto TextInput::getMaxLen(void) const -> std::size_t
    {
        return this->_maxLen;
    }
}
