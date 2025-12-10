/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** HitboxRenderingSystem
*/

#include "systems/HitboxRenderingSystem.hpp"

namespace graphic::systems
{
    HitboxRenderingSystem::HitboxRenderingSystem(std::shared_ptr<graphic::library::IRender> graphics) :
        _graphics(std::move(graphics))
    {
    }

    auto HitboxRenderingSystem::operator()([[maybe_unused]]Registry &r, SparseArray<Position> &positions, SparseArray<Collider> &colliders) -> void
    {
        engine::math::ColorRGBA debugColor(1.0f, 0.0f, 0.0f, 0.4f);

        for (auto &&[i, pos, hit] : engine::ecs::Zipper(positions, colliders)) {
            auto rect = this->_graphics->createRectangle(
                pos.getX() + colliders[i]->getXOffset(),
                pos.getY() + colliders[i]->getYOffset(),
                hit.getWidth(),
                hit.getHeight()
            );

            rect->draw(debugColor);
        }
    }
}
