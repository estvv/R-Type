/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** TextInputSystem.cpp
*/

#include "systems/TextInputSystem.hpp"

namespace graphic::systems
{
    TextInputSystem::TextInputSystem(const std::shared_ptr<graphic::library::IInput> &input, bool isAzerty) :
        _input(input), _isAzerty(isAzerty)
    {
    }

    auto TextInputSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<graphic::components::TextInput> &inputs, engine::ecs::SparseArray<engine::components::Text> &texts,
                                     engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                                     engine::ecs::SparseArray<graphic::components::Hoverable> &hovers, engine::ecs::SparseArray<graphic::components::Focusable> &focus,
                                     engine::ecs::SparseArray<graphic::components::MenuID> &menuIds) -> void
    {
        auto mousePos = this->_input->getMousePosition();
        bool click = this->_input->isMouseButtonPressed(0);
        bool isShiftDown = this->_input->isKeyDown(engine::enums::Key::LEFT_SHIFT) || this->_input->isKeyDown(engine::enums::Key::RIGHT_SHIFT);

        for (auto &&[i, input, text, pos, rect, menuId] : engine::ecs::Zipper(inputs, texts, positions, rectangles, menuIds)) {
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
                int id = static_cast<int>(menuId.getID());

                if (ACTIONS.contains(id)) {
                    for (int k = 0; k <= 100; ++k) {
                        auto physicalKey = static_cast<engine::enums::Key>(k);

                        if (this->_input->isKeyPressed(physicalKey)) {
                            engine::enums::Key logicalKey = graphic::utils::keyboard::getKey(physicalKey, this->_isAzerty);
                            std::string keyName = client::utils::keybindToString(logicalKey);

                            if (!keyName.empty()) {
                                value = keyName;
                            }
                        }
                    }
                } else {
                    if (this->_input->isKeyPressed(engine::enums::Key::BACKSPACE) && !value.empty()) {
                        value.pop_back();
                    }

                    if (this->_input->isKeyPressed(engine::enums::Key::SPACE) && value.size() < input.getMaxLen()) {
                        value += ' ';
                    }

                    for (int k = 32; k <= 96; ++k) {
                        auto physicalKey = static_cast<engine::enums::Key>(k);

                        if (this->_input->isKeyPressed(physicalKey) && value.size() < input.getMaxLen()) {
                            engine::enums::Key logicalKey = graphic::utils::keyboard::getKey(physicalKey, this->_isAzerty);
                            char c = graphic::utils::keyboard::toChar(logicalKey, isShiftDown);

                            if (c != 0) {
                                value += c;
                            }
                        }
                    }
                }

                input.setValue(value);
            }

            text.setText(input.getValue());
        }
    }
}
