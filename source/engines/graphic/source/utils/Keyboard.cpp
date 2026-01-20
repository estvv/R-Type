/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Keyboard.cpp
*/

#include "utils/Keyboard.hpp"

namespace graphic::utils::keyboard
{
    auto getKey(engine::enums::Key key, bool azerty) -> engine::enums::Key
    {
        if (!azerty) {
            return key;
        }

        switch (key) {
            case engine::enums::Key::A:
                return engine::enums::Key::Q;
            case engine::enums::Key::Q:
                return engine::enums::Key::A;
            case engine::enums::Key::W:
                return engine::enums::Key::Z;
            case engine::enums::Key::Z:
                return engine::enums::Key::W;

            case engine::enums::Key::SEMICOLON:
                return engine::enums::Key::M;

            case engine::enums::Key::M:
                return engine::enums::Key::COMMA;

            default:
                return key;
        }
    }

    auto toChar(engine::enums::Key key, bool shift) -> char
    {
        int val = static_cast<int>(key);

        if (val >= 'A' && val <= 'Z') {
            return shift ? static_cast<char>(val) : static_cast<char>(val + 32);
        }

        switch (key) {
            case engine::enums::Key::SPACE:
                return ' ';
            case engine::enums::Key::SEMICOLON:
                return shift ? ':' : ';';
            case engine::enums::Key::COMMA:
                return shift ? '<' : ',';
            case engine::enums::Key::PERIOD:
                return shift ? '>' : '.';
            default:
                return 0;
        }
    }

    auto toKeyString(engine::enums::Key key) -> std::string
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
