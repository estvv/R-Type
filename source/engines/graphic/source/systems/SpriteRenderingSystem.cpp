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
                                           engine::ecs::SparseArray<graphic::components::Animation> &sprites, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                                           engine::ecs::SparseArray<engine::components::Scale> &scales, engine::ecs::SparseArray<graphic::components::Rotation> &rotations) -> void
    {
        for (auto &&[i, pos, spr, rect, rot] : engine::ecs::Zipper(positions, sprites, rectangles, rotations)) {
        auto backgrounds = registry.getComponents<graphic::components::Background>();

        for (auto &&[i, pos, spr, rect] : engine::ecs::Zipper(positions, sprites, rectangles)) {
            float scaleFactor = 1.0F;
            static int frameCount = 0;
            frameCount++;

            if (registry.entityHasComponent<engine::components::Scale>(scales, i)) {
                scaleFactor = scales[i]->getFactor();
            }

            float angle = 0.0F;

            if (i < rotations.size() && rotations[i]) {
                angle = rotations[i]->getAngle();
            }

            bool isVisible = true;

            if (spr.getCurrentState() == graphic::components::STATE_TYPE::INVINCIBLE) {
                if ((frameCount / 5) % 2 == 0) {
                    isVisible = false;
                }
            }

            if (!isVisible) {
                continue;
            }

            auto srcX = spr.getCurrentX();
            auto srcY = spr.getCurrentY();
            auto width = spr.getWidth();
            auto height = spr.getHeight();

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

            float tileW = srcW * scaleFactor;
            float tileH = srcH * scaleFactor;

            if (tileW <= 0 || tileH <= 0)
                continue;

            for (int currentY = 0; currentY < static_cast<int>(destH); currentY += static_cast<int>(tileH)) {
                for (int currentX = 0; currentX < static_cast<int>(destW); currentX += static_cast<int>(tileW)) {
                    float renderW = std::min(tileW, destW - static_cast<float>(currentX));
                    float renderH = std::min(tileH, destH - static_cast<float>(currentY));

                    float renderSrcW = renderW / scaleFactor;
                    float renderSrcH = renderH / scaleFactor;

                    this->_graphics->drawTexture(spr.getKey(), static_cast<int>(srcX), static_cast<int>(srcY), static_cast<int>(renderSrcW), static_cast<int>(renderSrcH),
                                                 static_cast<int>(destX + static_cast<float>(currentX)), static_cast<int>(destY + static_cast<float>(currentY)), static_cast<int>(renderW),
                                                 static_cast<int>(renderH), static_cast<float>(angle));
                }
            }
        }
    }
}
