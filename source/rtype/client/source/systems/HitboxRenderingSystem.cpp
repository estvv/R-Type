/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** HitboxRenderingSystem
*/

#include "systems/HitboxRenderingSystem.hpp"

namespace client::systems
{
    HitboxRenderingSystem::HitboxRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto HitboxRenderingSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions,
                                           engine::ecs::SparseArray<engine::components::Rectangle> &rectangles, engine::ecs::SparseArray<rtype::components::Hitbox> &hitboxes,
                                           engine::ecs::SparseArray<engine::components::Scale> &scales) -> void
    {
        for (auto &&[i, pos, rect, hitbox] : engine::ecs::Zipper(positions, rectangles, hitboxes)) {
            float scale = 1.0F;

            if (registry.entityHasComponent<engine::components::Scale>(scales, i)) {
                scale = scales[i]->getFactor();
            }

            float x = static_cast<float>(pos.getX()) + (hitbox.getLeftMargin() * scale);
            float y = static_cast<float>(pos.getY()) + (hitbox.getTopMargin() * scale);
            float w = (rect.getWidth() - hitbox.getRightMargin() - hitbox.getLeftMargin()) * scale;
            float h = (rect.getHeight() - hitbox.getBottomMargin() - hitbox.getTopMargin()) * scale;

            this->_graphics->drawRectangle(x, y, w, h, engine::math::ColorRGBA(0, 0, 255, 100));
        }
    }
}
