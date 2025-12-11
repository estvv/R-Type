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
        this->_graphics->clearBackground(engine::math::DEFAULT_MAGENTA);

        bool cameraActive = false;

        for (auto &&[_, pos, cam] : engine::ecs::Zipper(positions, cameras)) {
            this->_graphics->beginMode2D(pos.getPos(), cam.getOffset(), cam.getRotation(), cam.getZoom());
            cameraActive = true;
            break;
        }

        if (!cameraActive) {
            this->_graphics->beginDrawing();
        }

        for (auto &&[i, pos, spr] : engine::ecs::Zipper(positions, sprites)) {
            if (i < scales.size() && scales[i].has_value()) {
                float scaleFactor = scales[i]->getFactor();

                float srcX = spr.getX();
                float srcY = spr.getY();
                float srcW = spr.getWidth();
                float srcH = spr.getHeight();

                float destX = pos.getX();
                float destY = pos.getY();
                float destW = srcW * scaleFactor;
                float destH = srcH * scaleFactor;

                this->_graphics->drawTexture(spr.getKey(), (int)srcX, (int)srcY, (int)srcW, (int)srcH, (int)destX, (int)destY, (int)destW, (int)destH);
            } else {
                int x = static_cast<int>(pos.getX());
                int y = static_cast<int>(pos.getY());
                int w = static_cast<int>(spr.getWidth());
                int h = static_cast<int>(spr.getHeight());

                this->_graphics->drawTexture(spr.getKey(), x, y, w, h);
            }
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
