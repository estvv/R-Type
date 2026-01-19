/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BackgroundRenderingSystem
*/

#pragma once

#include "components/Animation.hpp"
#include "components/Background.hpp"
#include "components/Parallax.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "library/IRender.hpp"

namespace graphic::systems
{
    /**
     * @brief System to handle rendering of drawable entities
     */
    class BackgroundRenderingSystem
    {
        public:
            /**
             * @brief Construct a new Game Rendering System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            BackgroundRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Rendering System object
             */
            ~BackgroundRenderingSystem() = default;

            /**
             * @brief Render drawable entities based on their positions
             *
             * @param r The ECS registry
             * @param positions Sparse array of Position components
             * @param sprites Sparse array of Drawable components
             * @param rectangles Sparse array of Rectangle components
             * @param backgrounds Sparse array of Background components
             * @param scales Sparse array of Scale components
             */
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<graphic::components::Animation> &sprites,
                            engine::ecs::SparseArray<engine::components::Rectangle> &rectangles, engine::ecs::SparseArray<graphic::components::Background> &backgrounds,
                            engine::ecs::SparseArray<engine::components::Scale> &scales) -> void;

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
