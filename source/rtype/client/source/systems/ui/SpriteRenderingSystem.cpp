/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpriteRenderingSystem
*/

#include "systems/game/SpriteRenderingSystem.hpp"

namespace client::systems
{
    SpriteRenderingSystem::SpriteRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto SpriteRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<graphic::components::Drawable> &sprites, engine::ecs::SparseArray<graphic::components::Camera> &cameras, engine::ecs::SparseArray<engine::components::Scale> &scales) -> void
    {
        this->_graphics->clearBackground(engine::math::DEFAULT_GRAY);

        bool cameraActive = false;

        for (auto &&[_, pos, cam] : engine::ecs::Zipper(positions, cameras)) {
            this->_graphics->beginMode2D(
                engine::math::Point2D<float>(pos.getX(), pos.getY()),
                cam.getOffset(),
                cam.getRotation(),
                cam.getZoom()
            );
            cameraActive = true;
            break;
        }

        if (!cameraActive) {
            this->_graphics->beginDrawing();
        }

        for (auto &&[i, pos, spr] : engine::ecs::Zipper(positions, sprites)) {
            float scaleFactor = 1.0F;

            if (i < scales.size() && scales[i].has_value()) {
                scaleFactor = scales[i]->getFactor();
            }

            float srcX = spr.getX();
            float srcY = spr.getY();
            float srcW = spr.getWidth();
            float srcH = spr.getHeight();

            float destX = pos.getX();
            float destY = pos.getY();
            float destW = srcW * scaleFactor;
            float destH = srcH * scaleFactor;

            this->_graphics->drawTexture(spr.getKey(), static_cast<int>(srcX), static_cast<int>(srcY), static_cast<int>(srcW), static_cast<int>(srcH), static_cast<int>(destX), static_cast<int>(destY), static_cast<int>(destW), static_cast<int>(destH));
        }

        if (cameraActive) {
            this->_graphics->endMode2D();
        }

        this->_graphics->endDrawing();
    }
}
