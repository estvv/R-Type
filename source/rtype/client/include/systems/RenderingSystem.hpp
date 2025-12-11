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
            using Registry = engine::ecs::Registry;
            template <typename T>
            using SparseArray = engine::ecs::SparseArray<T>;
            using Position = rtype::components::Position;
            using Drawable = graphic::components::Drawable;
            using Camera = graphic::components::Camera;
            using Text = graphic::components::Text;
            using Scale = game::components::Scale;

            /**
             * @brief Construct a new Rendering System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            RenderingSystem(std::shared_ptr<graphic::library::IRender> graphics);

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
            void operator()(Registry &r, SparseArray<Position> &positions, SparseArray<Drawable> &sprites, SparseArray<Text> &texts, SparseArray<Camera> &cameras, SparseArray<Scale> &scales);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
