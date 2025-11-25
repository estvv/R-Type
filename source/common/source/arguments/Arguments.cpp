/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Arguments
*/

#include "arguments/Argument.hpp"

namespace arguments
{
    Argument::Argument(const std::string &shortFlag, const std::string &longFlag, const std::string &help, const std::any &defaultValue, bool fill) :
        _index(INT_MAX), _shortFlag(shortFlag), _longFlag(longFlag), _help(help), _value(defaultValue), _fill(fill)
    {
    }

    Argument::Argument(int index, const std::string &flag, const std::string &help, const std::any &defaultValue, bool fill) :
        _index(index), _shortFlag(flag), _longFlag(flag), _help(help), _value(defaultValue), _fill(fill)
    {
    }

    Argument::Argument(const Argument &argument)
    {
        this->_shortFlag = argument._shortFlag;
        this->_longFlag  = argument._longFlag;
        this->_help      = argument._help;
        this->_value     = argument._value;
        this->_fill      = argument._fill;
        this->_index     = argument._index;
    }

    Argument::Argument(Argument &&argument)
    {
        this->_shortFlag = argument._shortFlag;
        this->_longFlag  = argument._longFlag;
        this->_help      = argument._help;
        this->_value     = argument._value;
        this->_fill      = argument._fill;
        this->_index     = argument._index;
    }

    auto Argument::operator=(const Argument &argument) -> Argument &
    {
        this->_shortFlag = argument._shortFlag;
        this->_longFlag  = argument._longFlag;
        this->_help      = argument._help;
        this->_value     = argument._value;
        this->_fill      = argument._fill;
        this->_index     = argument._index;
        return *this;
    }

    auto Argument::operator=(Argument &&argument) -> Argument &
    {
        this->_shortFlag = argument._shortFlag;
        this->_longFlag  = argument._longFlag;
        this->_help      = argument._help;
        this->_value     = argument._value;
        this->_fill      = argument._fill;
        this->_index     = argument._index;
        return *this;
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
