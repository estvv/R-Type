/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BackgroundRenderingSystem
*/

#include "systems/BackgroundRenderingSystem.hpp"

namespace graphic::systems
{
    BackgroundRenderingSystem::BackgroundRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto BackgroundRenderingSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions,
                                               engine::ecs::SparseArray<graphic::components::Animation> &sprites, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                                               engine::ecs::SparseArray<graphic::components::Background> &backgrounds, engine::ecs::SparseArray<engine::components::Scale> &scales) -> void
    {
        for (auto &&[i, pos, spr, rect, _] : engine::ecs::Zipper(positions, sprites, rectangles, backgrounds)) {
            float scaleFactor = 1.0F;

            if (registry.entityHasComponent<engine::components::Scale>(scales, i)) {
                scaleFactor = scales[i]->getFactor();
            }

            auto srcX = spr.getCurrentX();
            auto srcY = spr.getCurrentY();
            auto width = spr.getWidth();
            auto height = spr.getHeight();

            auto destW = rect.getWidth() * scaleFactor;
            auto destH = rect.getHeight() * scaleFactor;
            auto destX = static_cast<float>(pos.getX());
            auto destY = static_cast<float>(pos.getY());

            this->_graphics->drawTexture(spr.getKey(), static_cast<int>(srcX), static_cast<int>(srcY), static_cast<int>(width), static_cast<int>(height), static_cast<int>(destX),
                                         static_cast<int>(destY), static_cast<int>(destW), static_cast<int>(destH), 0.0F);
        }
    }
}
