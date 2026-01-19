/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** HUDRenderingSystem.hpp
*/

#pragma once

#include <memory>

#include "enums/EntityType.hpp"

#include "math/ColorRGBA.hpp"

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "library/IRender.hpp"

#include "components/Latency.hpp"
#include "components/Life.hpp"
#include "components/NetworkID.hpp"
#include "components/Text.hpp"
#include "components/Type.hpp"

namespace client::systems
{
    class HUDRenderingSystem
    {
        public:
            /**
             * @brief Construct a new HUDRenderingSystem object
             *
             * @param graphics Shared pointer to the IRender interface used for drawing operations
             */
            HUDRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the HUDRenderingSystem object
             */
            ~HUDRenderingSystem() = default;

            /**
             * @brief Execute the HUD rendering logic
             *
             * @param registry The ECS registry
             * @param lives Sparse array of Life components (contains health data)
             * @param texts Sparse array of Text components (contains player names)
             * @param types Sparse array of Type components (used to filter players)
             * @param netIds Sparse array of NetworkID components
             * @param latencies Sparse array of Latency components
             */
            void operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<rtype::components::Life> &lives, engine::ecs::SparseArray<engine::components::Text> &texts,
                            engine::ecs::SparseArray<rtype::components::Type> &types, engine::ecs::SparseArray<game::components::NetworkID> &netIds,
                            engine::ecs::SparseArray<rtype::components::Latency> &latencies);

        private:
            /**
             * @brief Shared pointer to the rendering interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
