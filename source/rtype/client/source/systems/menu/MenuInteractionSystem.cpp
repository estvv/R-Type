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

    auto MenuInteractionSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &, engine::ecs::SparseArray<graphic::components::Clickable> &) -> void
    {
        // auto mousePos = _input->getMousePosition();
        // bool isClicked = _input->isMouseButtonPressed(0);

        // for (auto &&[i, p, click] : engine::ecs::Zipper(pos, clickables)) {
            // if (this->_checkCollision(mousePos, p, )) {
            //     if (isClicked) {
            //         _eventManager->publish<LobbyJoinEvent>({LOCAL, click.getCallback()});
            //     }
            // }
        // }
    }
}
