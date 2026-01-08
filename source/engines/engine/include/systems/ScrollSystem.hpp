/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** ScrollSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "Timer.hpp"
#include "components/Scroll.hpp"

namespace engine::systems
{
    class ScrollSystem
    {
        public:
            /**
             * @brief Construct a new Scroll System object
             */
            ScrollSystem() = default;

            /**
             * @brief Destroy the Scroll System object
             */
            ~ScrollSystem() = default;

            /**
             * @brief Update the scrolling components in the registry
             *
             * @param registry The ECS registry containing entities and components
             * @param scrolls Sparse array of Scroll components
             */
            auto operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Scroll> &scrolls) -> void;

        private:
            /**
             * @brief Timer to track time between updates
             */
            engine::Timer _timer;
    };
}
