/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ParallaxSystem
*/

#pragma once

#include "components/ParallaxLayer.hpp"
#include "components/Position.hpp"
#include "ecs/Registry.hpp"

namespace graphic::systems
{
    class ParallaxSystem
    {
        public:
            /**
             * @brief Construct a new Parallax System object
             *
             */
            ParallaxSystem() = default;

            /**
             * @brief Destroy the Parallax System object
             *
             */
            ~ParallaxSystem() = default;

            /**
             * @brief Process parallax layers and update their positions
             *
             * @param r The ECS registry
             * @param positions Sparse array of Position components
             * @param layers Sparse array of ParallaxLayer components
             */
            void operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<rtype::components::Position> &positions, engine::ecs::SparseArray<rtype::components::ParallaxLayer> &parallaxLayers);

        protected:
        private:
    };
}
