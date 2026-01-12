/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpriteRenderingSystem
*/

#include "systems/SpriteRenderingSystem.hpp"
#include <algorithm>

namespace graphic::systems
{
    SpriteRenderingSystem::SpriteRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto SpriteRenderingSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions,
                                           engine::ecs::SparseArray<graphic::components::Drawable> &sprites, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                                           engine::ecs::SparseArray<engine::components::Scale> &scales) -> void
    {
        auto backgrounds = registry.getComponents<graphic::components::Background>();

        for (auto &&[i, pos, spr, rect] : engine::ecs::Zipper(positions, sprites, rectangles)) {
            float scaleFactor = 1.0F;

            if (registry.entityHasComponent<engine::components::Scale>(scales, i)) {
                scaleFactor = scales[i]->getFactor();
            }

            if (registry.entityHasComponent<graphic::components::Background>(backgrounds, i)) {
                continue;
            }

            auto srcX = spr.getX();
            auto srcY = spr.getY();
            auto srcW = spr.getWidth();
            auto srcH = spr.getHeight();

            auto destW = rect.getWidth() * scaleFactor;
            auto destH = rect.getHeight() * scaleFactor;
            auto destX = static_cast<float>(pos.getX());
            auto destY = static_cast<float>(pos.getY());

            // Tiling Logic
            float tileW = srcW * scaleFactor;
            float tileH = srcH * scaleFactor;

            // Avoid infinite loops if texture has 0 dimensions
            if (tileW <= 0 || tileH <= 0) continue;

            for (float currentY = 0; currentY < destH; currentY += tileH) {
                for (float currentX = 0; currentX < destW; currentX += tileW) {
                    // Calculate render size for this tile (clip if it exceeds destination)
                    float renderW = std::min(tileW, destW - currentX);
                    float renderH = std::min(tileH, destH - currentY);

                    // Adjust source size to match the clipped render size (avoids stretching/squashing)
                    float renderSrcW = renderW / scaleFactor;
                    float renderSrcH = renderH / scaleFactor;

                    this->_graphics->drawTexture(
                        spr.getKey(),
                        static_cast<int>(srcX), static_cast<int>(srcY),
                        static_cast<int>(renderSrcW), static_cast<int>(renderSrcH),
                        static_cast<int>(destX + currentX), static_cast<int>(destY + currentY),
                        static_cast<int>(renderW), static_cast<int>(renderH)
                    );
                }
            }
        }
    }
}