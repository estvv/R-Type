/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RenderingSystem
*/

#include "systems/RenderingSystem.hpp"

namespace client::systems
{
    RenderingSystem::RenderingSystem(std::shared_ptr<graphic::library::IRender> graphics) :
        _graphics(std::move(graphics))
    {
    }

    void RenderingSystem::operator()(Registry &, SparseArray<Position> &positions, SparseArray<Drawable> &sprites, SparseArray<Text> &texts, SparseArray<Camera> &cameras, SparseArray<Scale> &scales)
    {
        this->_graphics->clearBackground(engine::math::DEFAULT_GRAY);

        bool cameraActive = false;

        auto cameraZipper = engine::ecs::Zipper(positions, cameras);
        auto it = cameraZipper.begin();

        if (it != cameraZipper.end()) {
            auto [_, pos, cam] = *it;
            this->_graphics->beginMode2D(engine::math::Point2D<float>(pos.getX(), pos.getY()), cam.getOffset(), cam.getRotation(), cam.getZoom());
            cameraActive = true;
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

            this->_graphics->drawTexture(spr.getKey(), (int)srcX, (int)srcY, (int)srcW, (int)srcH, (int)destX, (int)destY, (int)destW, (int)destH);
        }

        for (auto &&[_, pos, txt] : engine::ecs::Zipper(positions, texts)) {
            this->_graphics->drawText(txt.getText(), static_cast<int>(pos.getX()), static_cast<int>(pos.getY()) - 10, txt.getFontSize(), txt.getColor(), txt.getBackgroundColor());
        }

        if (cameraActive) {
            this->_graphics->endMode2D();
        }

        this->_graphics->endDrawing();
    }
}
