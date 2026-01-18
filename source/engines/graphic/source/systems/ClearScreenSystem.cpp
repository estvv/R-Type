/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClearScreenSystem
*/

#include "systems/ClearScreenSystem.hpp"

namespace graphic::systems
{
    ClearScreenSystem::ClearScreenSystem(const std::shared_ptr<graphic::library::IRender> &graphics, engine::math::ColorRGBA color) :
        _graphics(graphics), _color(color)
    {
    }

    auto ClearScreenSystem::operator()(engine::ecs::Registry &) -> void
    {
        this->_graphics->clearBackground(this->_color);
    }
}
