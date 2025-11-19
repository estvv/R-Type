/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibInput
*/

#include "renderer/raylib/RaylibInput.hpp"

namespace renderer::raylib
{
    RaylibInput::RaylibInput()
    {
        this->_keyMap[enums::Key::UP] = KEY_W;
        this->_keyMap[enums::Key::DOWN] = KEY_S;
        this->_keyMap[enums::Key::LEFT] = KEY_A;
        this->_keyMap[enums::Key::RIGHT] = KEY_D;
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
