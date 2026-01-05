/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RenderingSystem
*/

#pragma once

#include "components/Camera.hpp"
#include "components/Drawable.hpp"
#include "components/Position.hpp"
#include "components/Scale.hpp"
#include "components/Text.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "library/IRender.hpp"

namespace client::systems
{
    /**
     * @brief System to handle rendering of drawable entities
     */
    class RenderingSystem
    {
        public:
            /**
             * @brief Construct a new Rendering System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            RenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Rendering System object
             */
            ~RenderingSystem() = default;

            /**
             * @brief Render drawable entities based on their positions
             *
             * @param r The ECS registry
             * @param positions Sparse array of Position components
             * @param sprites Sparse array of Drawable components
             * @param texts Sparse array of Text components
             */
            void operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<graphic::components::Drawable> &sprites,
                            engine::ecs::SparseArray<graphic::components::Text> &texts, engine::ecs::SparseArray<graphic::components::Camera> &cameras,
                            engine::ecs::SparseArray<engine::components::Scale> &scales);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
