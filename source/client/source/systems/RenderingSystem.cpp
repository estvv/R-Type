/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RenderingSystem
*/

#include "systems/RenderingSystem.hpp"

namespace systems
{
    RenderingSystem::RenderingSystem(std::shared_ptr<renderer::IGraphic> graphics) :
        _graphics(std::move(graphics))
    {
    }

    void RenderingSystem::operator()(ecs::Registry &r, ecs::SparseArray<common::components::Position> &positions, ecs::SparseArray<components::Drawable> &sprites)
    {
        this->_graphics->clearBackground(0);
        this->_graphics->beginDrawing();

        for (auto &&[i, pos, spr] : ecs::Zipper(positions, sprites)) {
            this->_graphics->drawTexture(*spr.getTexture(), static_cast<int>(pos.getX()), static_cast<int>(pos.getY()), static_cast<int>(spr.getWidth()), static_cast<int>(spr.getHeight()));
        }

        this->_graphics->endDrawing();
    }
}
