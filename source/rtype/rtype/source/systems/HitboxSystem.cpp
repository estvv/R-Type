/*
** EPITECH PROJECT, 2026
** r-type
** File description:
** HitboxSystem
*/

#include "systems/HitboxSystem.hpp"

namespace rtype::systems
{
    HitboxSystem::HitboxSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _eventManager(eventManager)
    {
    }

    auto HitboxSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Hitbox> &hitboxes,
                                  engine::ecs::SparseArray<engine::components::Scale> &scales) -> void
    {
        auto &netIds = registry.getComponents<game::components::NetworkID>();
        auto &rectangles = registry.getComponents<engine::components::Rectangle>();
        std::vector<std::pair<uint32_t, uint32_t>> collisions;

        for (auto &&[i, posA, hitboxA, rectA] : engine::ecs::Zipper(positions, hitboxes, rectangles)) {
            for (auto &&[j, posB, hitboxB, rectB] : engine::ecs::Zipper(positions, hitboxes, rectangles)) {
                if (i >= j) {
                    continue;
                }

                float scaleA = 1.0F;
                if (registry.entityHasComponent<engine::components::Scale>(scales, i))
                    scaleA = scales[i]->getFactor();

                float scaleB = 1.0F;
                if (registry.entityHasComponent<engine::components::Scale>(scales, j))
                    scaleB = scales[j]->getFactor();

                if (this->_isColliding(posA, hitboxA, rectA, scaleA, posB, hitboxB, rectB, scaleB)) {
                    if (hitboxA.collidesWith(hitboxB.getType()) && hitboxB.collidesWith(hitboxA.getType())) {
                        collisions.emplace_back(netIds[i]->getID(), netIds[j]->getID());
                    }
                }
            }
        }

        for (const auto &[id1, id2] : collisions) {
            this->_eventManager->publish<rtype::events::EntityCollisionEvent>({rtype::enums::EventOrigin::LOCAL, id1, id2});
        }
    }

    auto HitboxSystem::_isColliding(const engine::components::Position &posA, const rtype::components::Hitbox &hitboxA, const engine::components::Rectangle &rectA, float scaleA,
                                    const engine::components::Position &posB, const rtype::components::Hitbox &hitboxB, const engine::components::Rectangle &rectB, float scaleB) -> bool
    {
        float leftA = static_cast<float>(posA.getX()) + (hitboxA.getLeftMargin() * scaleA);
        float topA = static_cast<float>(posA.getY()) + (hitboxA.getTopMargin() * scaleA);

        float widthA = (rectA.getWidth() - hitboxA.getRightMargin() - hitboxA.getLeftMargin()) * scaleA;
        float heightA = (rectA.getHeight() - hitboxA.getBottomMargin() - hitboxA.getTopMargin()) * scaleA;

        float rightA = leftA + widthA;
        float bottomA = topA + heightA;

        float leftB = static_cast<float>(posB.getX()) + (hitboxB.getLeftMargin() * scaleB);
        float topB = static_cast<float>(posB.getY()) + (hitboxB.getTopMargin() * scaleB);

        float widthB = (rectB.getWidth() - hitboxB.getRightMargin() - hitboxB.getLeftMargin()) * scaleB;
        float heightB = (rectB.getHeight() - hitboxB.getBottomMargin() - hitboxB.getTopMargin()) * scaleB;

        float rightB = leftB + widthB;
        float bottomB = topB + heightB;

        bool overlapX = leftA < rightB && rightA > leftB;
        bool overlapY = topA < bottomB && bottomA > topB;

        return overlapX && overlapY;
    }
}
