/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** EventOrigin
*/

#pragma once

#include <cstdint>

namespace rtype::events
{
    enum class EventOrigin : std::uint8_t
    {
        LOCAL,
        NETWORK
    };
}
