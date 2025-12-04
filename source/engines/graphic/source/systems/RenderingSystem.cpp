/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RenderingSystem
*/

#include "systems/RenderingSystem.hpp"

namespace graphic::systems
{
    RenderingSystem::RenderingSystem(std::shared_ptr<graphic::library::IGraphic> graphics) :
        _graphics(std::move(graphics))
    {
    }

    void RenderingSystem::operator()(Registry &, SparseArray<Position> &positions, SparseArray<Drawable> &sprites)
    {
        this->_graphics->clearBackground(0);
        this->_graphics->beginDrawing();

        for (auto &&[i, pos, spr] : engine::ecs::Zipper(positions, sprites)) {
            this->_graphics->drawTexture(*spr.getTexture(), static_cast<int>(pos.getX()), static_cast<int>(pos.getY()), static_cast<int>(spr.getWidth()), static_cast<int>(spr.getHeight()));
        }

        this->_graphics->endDrawing();
    }
}
