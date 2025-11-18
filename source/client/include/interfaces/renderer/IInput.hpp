/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** IInput
*/

#pragma once

#include "enums/Key.hpp"

namespace renderer
{
    class IInput
    {
        public:
            virtual ~IInput() = default;
            virtual auto update(void) -> void = 0;
            virtual auto isKeyPressed(enums::inputs::Key key) const -> bool = 0;
            virtual auto isKeyDown(enums::inputs::Key key) const -> bool = 0;
            virtual auto isKeyReleased(enums::inputs::Key key) const -> bool = 0;
            virtual auto isMouseButtonPressed(int button) const -> bool = 0;
            virtual auto isMouseButtonReleased(int button) const -> bool = 0;
            virtual auto getMouseX(void) const -> int = 0;
            virtual auto getMouseY(void) const -> int = 0;
    };
};
