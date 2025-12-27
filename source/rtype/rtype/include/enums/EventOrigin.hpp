/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EventOrigin
*/

#pragma once

#include <cstdint>

namespace rtype::enums
{
    enum class EventOrigin : std::uint8_t
    {
        LOCAL,
        NETWORK
    };
}
