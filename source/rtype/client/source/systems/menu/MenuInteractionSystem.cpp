/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** MenuInteractionSystem
*/

#include "systems/menu/MenuInteractionSystem.hpp"

namespace client::systems
{
    MenuInteractionSystem::MenuInteractionSystem(const std::shared_ptr<graphic::library::IInput> &input, const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _input(input), _eventManager(eventManager)
    {
    }

    auto MenuInteractionSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &positions,
                                           engine::ecs::SparseArray<graphic::components::Clickable> &clickables, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles) -> void
    {
        auto mousePos = this->_input->getMousePosition();

        for (auto &&[i, pos, click, rect] : engine::ecs::Zipper(positions, clickables, rectangles)) {
            float x = static_cast<float>(pos.getX());
            float y = static_cast<float>(pos.getY());
            float w = rect.getWidth();
            float h = rect.getHeight();

            if ((mousePos.getX() >= x && mousePos.getX() <= x + w && mousePos.getY() >= y && mousePos.getY() <= y + h) && this->_input->isMouseButtonPressed(0)) {
                this->_eventManager->publish<rtype::events::UIActionEvent>(rtype::events::UIActionEvent(rtype::enums::EventOrigin::LOCAL, click.getCallback()));
            }
        }
    }
}
