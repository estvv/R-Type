/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ScoreboardRenderingSystem.hpp
*/

#pragma once

#include <memory>

#include "components/PlayerStats.hpp"
#include "components/Type.hpp"
#include "components/Viewport.hpp"

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "enums/EntityType.hpp"

#include "library/IRender.hpp"

namespace client::systems
{
    class ScoreboardRenderingSystem
    {
        public:
            /**
             * @brief Construct a new Scoreboard Rendering System object
             *
             * @param graphics The graphics library used for rendering
             */
            ScoreboardRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Scoreboard Rendering System object
             */
            ~ScoreboardRenderingSystem() = default;

            /**
             * @brief Render the scoreboard on the screen
             * @param registry The ECS registry
             * @param stats The sparse array containing player statistics
             * @param types The sparse array containing entity types
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<rtype::components::PlayerStats> &stats, engine::ecs::SparseArray<rtype::components::Type> &types) -> void;

        private:
            /**
             * @brief The graphics library
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
