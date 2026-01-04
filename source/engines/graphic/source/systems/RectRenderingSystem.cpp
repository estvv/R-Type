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

    auto RectRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<graphic::components::Camera> &cameras, engine::ecs::SparseArray<engine::components::Position> &positions,
                                         engine::ecs::SparseArray<engine::components::Scale> &) -> void
    {
        bool cameraActive = false;

        this->_graphics->beginDrawing();

        for (auto &&[_, pos, cam] : engine::ecs::Zipper(positions, cameras)) {
            this->_graphics->beginMode2D(engine::math::Point2D<float>(pos.getX(), pos.getY()), cam.getOffset(), cam.getRotation(), cam.getZoom());
            cameraActive = true;
            break;
        }

        if (cameraActive) {
            this->_graphics->endMode2D();
        }

        this->_graphics->endDrawing();
    }
}
