/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RectRenderingSystem
*/

#include "systems/RectRenderingSystem.hpp"

namespace graphic::systems
{
    RectRenderingSystem::RectRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    void RectRenderingSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions,
                                         engine::ecs::SparseArray<engine::components::Rectangle> &rectangles, engine::ecs::SparseArray<engine::components::Scale> &scales)
    {
        for (auto &&[i, pos, rect] : engine::ecs::Zipper(positions, rectangles)) {
            float scale = 1.0F;

            if (registry.entityHasComponent<engine::components::Scale>(scales, i)) {
                scale = scales[i]->getFactor();
            }

            float x = static_cast<float>(pos.getX());
            float y = static_cast<float>(pos.getY());
            float w = rect.getWidth() * scale;
            float h = rect.getHeight() * scale;

            this->_graphics->drawRectangle(x, y, w, h, engine::math::ColorRGBA(255, 0, 0, 100));
        }
    }
}
