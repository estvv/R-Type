/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Key
*/

#pragma once

#include <cstdint>

namespace engine::enums
{
    enum class Key : std::uint16_t
    {
        A      = 65,
        B      = 66,
        C      = 67,
        D      = 68,
        E      = 69,
        F      = 70,
        G      = 71,
        H      = 72,
        I      = 73,
        J      = 74,
        K      = 75,
        L      = 76,
        M      = 77,
        N      = 78,
        O      = 79,
        P      = 80,
        Q      = 81,
        R      = 82,
        S      = 83,
        T      = 84,
        U      = 85,
        V      = 86,
        W      = 87,
        X      = 88,
        Y      = 89,
        Z      = 90,
        UP     = 265,
        DOWN   = 264,
        LEFT   = 263,
        RIGHT  = 262,
        SPACE  = 32,
        ENTER  = 257,
        ESCAPE = 256
    };
}
