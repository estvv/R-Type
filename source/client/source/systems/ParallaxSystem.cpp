/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ParallaxSystem
*/

#include "systems/ParallaxSystem.hpp"

namespace systems
{
    ParallaxSystem::ParallaxSystem()
    {
    }

    void ParallaxSystem::operator()([[maybe_unused]] ecs::Registry &r, ecs::SparseArray<components::Position> &positions, ecs::SparseArray<components::ParallaxLayer> &parallaxLayers)
    {
        for (size_t i = 0; i < positions.size(); ++i) {
            if (positions[i] && parallaxLayers[i]) {
                auto &pos      = positions[i];
                auto &parallax = parallaxLayers[i];

                pos->setX(pos->getX() - parallax->getSpeed() * 0.1f);
            }
        }
    }
}
