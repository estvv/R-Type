/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibInput
*/

#include "raylib/RaylibInput.hpp"

namespace graphic::raylib
{
    RaylibInput::RaylibInput()
    {
        this->_keyMap[engine::enums::Key::UP] = KEY_UP;
        this->_keyMap[engine::enums::Key::DOWN] = KEY_DOWN;
        this->_keyMap[engine::enums::Key::LEFT] = KEY_LEFT;
        this->_keyMap[engine::enums::Key::RIGHT] = KEY_RIGHT;
        this->_keyMap[engine::enums::Key::SPACE] = KEY_SPACE;
        this->_keyMap[engine::enums::Key::ESCAPE] = KEY_ESCAPE;
        this->_keyMap[engine::enums::Key::A] = KEY_A;
        this->_keyMap[engine::enums::Key::B] = KEY_B;
        this->_keyMap[engine::enums::Key::C] = KEY_C;
        this->_keyMap[engine::enums::Key::D] = KEY_D;
        this->_keyMap[engine::enums::Key::E] = KEY_E;
        this->_keyMap[engine::enums::Key::F] = KEY_F;
        this->_keyMap[engine::enums::Key::G] = KEY_G;
        this->_keyMap[engine::enums::Key::H] = KEY_H;
        this->_keyMap[engine::enums::Key::I] = KEY_I;
        this->_keyMap[engine::enums::Key::J] = KEY_J;
        this->_keyMap[engine::enums::Key::K] = KEY_K;
        this->_keyMap[engine::enums::Key::L] = KEY_L;
        this->_keyMap[engine::enums::Key::M] = KEY_M;
        this->_keyMap[engine::enums::Key::N] = KEY_N;
        this->_keyMap[engine::enums::Key::O] = KEY_O;
        this->_keyMap[engine::enums::Key::P] = KEY_P;
        this->_keyMap[engine::enums::Key::Q] = KEY_Q;
        this->_keyMap[engine::enums::Key::R] = KEY_R;
        this->_keyMap[engine::enums::Key::S] = KEY_S;
        this->_keyMap[engine::enums::Key::T] = KEY_T;
        this->_keyMap[engine::enums::Key::U] = KEY_U;
        this->_keyMap[engine::enums::Key::V] = KEY_V;
        this->_keyMap[engine::enums::Key::W] = KEY_W;
        this->_keyMap[engine::enums::Key::X] = KEY_X;
        this->_keyMap[engine::enums::Key::Y] = KEY_Y;
        this->_keyMap[engine::enums::Key::Z] = KEY_Z;
        this->_keyMap[engine::enums::Key::BACKSPACE] = KEY_BACKSPACE;
        this->_keyMap[engine::enums::Key::SEMICOLON] = KEY_SEMICOLON;
        this->_keyMap[engine::enums::Key::LEFT_SHIFT] = KEY_LEFT_SHIFT;
        this->_keyMap[engine::enums::Key::RIGHT_SHIFT] = KEY_RIGHT_SHIFT;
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

    auto RaylibInput::getMousePosition(void) const -> engine::math::Vector2D<float>
    {
        Vector2 pos = GetMousePosition();
        return {pos.x, pos.y};
    }
}
