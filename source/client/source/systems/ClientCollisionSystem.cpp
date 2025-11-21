/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ClientCollisionSystem
*/

#include "systems/ClientCollisionSystem.hpp"

namespace systems
{
    void ClientCollisionSystem::operator()(ecs::Registry &r, ecs::SparseArray<components::Position> &positions, ecs::SparseArray<components::Collider> &colliders,
                                           ecs::SparseArray<components::Controllable> &controllers)
    {
        for (auto [playerIdx, playerPos, playerCol, _] : ecs::Zipper(positions, colliders, controllers)) {
            for (auto [otherIdx, otherPos, otherCol] : ecs::Zipper(positions, colliders)) {
                if (playerIdx == otherIdx) {
                    continue;
                }

                // TODO: Vérifier si c'est un MUR (car on ne bloque pas sur les monstres)

                if (maths::checkAABB(playerPos, playerCol, otherPos, otherCol)) {
                    // resolveOverlap(playerPos, otherPos); //! à implémenter plus tard, le but c'est de ne pas traverser les murs
                }
            }
        }
    }
}
