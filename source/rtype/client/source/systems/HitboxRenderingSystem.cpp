/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** HitboxRenderingSystem
*/

#include "systems/HitboxRenderingSystem.hpp"

namespace graphic::systems
{
    HitboxRenderingSystem::HitboxRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto HitboxRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Collider> &colliders)
        -> void
    {
        engine::math::ColorRGBA debugColor(1.0F, 0.0F, 0.0F, 0.4F);

        for (auto &&[i, pos, hit] : engine::ecs::Zipper(positions, colliders)) {
            auto rect = this->_graphics->createRectangle(static_cast<float>(pos.getX()) + colliders[i]->getXOffset(), static_cast<float>(pos.getY()) + colliders[i]->getYOffset(), hit.getWidth(),
                                                         hit.getHeight());

            rect->draw(debugColor);
        }
    }
}
