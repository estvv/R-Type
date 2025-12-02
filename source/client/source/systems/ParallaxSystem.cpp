/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ParallaxSystem
*/

#include "systems/ParallaxSystem.hpp"

namespace client::systems
{
    void ParallaxSystem::operator()([[maybe_unused]] engine::ecs::Registry &r, engine::ecs::SparseArray<game::components::Position> &positions,
                                    engine::ecs::SparseArray<game::components::ParallaxLayer> &parallaxLayers)
    {
        for (size_t i = 0; i < positions.size(); i++) {
            if (positions[i] && parallaxLayers[i]) {
                auto &pos      = positions[i];
                auto &parallax = parallaxLayers[i];

                if (pos && parallax) {
                    pos->setX(pos->getX() - (parallax->getSpeed() * 0.1F));
                }
            }
        }
    }
}
