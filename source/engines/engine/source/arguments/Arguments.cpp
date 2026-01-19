/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Arguments
*/

#include "arguments/Argument.hpp"

namespace engine::arguments
{
    Argument::Argument(const std::string &shortFlag, const std::string &longFlag, const std::string &help, const std::any &defaultValue, bool fill) :
        _index(INT_MAX), _shortFlag(shortFlag), _longFlag(longFlag), _help(help), _value(defaultValue), _fill(fill)
    {
    }

    Argument::Argument(int index, const std::string &flag, const std::string &help, const std::any &defaultValue, bool fill) :
        _index(index), _shortFlag(flag), _longFlag(flag), _help(help), _value(defaultValue), _fill(fill)
    {
    }

    auto Argument::getShortFlag(void) const -> const std::string &
    {
        return this->_shortFlag;
    }

    auto Argument::getLongFlag(void) const -> const std::string &
    {
        return this->_longFlag;
    }

    auto Argument::getHelp(void) const -> const std::string &
    {
        return this->_help;
    }

    auto Argument::getValue(void) const -> const std::any &
    {
        return this->_value;
    }

    auto Argument::getIndex(void) const -> int
    {
        return this->_index;
    }

    auto Argument::isFill(void) const -> bool
    {
        return this->_fill;
    }

    auto Argument::setValue(const std::any &value) -> void
    {
        this->_value = value;
    }
}
