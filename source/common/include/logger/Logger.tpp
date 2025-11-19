/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Logger
*/

#include <iostream>
#include <sstream>
#include <string>

namespace common::logger
{
    template <typename T>
    static std::string toString(const T &value)
    {
        std::ostringstream oss;
        oss << value;
        return oss.str();
    }
}
