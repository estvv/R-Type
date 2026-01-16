/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DrawingEndSystem
*/

#include "systems/DrawingEndSystem.hpp"

namespace graphic::systems
{
    DrawingEndSystem::DrawingEndSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto DrawingEndSystem::operator()(engine::ecs::Registry &) -> void
    {
        this->_graphics->endDrawing();
    }
}
