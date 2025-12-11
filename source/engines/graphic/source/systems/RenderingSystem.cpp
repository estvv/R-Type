/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RenderingSystem
*/

#include "systems/RenderingSystem.hpp"

namespace graphic::systems
{
    RenderingSystem::RenderingSystem(std::shared_ptr<graphic::library::IRender> graphics) :
        _graphics(std::move(graphics))
    {
    }

    void RenderingSystem::operator()(Registry &, SparseArray<Position> &positions, SparseArray<Drawable> &sprites, SparseArray<Text> &texts, SparseArray<Camera> &cameras)
    {
        this->_graphics->clearBackground(engine::math::DEFAULT_MAGENTA);

        bool cameraActive = false;

        for (auto &&[i, pos, cam] : engine::ecs::Zipper(positions, cameras)) {
            this->_graphics->beginMode2D(pos.getPos(), cam.getOffset(), cam.getRotation(), cam.getZoom());
            cameraActive = true;
            break;
        }

        if (!cameraActive) {
            this->_graphics->beginDrawing();
        }

        for (auto &&[i, pos, spr] : engine::ecs::Zipper(positions, sprites)) {
            int x = static_cast<int>(pos.getX());
            int y = static_cast<int>(pos.getY());
            int w = static_cast<int>(spr.getWidth());
            int h = static_cast<int>(spr.getHeight());

            this->_graphics->drawTexture(spr.getKey(), x, y, w, h);
        }

        for (auto &&[i, pos, txt] : engine::ecs::Zipper(positions, texts)) {
            this->_graphics->drawText(txt.getText(), static_cast<int>(pos.getX()), static_cast<int>(pos.getY()) - 10, txt.getFontSize(), txt.getColor(), txt.getBackgroundColor());
        }

        if (cameraActive) {
            this->_graphics->endMode2D();
        }

        this->_graphics->endDrawing();
    }
}
