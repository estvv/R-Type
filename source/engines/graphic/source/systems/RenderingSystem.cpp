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

    void RenderingSystem::operator()(Registry &, SparseArray<Position> &positions, SparseArray<Drawable> &sprites, SparseArray<Camera> &cameras)
    {
        this->_graphics->clearBackground(0);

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

        if (cameraActive) {
            this->_graphics->endMode2D();
        }
        this->_graphics->endDrawing();
    }
}
