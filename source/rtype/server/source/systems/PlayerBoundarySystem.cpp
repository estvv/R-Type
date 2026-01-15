/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PlayerBoundarySystem
*/

#include "systems/PlayerBoundarySystem.hpp"

namespace server::systems
{
    void PlayerBoundarySystem::operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<engine::components::Rectangle> &rects,
                                          engine::ecs::SparseArray<rtype::components::Controllable> &controllables)
    {
        float minX = 0;
        float maxX = 1920;
        float minY = 0;
        float maxY = 1080;

        auto &scrolls = r.getComponents<engine::components::Scroll>();
        auto &viewports = r.getComponents<engine::components::Viewport>();

        for (std::size_t i = 0; i < viewports.size(); i++) {
            if (viewports[i]) {
                if (i < scrolls.size() && scrolls[i]) {
                    minX = scrolls[i]->getOffset();
                }
                maxX = minX + viewports[i]->getWidth();
                maxY = viewports[i]->getHeight();
                break;
            }
        }

        for (auto &&[i, pos, ctrl] : engine::ecs::Zipper(positions, controllables)) {
            float w = 0.0F;
            float h = 0.0F;

            if (i < rects.size() && rects[i]) {
                w = static_cast<float>(rects[i]->getWidth());
                h = static_cast<float>(rects[i]->getHeight());
            }

            if (pos.getX() < static_cast<uint16_t>(minX)) {
                pos.setX(static_cast<uint16_t>(minX));
            }

            if (pos.getX() > static_cast<uint16_t>(maxX - w)) {
                pos.setX(static_cast<uint16_t>(maxX - w));
            }

            if (pos.getY() < static_cast<uint16_t>(minY)) {
                pos.setY(static_cast<uint16_t>(minY));
            }

            if (pos.getY() > static_cast<uint16_t>(maxY - h)) {
                pos.setY(static_cast<uint16_t>(maxY - h));
            }
        }
    }
}
