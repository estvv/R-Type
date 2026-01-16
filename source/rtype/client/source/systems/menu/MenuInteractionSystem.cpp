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

    auto MenuInteractionSystem::operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions,
                                           engine::ecs::SparseArray<graphic::components::Clickable> &clickables, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles) -> void
    {
        auto mousePos = this->_input->getMousePosition();
        auto &hovers = r.getComponents<graphic::components::Hoverable>();

        std::queue<rtype::events::UIActionEvent> eventsToPublish;

        for (auto &&[i, pos, click, rect] : engine::ecs::Zipper(positions, clickables, rectangles)) {
            bool isHovered = (mousePos.getX() >= (float)pos.getX() && mousePos.getX() <= (float)pos.getX() + rect.getWidth() && mousePos.getY() >= (float)pos.getY() &&
                                mousePos.getY() <= (float)pos.getY() + rect.getHeight());

            if (hovers[i]) {
                hovers[i]->setHovered(isHovered);
            }

            if (isHovered && this->_input->isMouseButtonPressed(0)) {
                eventsToPublish.push(rtype::events::UIActionEvent(rtype::enums::EventOrigin::LOCAL, click.getCallback()));
            }
        }

        while (!eventsToPublish.empty()) {
            this->_eventManager->publish<rtype::events::UIActionEvent>(eventsToPublish.front());
            eventsToPublish.pop();
        }
    }
}
