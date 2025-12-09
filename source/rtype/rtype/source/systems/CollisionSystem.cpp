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
            if (!pos[i].has_value() || !col[i].has_value())
                continue;

            auto &posA = pos[i].value();
            auto &colA = col[i].value();

            for (std::size_t j = i + 1; j < pos.size(); ++j) {
                if (!pos[j].has_value() || !col[j].has_value())
                    continue;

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

    auto CollisionSystem::_isColliding(const rtype::components::Position &pos1, const rtype::components::Collider &col1, const rtype::components::Position &pos2,
                                       const rtype::components::Collider &col2) -> bool
    {
        float leftA   = pos1.getX();
        float rightA  = leftA + col1.getWidth();
        float topA    = pos1.getY();
        float bottomA = topA + col1.getHeight();

        float leftB   = pos2.getX();
        float rightB  = leftB + col2.getWidth();
        float topB    = pos2.getY();
        float bottomB = topB + col2.getHeight();

        bool overlapX = leftA < rightB && rightA > leftB;
        bool overlapY = topA < bottomB && bottomA > topB;

        return overlapX && overlapY;
    }
}
