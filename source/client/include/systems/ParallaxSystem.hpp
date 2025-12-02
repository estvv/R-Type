/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ParallaxSystem
*/

#pragma once
#include "components/ParallaxLayer.hpp"
#include "components/Position.hpp"
#include "ecs/Registry.hpp"

namespace systems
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
            void operator()(ecs::Registry &r, ecs::SparseArray<components::Position> &positions, ecs::SparseArray<components::ParallaxLayer> &parallaxLayers);

        protected:
        private:
    };
}
