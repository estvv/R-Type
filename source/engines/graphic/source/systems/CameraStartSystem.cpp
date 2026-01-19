/*
** EPITECH PROJECT, 2026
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

    auto CameraStartSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<graphic::components::Camera> &cameras, engine::ecs::SparseArray<engine::components::Position> &positions,
                                       engine::ecs::SparseArray<engine::components::Scroll> &scrolls) -> void
    {
        auto zipper = engine::ecs::Zipper(positions, cameras, scrolls);
        auto it = zipper.begin();
        if (it != zipper.end()) {
            auto &&[_, pos, cam, scroll] = *it;
            pos.setX(static_cast<int16_t>(scroll.getOffset()));
            this->_graphics->beginMode2D(engine::math::Point2D<float>(static_cast<float>(pos.getX()), static_cast<float>(pos.getY())), cam.getOffset(), cam.getRotation(), cam.getZoom());
        }
    }
}
