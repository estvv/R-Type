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

    void RenderingSystem::operator()(Registry &, SparseArray<Position> &positions, SparseArray<Drawable> &sprites)
    {
        this->_graphics->clearBackground(0);
        this->_graphics->beginDrawing();

        for (auto &&[i, pos, spr] : engine::ecs::Zipper(positions, sprites)) {
            int x = static_cast<int>(pos.getX());
            int y = static_cast<int>(pos.getY());
            int w = static_cast<int>(spr.getWidth());
            int h = static_cast<int>(spr.getHeight());

            this->_graphics->drawTexture(spr.getKey(), x, y, w, h);
        }

        this->_graphics->endDrawing();
    }
}
