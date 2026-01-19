/*
** EPITECH PROJECT, 2026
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
    auto clamp(float value, float min, float max) -> float;

    /**
     * @brief Convert degrees to radians
     *
     * @param degrees The angle in degrees
     * @return The angle in radians
     */
    auto degToRad(float degrees) -> float;

    /**
     * @brief Convert radians to degrees
     *
     * @param radians The angle in radians
     * @return The angle in degrees
     */
    auto radToDeg(float radians) -> float;

    /**
     * @brief Generate a random float value within a specified range
     *
     * @param min The minimum value
     * @param max The maximum value
     * @return A random float value between min and max
     */
    auto randomRange(float min, float max) -> float;

    /**
     * @brief Generate a random integer value within a specified range
     *
     * @param min The minimum value
     * @param max The maximum value
     * @return A random integer value between min and max
     */
    auto randomRange(int min, int max) -> int;
}
