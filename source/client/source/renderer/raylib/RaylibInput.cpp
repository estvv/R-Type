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
        this->_keyMap[enums::inputs::Key::UP] = KEY_W;
        this->_keyMap[enums::inputs::Key::DOWN] = KEY_S;
        this->_keyMap[enums::inputs::Key::LEFT] = KEY_A;
        this->_keyMap[enums::inputs::Key::RIGHT] = KEY_D;
    }

    void RaylibInput::update()
    {
    }

    bool RaylibInput::isKeyPressed(enums::inputs::Key key) const
    {
        return IsKeyPressed(static_cast<int>(key));
    }

    bool RaylibInput::isKeyDown(enums::inputs::Key key) const
    {
        auto it = this->_keyMap.find(key);

        if (it == this->_keyMap.end()) {
            return false;
        }
        return IsKeyDown(it->second);
    }

    bool RaylibInput::isKeyReleased(enums::inputs::Key key) const
    {
        return IsKeyReleased(static_cast<int>(key));
    }

    // Mouse
    bool RaylibInput::isMouseButtonPressed(int button) const
    {
        return IsMouseButtonPressed(button);
    }

    bool RaylibInput::isMouseButtonReleased(int button) const
    {
        return IsMouseButtonReleased(button);
    }

    int RaylibInput::getMouseX(void) const
    {
        return GetMouseX();
    }

    int RaylibInput::getMouseY(void) const
    {
        return GetMouseY();
    }
}
