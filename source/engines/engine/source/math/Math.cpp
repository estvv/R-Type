/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Math
*/

#include "math/Math.hpp"

namespace engine::math
{
    auto clamp(double value, double min, double max) -> double
    {
        if (value < min) {
            return min;
        }
        if (value > max) {
            return max;
        }
        return value;
    }

    auto degToRad(double degrees) -> double
    {
        return degrees * (M_PI / 180.0);
    }

    auto radToDeg(double radians) -> double
    {
        return radians * (180.0 / M_PI);
    }

    auto randomRange(double min, double max) -> double
    {
        return min + (static_cast<double>(rand()) / (static_cast<double>(RAND_MAX / (max - min))));
    }

    auto randomRange(int min, int max) -> int
    {
        return min + (rand() % (max - min + 1));
    }
}
