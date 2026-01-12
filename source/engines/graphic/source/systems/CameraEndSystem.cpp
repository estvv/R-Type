/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CameraEndSystem
*/

#include "systems/CameraEndSystem.hpp"

namespace graphic::systems
{
    CameraEndSystem::CameraEndSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto CameraEndSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<graphic::components::Camera> &cameras) -> void
    {
        auto zipper = engine::ecs::Zipper(cameras);
        if (zipper.begin() != zipper.end()) {
            this->_graphics->endMode2D();
        }
    }
}
