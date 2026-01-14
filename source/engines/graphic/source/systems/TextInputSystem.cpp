/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** TextInputSystem.cpp
*/

#include "systems/TextInputSystem.hpp"

namespace graphic::systems
{
    TextInputSystem::TextInputSystem(const std::shared_ptr<graphic::library::IInput> &input) :
        _input(input)
    {
    }

    auto TextInputSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<graphic::components::TextInput> &inputs, engine::ecs::SparseArray<graphic::components::Text> &texts,
                                     engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                                     engine::ecs::SparseArray<graphic::components::Hoverable> &hovers, engine::ecs::SparseArray<graphic::components::Focusable> &focus) -> void
    {
        auto mousePos = this->_input->getMousePosition();
        bool click = this->_input->isMouseButtonPressed(0);
        bool isShiftDown = this->_input->isKeyDown(engine::enums::Key::LEFT_SHIFT) || this->_input->isKeyDown(engine::enums::Key::RIGHT_SHIFT);

        for (auto &&[i, input, text, pos, rect] : engine::ecs::Zipper(inputs, texts, positions, rectangles)) {
            bool isHovered = (mousePos.getX() >= (float)pos.getX() && mousePos.getX() <= (float)pos.getX() + rect.getWidth() && mousePos.getY() >= (float)pos.getY() &&
                              mousePos.getY() <= (float)pos.getY() + rect.getHeight());

            if (hovers[i]) {
                hovers[i]->setHovered(isHovered);
            }

            if (click && focus[i]) {
                focus[i]->setFocused(isHovered);
            }

            if ((hovers[i] && hovers[i]->isHovered()) || (focus[i] && focus[i]->isFocused())) {
                std::string value = input.getValue();

                if (this->_input->isKeyPressed(engine::enums::Key::BACKSPACE) && !value.empty()) {
                    value.pop_back();
                }

                for (int k = static_cast<int>(engine::enums::Key::A); k <= static_cast<int>(engine::enums::Key::Z); ++k) {
                    if (this->_input->isKeyPressed(static_cast<engine::enums::Key>(k)) && value.size() < input.getMaxLen()) {
                        value += static_cast<char>((isShiftDown ? 'A' : 'a') + (k - static_cast<int>(engine::enums::Key::A)));
                    }
                }

                input.setValue(value);
            }

            text.setText(input.getValue());
        }
    }
}
