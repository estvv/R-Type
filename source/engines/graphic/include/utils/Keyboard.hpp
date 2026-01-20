/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Keyboard.hpp
*/

#pragma once

#include <string>

#include "enums/Key.hpp"

namespace graphic::utils::keyboard
{
    /**
     * @brief Translates a physical key to a logical key based on layout
     *
     * @param key The physical key pressed
     * @param azerty Is the layout AZERTY?
     */
    auto getKey(engine::enums::Key key, bool azerty) -> engine::enums::Key;

    /**
     * @brief Converts a logical key to its character representation
     *
     * @param key The logical key
     * @param shift Is shift held down?
     */
    auto toChar(engine::enums::Key key, bool shift = false) -> char;

    /**
     * @brief Converts a logical key to its string representation
     *
     * @param key The logical key
     */
    auto toKeyString(engine::enums::Key key) -> std::string;
}
