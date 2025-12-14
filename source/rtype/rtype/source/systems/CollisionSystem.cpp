/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionSystem
*/

#include "systems/CollisionSystem.hpp"

namespace rtype::systems
{
    CollisionSystem::CollisionSystem(engine::core::Engine &eng) :
        _eng(&eng)
    {
    }

    auto CollisionSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<Position> &pos, engine::ecs::SparseArray<Collider> &col,
                                     engine::ecs::SparseArray<game::components::NetworkID> &netIds) -> void
    {
        for (auto &&[i, posA, colA, netIdA] : engine::ecs::Zipper(pos, col, netIds)) {
            for (auto &&[j, posB, colB, netIdB] : engine::ecs::Zipper(pos, col, netIds)) {
                if (i >= j)
                    continue;

                if (this->_isColliding(posA.getPos(), colA, posB.getPos(), colB)) {
                    this->_eng->getEventManager()->publish<rtype::events::CollisionEvent>({rtype::events::EventOrigin::LOCAL, netIdA.getID(), netIdB.getID()});
                }
            }
        }
    }

    auto CollisionSystem::_isColliding(const Position &posA, const Collider &colA, const Position &posB, const Collider &colB) -> bool
    {
        float leftA = posA.getX() + colA.getXOffset();
        float rightA = leftA + colA.getWidth();
        float topA = posA.getY() + colA.getYOffset();
        float bottomA = topA + colA.getHeight();

        float leftB = posB.getX() + colB.getXOffset();
        float rightB = leftB + colB.getWidth();
        float topB = posB.getY() + colB.getYOffset();
        float bottomB = topB + colB.getHeight();

        bool overlapX = leftA < rightB && rightA > leftB;
        bool overlapY = topA < bottomB && bottomA > topB;

        return overlapX && overlapY;
    }
}
