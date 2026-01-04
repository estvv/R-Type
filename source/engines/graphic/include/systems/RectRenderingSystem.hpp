/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RectRenderingSystem
*/

#pragma once

#include "components/Camera.hpp"
#include "components/Position.hpp"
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
    class RectRenderingSystem
    {
        public:
            /**
             * @brief Construct a new Game Rendering System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            RectRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Rendering System object
             */
            ~RectRenderingSystem() = default;

            /**
             * @brief Render drawable entities based on their positions
             *
             * @param r The ECS registry
             * @param positions Sparse array of Position components
             * @param scales Sparse array of Scale components
             */
            void operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<graphic::components::Camera> &cameras, engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<engine::components::Scale> &scales);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
