/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClearScreenSystem
*/

#include "systems/ClearScreenSystem.hpp"

namespace graphic::systems
{
    ClearScreenSystem::ClearScreenSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto ClearScreenSystem::operator()(engine::ecs::Registry &) -> void
    {
        this->_graphics->beginDrawing();
        this->_graphics->clearBackground(engine::math::DEFAULT_GRAY);
        this->_graphics->endDrawing();
    }
}
