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

    auto TextRenderingSystem::operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<graphic::components::Text> &texts)
        -> void
    {
        auto &rects = r.getComponents<engine::components::Rectangle>();

        for (auto &&[i, pos, txt] : engine::ecs::Zipper(positions, texts)) {
            float x = static_cast<float>(pos.getX());
            float y = static_cast<float>(pos.getY());

            if (r.entityHasComponent<engine::components::Rectangle>(rects, i)) {
                auto textSize = this->_graphics->getTextSize(txt.getText(), txt.getFontSize());

                x += (rects[i]->getWidth() / 2.0F) - (textSize.getX() / 2.0F);
                y += (rects[i]->getHeight() / 2.0F) - (textSize.getY() / 2.0F);
            }

            this->_graphics->drawText(txt.getText(), static_cast<int>(x), static_cast<int>(y), txt.getFontSize(), txt.getColor(), txt.getBackgroundColor());
        }
    }
}
