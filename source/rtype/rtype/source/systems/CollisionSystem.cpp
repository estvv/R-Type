/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionSystem
*/

#include "systems/CollisionSystem.hpp"

namespace rtype::systems
{
    CollisionSystem::CollisionSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _eventManager(eventManager)
    {
    }

    auto CollisionSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &pos, engine::ecs::SparseArray<rtype::components::Collider> &col,
                                     engine::ecs::SparseArray<game::components::NetworkID> &netIds, engine::ecs::SparseArray<engine::components::Scale> &scales) -> void
    {
        for (auto &&[i, posA, colA, netIdA, scaleA] : engine::ecs::Zipper(pos, col, netIds, scales)) {
            for (auto &&[j, posB, colB, netIdB, scaleB] : engine::ecs::Zipper(pos, col, netIds, scales)) {
                if (i >= j)
                    continue;

                if (this->_isColliding(posA.getPosition(), colA, scaleA.getFactor(), posB.getPosition(), colB, scaleB.getFactor())) {
                    // this->_eventManager->publish<rtype::events::EntityCollisionEvent>({rtype::enums::EventOrigin::LOCAL, netIdA.getID(), netIdB.getID()});
                }
            }
        }
    }

    auto CollisionSystem::_isColliding(const engine::components::Position &posA, const rtype::components::Collider &colA, float scaleA, const engine::components::Position &posB,
                                       const rtype::components::Collider &colB, float scaleB) -> bool
    {
        float leftA = static_cast<float>(posA.getX()) + (colA.getXOffset() * scaleA);
        float rightA = leftA + (colA.getWidth() * scaleA);
        float topA = static_cast<float>(posA.getY()) + (colA.getYOffset() * scaleA);
        float bottomA = topA + (colA.getHeight() * scaleA);

        float leftB = static_cast<float>(posB.getX()) + (colB.getXOffset() * scaleB);
        float rightB = leftB + (colB.getWidth() * scaleB);
        float topB = static_cast<float>(posB.getY()) + (colB.getYOffset() * scaleB);
        float bottomB = topB + (colB.getHeight() * scaleB);

        bool overlapX = leftA < rightB && rightA > leftB;
        bool overlapY = topA < bottomB && bottomA > topB;

        return overlapX && overlapY;
    }
}
