/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpriteRenderingSystem
*/

#include "systems/SpriteRenderingSystem.hpp"

namespace graphic::systems
{
    SpriteRenderingSystem::SpriteRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto SpriteRenderingSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions,
                                           engine::ecs::SparseArray<graphic::components::Animation> &sprites, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                                           engine::ecs::SparseArray<engine::components::Scale> &scales) -> void
    {
        auto &rotations = registry.getComponents<graphic::components::Rotation>();

        for (auto &&[i, pos, spr, rect] : engine::ecs::Zipper(positions, sprites, rectangles)) {
            auto backgrounds = registry.getComponents<graphic::components::Background>();

            if (registry.entityHasComponent<graphic::components::Background>(backgrounds, i)) {
                continue;
            }

            float scaleFactor = 1.0F;
            static int frameCount = 0;
            frameCount++;

            if (registry.entityHasComponent<engine::components::Scale>(scales, i)) {
                scaleFactor = scales[i]->getFactor();
            }

            float angle = 0.0F;

            if (registry.entityHasComponent<graphic::components::Rotation>(rotations, i)) {
                angle = rotations[i]->getAngle();
            }

            if (i < rotations.size() && rotations[i]) {
                angle = rotations[i]->getAngle();
            }
            bool isVisible = true;

            if (spr.getCurrentState() == rtype::enums::STATE_TYPE::INVINCIBLE) {
                if ((frameCount / 5) % 2 == 0) {
                    isVisible = false;
                }
            }

            if (!isVisible) {
                continue;
            }

            auto srcX = spr.getCurrentX();
            auto srcY = spr.getCurrentY();
            auto srcW = spr.getWidth();
            auto srcH = spr.getHeight();

            auto destW = rect.getWidth() * scaleFactor;
            auto destH = rect.getHeight() * scaleFactor;
            auto destX = static_cast<float>(pos.getX());
            auto destY = static_cast<float>(pos.getY());

            float tileW = static_cast<float>(srcW) * scaleFactor;
            float tileH = static_cast<float>(srcH) * scaleFactor;

            if (tileW <= 0 || tileH <= 0)
                continue;

            // bool isTiling = (destW > tileW || destH > tileH);

            for (int currentY = 0; currentY < static_cast<int>(destH); currentY += static_cast<int>(tileH)) {
                for (int currentX = 0; currentX < static_cast<int>(destW); currentX += static_cast<int>(tileW)) {
                    float renderW = std::min(tileW, destW - static_cast<float>(currentX));
                    float renderH = std::min(tileH, destH - static_cast<float>(currentY));

                    float renderSrcW = renderW / scaleFactor;
                    float renderSrcH = renderH / scaleFactor;

                    // if (isTiling) {
                    //     static bool seed = false;

                    //     if (!seed) {
                    //         std::srand(static_cast<unsigned int>(std::time(nullptr)));
                    //         seed = true;
                    //     }
                    //     int variant = std::rand() % 4;

                    //     angle += static_cast<float>(variant * 90);
                    // }

                    this->_graphics->drawTexture(spr.getKey(), static_cast<int>(srcX), static_cast<int>(srcY), static_cast<int>(renderSrcW), static_cast<int>(renderSrcH),
                                                 static_cast<int>(destX + static_cast<float>(currentX)), static_cast<int>(destY + static_cast<float>(currentY)), static_cast<int>(renderW),
                                                 static_cast<int>(renderH), angle);
                }
            }
        }
    }
}
