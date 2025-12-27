/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ParallaxSystem
*/

#include "systems/ParallaxSystem.hpp"

namespace client::systems
{
    void ParallaxSystem::operator()([[maybe_unused]] engine::ecs::Registry &r, engine::ecs::SparseArray<rtype::components::Position> &positions,
                                    engine::ecs::SparseArray<rtype::components::ParallaxLayer> &parallaxLayers)
    {
        for (size_t i = 0; i < positions.size(); i++) {
            if (positions[i] && parallaxLayers[i]) {
                auto &pos = positions[i];
                auto &parallax = parallaxLayers[i];

                if (pos && parallax) {
                    pos->setX(pos->getX() - static_cast<uint16_t>(parallax->getSpeed() * 0.1F));
                }
            }
        }
    }
}
