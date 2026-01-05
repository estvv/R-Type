/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CameraStartSystem
*/

#include "systems/CameraStartSystem.hpp"

namespace graphic::systems
{
    CameraStartSystem::CameraStartSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto CameraStartSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<graphic::components::Camera> &cameras, engine::ecs::SparseArray<engine::components::Position> &positions)
        -> void
    {
        for (auto &&[_, pos, cam] : engine::ecs::Zipper(positions, cameras)) {
            this->_graphics->beginMode2D(engine::math::Point2D<float>(pos.getX(), pos.getY()), cam.getOffset(), cam.getRotation(), cam.getZoom());
            break;
        }
    }
}
