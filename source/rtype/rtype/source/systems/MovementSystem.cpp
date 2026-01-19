/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"
#include "components/Controllable.hpp"
#include "components/Hitbox.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Scroll.hpp"
#include "components/Viewport.hpp"

#include <iostream>

namespace rtype::systems
{
    auto MovementSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &pos, engine::ecs::SparseArray<game::components::Velocity> &vel,
                                    engine::ecs::SparseArray<engine::components::State> &states) -> void
    {
        float dt = static_cast<float>(this->_timer.getSeconds());
        this->_timer.restart();

        float minX = 0;
        float maxX = 0;
        float minY = 0;
        float maxY = 0;
        bool worldFound = false;

        auto &scrolls = registry.getComponents<engine::components::Scroll>();
        auto &viewports = registry.getComponents<engine::components::Viewport>();
        auto &controllables = registry.getComponents<rtype::components::Controllable>();
        auto &rectangles = registry.getComponents<engine::components::Rectangle>();
        auto &scales = registry.getComponents<engine::components::Scale>();
        auto &hitboxes = registry.getComponents<rtype::components::Hitbox>();

        auto zipper = engine::ecs::Zipper(scrolls, viewports);
        auto it = zipper.begin();
        if (it != zipper.end()) {
            auto &&[_, scroll, viewport] = *it;
            minX = scroll.getOffset();
            maxX = minX + viewport.getWidth();
            minY = 0;
            maxY = viewport.getHeight();
            worldFound = true;
        }

        for (auto &&[i, p, v] : engine::ecs::Zipper(pos, vel)) {
            float newX = static_cast<float>(p.getX()) + (static_cast<float>(v.getVx()) * dt);
            float newY = static_cast<float>(p.getY()) + (static_cast<float>(v.getVy()) * dt);

            if (i < states.size() && states[i]) {
                if (v.getVx() != 0 || v.getVy() != 0) {
                    states[i]->setNewState(rtype::enums::STATE_TYPE::MOVING);
                } else {
                    states[i]->setNewState(rtype::enums::STATE_TYPE::DEFAULT);
                }
            }

            if (worldFound && registry.entityHasComponent<rtype::components::Controllable>(controllables, i)) {
                float scale = 1.0F;

                if (registry.entityHasComponent<engine::components::Scale>(scales, i)) {
                    scale = scales[i]->getFactor();
                }

                if (registry.entityHasComponent<rtype::components::Hitbox>(hitboxes, i) && registry.entityHasComponent<engine::components::Rectangle>(rectangles, i)) {
                    float leftMargin = hitboxes[i]->getLeftMargin() * scale;
                    float rightMargin = hitboxes[i]->getRightMargin() * scale;
                    float topMargin = hitboxes[i]->getTopMargin() * scale;
                    float bottomMargin = hitboxes[i]->getBottomMargin() * scale;
                    float rectWidth = rectangles[i]->getWidth() * scale;
                    float rectHeight = rectangles[i]->getHeight() * scale;

                    if (newX + leftMargin < minX) {
                        newX = minX - leftMargin;
                    }
                    if (newX + rectWidth - rightMargin > maxX) {
                        newX = maxX - (rectWidth - rightMargin);
                    }
                    if (newY + topMargin < minY) {
                        newY = minY - topMargin;
                    }
                    if (newY + rectHeight - bottomMargin > maxY) {
                        newY = maxY - (rectHeight - bottomMargin);
                    }
                } else if (registry.entityHasComponent<engine::components::Rectangle>(rectangles, i)) {
                    float width = rectangles[i]->getWidth() * scale;
                    float height = rectangles[i]->getHeight() * scale;

                    if (newX < minX) {
                        newX = minX;
                    }
                    if (newX + width > maxX) {
                        newX = maxX - width;
                    }
                    if (newY < minY) {
                        newY = minY;
                    }
                    if (newY + height > maxY) {
                        newY = maxY - height;
                    }
                }
            }

            p.setX(static_cast<int16_t>(std::round(newX)));
            p.setY(static_cast<int16_t>(std::round(newY)));
        }
    }
}
