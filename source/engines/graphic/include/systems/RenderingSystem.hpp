/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RenderingSystem
*/

#pragma once

#include "components/Drawable.hpp"
#include "components/Position.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "graphic/library/IGraphic.hpp"

namespace graphic::systems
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
            using Position    = rtype::components::Position;
            using Drawable    = graphic::components::Drawable;

            /**
             * @brief Construct a new Rendering System object
             *
             * @param graphics Shared pointer to the IGraphic interface
             */
            RenderingSystem(std::shared_ptr<graphic::library::IGraphic> graphics);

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
             */
            void operator()(Registry &r, SparseArray<Position> &positions, SparseArray<Drawable> &sprites);

        private:
            /**
             * @brief Shared pointer to the IGraphic interface
             */
            std::shared_ptr<graphic::library::IGraphic> _graphics;
    };
}
