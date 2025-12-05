/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Math
*/

#pragma once

#include <cmath>

namespace engine::math
{
    auto clamp(double value, double min, double max) -> double;

    auto degToRad(double degrees) -> double;

    auto radToDeg(double radians) -> double;

    auto randomRange(double min, double max) -> double;

    auto randomRange(int min, int max) -> int;
}
