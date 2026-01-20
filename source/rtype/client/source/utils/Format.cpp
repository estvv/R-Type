/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Format
*/

#include "utils/Format.hpp"

namespace client::utils
{
    auto formatFloat(float value) -> std::string
    {
        int temp = static_cast<int>(std::round(value * 10.0F));
        int integerPart = temp / 10;
        int decimalPart = std::abs(temp % 10);

        return std::to_string(integerPart) + "." + std::to_string(decimalPart);
    }
}
