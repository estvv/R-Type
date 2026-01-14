/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** HighlightRenderingSystem.cpp
*/

#include "systems/HighlightRenderingSystem.hpp"

namespace graphic::systems
{
    HighlightRenderingSystem::HighlightRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto HighlightRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &positions,
                                              engine::ecs::SparseArray<engine::components::Rectangle> &rectangles, engine::ecs::SparseArray<graphic::components::Highlight> &highlights,
                                              engine::ecs::SparseArray<graphic::components::Hoverable> &hovers, engine::ecs::SparseArray<graphic::components::Focusable> &focus) -> void
    {
        for (auto &&[i, pos, rect, high] : engine::ecs::Zipper(positions, rectangles, highlights)) {
            if (!high.isEnabled()) {
                continue;
            }

            if ((hovers[i] && hovers[i]->isHovered()) || (focus[i] && focus[i]->isFocused())) {
                this->_graphics->drawRectangleLines(static_cast<float>(pos.getX()), static_cast<float>(pos.getY()), rect.getWidth(), rect.getHeight(), 2.0F, engine::math::DEFAULT_WHITE);
            }
        }
    }
}
