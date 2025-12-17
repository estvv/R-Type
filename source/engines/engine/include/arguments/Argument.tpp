/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Argument
*/

#include <limits.h>
#include <sstream>
#include "errors/Errors.hpp"

namespace engine::arguments
{
    template <>
    inline bool Argument::as<bool>() const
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
    T Argument::as(void) const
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
