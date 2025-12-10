/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionSystem
*/

#include "systems/CollisionSystem.hpp"
#include <iostream>

namespace rtype::systems
{
    CollisionSystem::CollisionSystem(engine::core::Engine &eng) :
        _eng(eng)
    {
    }

    auto CollisionSystem::operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<rtype::components::Position> &pos, engine::ecs::SparseArray<rtype::components::Collider> &col) -> void
    {
        for (std::size_t i = 0; i < pos.size(); ++i) {
            if (!pos[i].has_value() || !col[i].has_value()) {
                continue;
            }

            auto &posA = pos[i].value();
            auto &colA = col[i].value();

            for (std::size_t j = i + 1; j < pos.size(); ++j) {
                if (!pos[j].has_value() || !col[j].has_value()) {
                    continue;
                }

                auto &posB = pos[j].value();
                auto &colB = col[j].value();

                if (this->_isColliding(posA, colA, posB, colB)) {
                    auto entityA = r.getEntity(i);
                    auto entityB = r.getEntity(j);

                    this->_eng.publish(rtype::events::CollisionEvent{entityA, entityB});
                }
            }
        }
    }

    auto CollisionSystem::_isColliding(const rtype::components::Position &posA, const rtype::components::Collider &colA, const rtype::components::Position &posB,
                                       const rtype::components::Collider &colB) -> bool
    {
        float leftA = posA.getX();
        float rightA = leftA + colA.getWidth();
        float topA = posA.getY();
        float bottomA = topA + colA.getHeight();

        float leftB = posB.getX();
        float rightB = leftB + colB.getWidth();
        float topB = posB.getY();
        float bottomB = topB + colB.getHeight();

        bool overlapX = leftA < rightB && rightA > leftB;
        bool overlapY = topA < bottomB && bottomA > topB;

        return overlapX && overlapY;
    }
}
