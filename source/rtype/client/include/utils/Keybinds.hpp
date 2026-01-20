/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Keybinds.hpp
*/

#pragma once

#include <map>
#include <unordered_map>

#include "enums/GameAction.hpp"
#include "enums/Key.hpp"

extern const std::unordered_map<std::string, engine::enums::Key> STRING_TO_KEY;
extern const std::unordered_map<std::string, rtype::enums::GameAction> STRING_TO_ACTION;
extern const std::unordered_map<rtype::enums::GameAction, bool> ACTION_TRIGGER_TYPE;
extern std::map<int, std::string> ACTIONS;

namespace client::utils
{
    /**
     * @brief Converts a keyboard key (enum Key) to its string representation
     *
     * @param key The key to convert (from the engine::enums::Key enumeration)
     */
    auto keybindToString(engine::enums::Key key) -> std::string;
}
