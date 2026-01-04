/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** TextRenderingSystem
*/

#include "systems/TextRenderingSystem.hpp"

namespace graphic::systems
{
    TextRenderingSystem::TextRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto TextRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<graphic::components::Text> &texts) -> void
    {
        for (auto &&[_, pos, txt] : engine::ecs::Zipper(positions, texts)) {
            this->_graphics->drawText(txt.getText(), static_cast<int>(pos.getX()), static_cast<int>(pos.getY()) - 10, txt.getFontSize(), txt.getColor(), txt.getBackgroundColor());
        }
    }
}
