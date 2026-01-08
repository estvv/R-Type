/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Argument
*/

#pragma once

#include "arguments/Argument.hpp"

#include <climits>
#include <sstream>
#include "errors/Errors.hpp"

namespace engine::arguments
{
    template <>
    inline auto Argument::as<bool>() const -> bool
    {
        std::string value;

        try {
            return std::any_cast<bool>(this->_value);
        } catch (const std::bad_any_cast &) {
            try {
                value = std::any_cast<std::string>(this->_value);
            } catch (const std::bad_any_cast &) {
                throw engine::errors::ArgumentTypeError(this->_shortFlag, "bool");
            }
        }

        if (value == "true" || value == "1")
            return true;
        if (value == "false" || value == "0")
            return false;

        throw engine::errors::ArgumentTypeError(this->_shortFlag, "bool");
    }

    template <typename T>
    auto Argument::as(void) const -> T
    {
        try {
            return std::any_cast<T>(this->_value);
        } catch (const std::bad_any_cast &) {
            if (this->_value.type() == typeid(std::string)) {
                std::istringstream iss(std::any_cast<std::string>(this->_value));
                T                  result;
                if (!(iss >> result))
                    throw engine::errors::ArgumentTypeError(this->_shortFlag, typeid(T).name());
                return result;
            }
            throw engine::errors::ArgumentTypeError(this->_shortFlag, typeid(T).name());
        }
    }
}
