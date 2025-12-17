/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Math
*/

#include "math/Math.hpp"

namespace engine::math
{
    auto clamp(float value, float min, float max) -> float
    {
        if (value < min) {
            return min;
        }
        if (value > max) {
            return max;
        }
        return value;
    }

    auto degToRad(float degrees) -> float
    {
        return static_cast<float>(degrees * (M_PI / 180.0));
    }

    auto radToDeg(float radians) -> float
    {
        return static_cast<float>(radians * (180.0 / M_PI));
    }

    auto randomRange(float min, float max) -> float
    {
        return min + (static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (max - min))));
    }

    auto randomRange(int min, int max) -> int
    {
        return min + (rand() % (max - min + 1));
    }
}
