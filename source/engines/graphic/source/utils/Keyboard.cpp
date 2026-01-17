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
}
