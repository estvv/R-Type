/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Format
*/

#pragma once

#include <cmath>
#include <cstring>
#include <sstream>

namespace client::utils
{
    /**
     * @brief Format a float to a string with given precision
     *
     * @param value The float value to format
     * @param precision The number of decimal places to include
     * @return std::string The formatted string
     */
    auto formatFloat(float value) -> std::string;
}
