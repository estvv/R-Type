/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RectRenderingSystem
*/

#include "systems/RectRenderingSystem.hpp"

namespace graphic::systems
{
    RectRenderingSystem::RectRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto RectRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &, engine::ecs::SparseArray<engine::components::Scale> &) -> void
    {
    }
}
