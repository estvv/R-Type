/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ScrollSystem
*/

#include "systems/ScrollSystem.hpp"

namespace engine::systems
{
    auto ScrollSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Scroll> &scrolls) -> void
    {
        float dt = static_cast<float>(this->_timer.getSeconds());

        this->_timer.restart();
        for (auto &&[i, scroll] : engine::ecs::Zipper(scrolls)) {
            scroll.update(dt);
        }
    }
}
