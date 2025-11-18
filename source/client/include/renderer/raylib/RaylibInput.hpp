#pragma once

#include <iostream>
#include <unordered_map>
#include "interfaces/renderer/IInput.hpp"
#include "raylib.h"

namespace renderer::raylib
{
    class RaylibInput : public virtual IInput
    {
        public:
            // Constructors
            RaylibInput();

            // Destructors
            ~RaylibInput() override = default;

            // Publics methods
            void update(void) override;

            // Keyboard
            bool isKeyPressed(enums::inputs::Key key) const override;
            bool isKeyDown(enums::inputs::Key key) const override;
            bool isKeyReleased(enums::inputs::Key key) const override;

            // Mouse
            bool isMouseButtonPressed(int button) const override;
            bool isMouseButtonReleased(int button) const override;
            int getMouseX(void) const override;
            int getMouseY(void) const override;

        private:
            std::unordered_map<enums::inputs::Key, int> _keyMap;
    };
};
