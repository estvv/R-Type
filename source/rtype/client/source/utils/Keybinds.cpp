/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Keybinds.cpp
*/

#include "utils/Keybinds.hpp"

const std::unordered_map<std::string, engine::enums::Key> STRING_TO_KEY = {
    {"KEY_A", engine::enums::Key::Q},         {"KEY_B", engine::enums::Key::B},         {"KEY_C", engine::enums::Key::C},     {"KEY_D", engine::enums::Key::D},
    {"KEY_E", engine::enums::Key::E},         {"KEY_F", engine::enums::Key::F},         {"KEY_G", engine::enums::Key::G},     {"KEY_H", engine::enums::Key::H},
    {"KEY_I", engine::enums::Key::I},         {"KEY_J", engine::enums::Key::J},         {"KEY_K", engine::enums::Key::K},     {"KEY_L", engine::enums::Key::L},
    {"KEY_M", engine::enums::Key::SEMICOLON}, {"KEY_N", engine::enums::Key::N},         {"KEY_O", engine::enums::Key::O},     {"KEY_P", engine::enums::Key::P},
    {"KEY_Q", engine::enums::Key::A},         {"KEY_R", engine::enums::Key::R},         {"KEY_S", engine::enums::Key::S},     {"KEY_T", engine::enums::Key::T},
    {"KEY_U", engine::enums::Key::U},         {"KEY_V", engine::enums::Key::V},         {"KEY_W", engine::enums::Key::Z},     {"KEY_X", engine::enums::Key::X},
    {"KEY_Y", engine::enums::Key::Y},         {"KEY_Z", engine::enums::Key::W},         {"KEY_UP", engine::enums::Key::UP},   {"KEY_DOWN", engine::enums::Key::DOWN},
    {"KEY_LEFT", engine::enums::Key::LEFT},   {"KEY_RIGHT", engine::enums::Key::RIGHT}, {"SPACE", engine::enums::Key::SPACE}, {"ENTER", engine::enums::Key::ENTER},
    {"ESCAPE", engine::enums::Key::ESCAPE},   {"SEMICOLON", engine::enums::Key::M}};

const std::unordered_map<std::string, rtype::enums::GameAction> STRING_TO_ACTION = {{"MOVE_UP", rtype::enums::GameAction::MOVE_UP},
                                                                                    {"MOVE_DOWN", rtype::enums::GameAction::MOVE_DOWN},
                                                                                    {"MOVE_LEFT", rtype::enums::GameAction::MOVE_LEFT},
                                                                                    {"MOVE_RIGHT", rtype::enums::GameAction::MOVE_RIGHT},
                                                                                    {"SHOOT", rtype::enums::GameAction::SHOOT}};

const std::unordered_map<rtype::enums::GameAction, bool> ACTION_TRIGGER_TYPE = {{rtype::enums::GameAction::MOVE_UP, false},
                                                                                {rtype::enums::GameAction::MOVE_DOWN, false},
                                                                                {rtype::enums::GameAction::MOVE_LEFT, false},
                                                                                {rtype::enums::GameAction::MOVE_RIGHT, false},
                                                                                {rtype::enums::GameAction::SHOOT, true}};

std::map<int, std::string> ACTIONS = {{11, "MOVE_UP"}, {13, "MOVE_LEFT"}, {15, "MOVE_DOWN"}, {17, "MOVE_RIGHT"}, {19, "SHOOT"}};

namespace client::utils
{
    auto keybindToString(engine::enums::Key key) -> std::string
    {
        int val = static_cast<int>(key);

        if (val >= 'A' && val <= 'Z') {
            return "KEY_" + std::string(1, static_cast<char>(val));
        }

        switch (key) {
            case engine::enums::Key::SPACE:
                return "SPACE";
            case engine::enums::Key::ENTER:
                return "ENTER";
            case engine::enums::Key::ESCAPE:
                return "ESCAPE";
            case engine::enums::Key::UP:
                return "KEY_UP";
            case engine::enums::Key::DOWN:
                return "KEY_DOWN";
            case engine::enums::Key::LEFT:
                return "KEY_LEFT";
            case engine::enums::Key::RIGHT:
                return "KEY_RIGHT";

            default:
                return "";
        }
    }
}
