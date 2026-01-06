/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** ScrollSystem
*/

#include "systems/ScrollSystem.hpp"

namespace engine::systems
{
    auto ScrollSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Scroll> &scrolls) -> void
    {
        for (auto &&[i, scroll] : engine::ecs::Zipper(scrolls)) {
            scroll.update(1);
        }
    }
}
