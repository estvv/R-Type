/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibInput
*/

#include "graphic/raylib/RaylibInput.hpp"

namespace graphic::raylib
{
    RaylibInput::RaylibInput()
    {
        this->_keyMap[engine::enums::Key::UP]     = KEY_UP;
        this->_keyMap[engine::enums::Key::DOWN]   = KEY_DOWN;
        this->_keyMap[engine::enums::Key::LEFT]   = KEY_LEFT;
        this->_keyMap[engine::enums::Key::RIGHT]  = KEY_RIGHT;
        this->_keyMap[engine::enums::Key::SPACE]  = KEY_SPACE;
        this->_keyMap[engine::enums::Key::ESCAPE] = KEY_ESCAPE;
    }

    auto RaylibInput::update(void) -> void
    {
    }

    auto RaylibInput::isKeyPressed(engine::enums::Key key) const -> bool
    {
        auto it = this->_keyMap.find(key);

        if (it == this->_keyMap.end()) {
            return false;
        }
        return IsKeyPressed(it->second);
    }

    auto RaylibInput::isKeyDown(engine::enums::Key key) const -> bool
    {
        auto it = this->_keyMap.find(key);

        if (it == this->_keyMap.end()) {
            return false;
        }
        return IsKeyDown(it->second);
    }

    auto RaylibInput::isKeyReleased(engine::enums::Key key) const -> bool
    {
        auto it = this->_keyMap.find(key);

        if (it == this->_keyMap.end()) {
            return false;
        }
        return IsKeyReleased(it->second);
    }

    auto RaylibInput::isMouseButtonPressed(int button) const -> bool
    {
        return IsMouseButtonPressed(button);
    }

    auto RaylibInput::isMouseButtonReleased(int button) const -> bool
    {
        return IsMouseButtonReleased(button);
    }

    auto RaylibInput::getMouseX(void) const -> int
    {
        return GetMouseX();
    }

    auto RaylibInput::getMouseY(void) const -> int
    {
        return GetMouseY();
    }
}
