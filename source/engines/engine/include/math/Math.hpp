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
    /**
     * @brief Clamp a value between a minimum and maximum
     *
     * @param value The value to clamp
     * @param min The minimum value
     * @param max The maximum value
     * @return The clamped value
     */
    auto clamp(double value, double min, double max) -> double;

    /**
     * @brief Convert degrees to radians
     *
     * @param degrees The angle in degrees
     * @return The angle in radians
     */
    auto degToRad(double degrees) -> double;

    /**
     * @brief Convert radians to degrees
     *
     * @param radians The angle in radians
     * @return The angle in degrees
     */
    auto radToDeg(double radians) -> double;

    /**
     * @brief Generate a random double value within a specified range
     *
     * @param min The minimum value
     * @param max The maximum value
     * @return A random double value between min and max
     */
    auto randomRange(double min, double max) -> double;

    /**
     * @brief Generate a random integer value within a specified range
     *
     * @param min The minimum value
     * @param max The maximum value
     * @return A random integer value between min and max
     */
    auto randomRange(int min, int max) -> int;
}
