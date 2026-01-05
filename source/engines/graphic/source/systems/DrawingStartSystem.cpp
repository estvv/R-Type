/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DrawingStartSystem
*/

#include "systems/DrawingStartSystem.hpp"

namespace graphic::systems
{
    DrawingStartSystem::DrawingStartSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto DrawingStartSystem::operator()(engine::ecs::Registry &) -> void
    {
        this->_graphics->beginDrawing();
    }
}
