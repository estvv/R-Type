/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** TextRenderingSystem
*/

#include "systems/TextRenderingSystem.hpp"

namespace graphic::systems
{
    TextRenderingSystem::TextRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto TextRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<graphic::components::Camera> &cameras, engine::ecs::SparseArray<engine::components::Position> &positions,
                                         engine::ecs::SparseArray<graphic::components::Text> &texts) -> void
    {
        bool cameraActive = false;
        auto cameraZipper = engine::ecs::Zipper(positions, cameras);
        auto it = cameraZipper.begin();

        if (it != cameraZipper.end()) {
            auto [_, pos, cam] = *it;

            this->_graphics->beginMode2D(engine::math::Point2D<float>(pos.getX(), pos.getY()), cam.getOffset(), cam.getRotation(), cam.getZoom());
            cameraActive = true;
        }

        if (!cameraActive) {
            this->_graphics->beginDrawing();
        }

        for (auto &&[_, pos, txt] : engine::ecs::Zipper(positions, texts)) {
            this->_graphics->drawText(txt.getText(), static_cast<int>(pos.getX()), static_cast<int>(pos.getY()) - 10, txt.getFontSize(), txt.getColor(), txt.getBackgroundColor());
        }

        if (cameraActive) {
            this->_graphics->endMode2D();
        }

        this->_graphics->endDrawing();
    }
}
