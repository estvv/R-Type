/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** TextRenderingSystem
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

namespace graphic::systems
{
    /**
     * @brief System to handle rendering of drawable entities
     */
    class TextRenderingSystem
    {
        public:
            /**
             * @brief Construct a new Game Rendering System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            TextRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Rendering System object
             */
            ~TextRenderingSystem() = default;

            /**
             * @brief Process renderable entities
             *
             * @param r The ECS registry
             * @param cameras Sparse array of Camera components
             * @param positions Sparse array of Position components
             * @param texts Sparse array of Text components
             */
            void operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<graphic::components::Camera> &cameras, engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<graphic::components::Text> &texts);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
