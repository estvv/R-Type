/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Logger
*/

#include <iostream>
#include <sstream>
#include <string>

namespace engine::logger
{
    template <typename T>
    static std::string toString(const T &value)
    {
        std::ostringstream oss;
        oss << value;
        return oss.str();
    }
}
