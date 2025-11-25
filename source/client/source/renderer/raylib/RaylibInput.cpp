/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibInput
*/

#include "renderer/raylib/RaylibInput.hpp"

namespace renderer::raylib
{
    RaylibInput::RaylibInput()
    {
        this->_keyMap[enums::Key::UP]     = KEY_UP;
        this->_keyMap[enums::Key::DOWN]   = KEY_DOWN;
        this->_keyMap[enums::Key::LEFT]   = KEY_LEFT;
        this->_keyMap[enums::Key::RIGHT]  = KEY_RIGHT;
        this->_keyMap[enums::Key::SPACE]  = KEY_SPACE;
        this->_keyMap[enums::Key::ESCAPE] = KEY_ESCAPE;
    }

    auto RaylibInput::update(void) -> void
    {
    }

    auto RaylibInput::isKeyPressed(enums::Key key) const -> bool
    {
        auto it = this->_keyMap.find(key);

        if (it == this->_keyMap.end()) {
            return false;
        }
        return IsKeyPressed(it->second);
    }

    auto RaylibInput::isKeyDown(enums::Key key) const -> bool
    {
        auto it = this->_keyMap.find(key);

        if (it == this->_keyMap.end()) {
            return false;
        }
        return IsKeyDown(it->second);
    }

    auto RaylibInput::isKeyReleased(enums::Key key) const -> bool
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
