/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** HighlightRenderingSystem.hpp
*/

#pragma once

#include <memory>

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "library/IRender.hpp"

#include "components/Focusable.hpp"
#include "components/Highlight.hpp"
#include "components/Hoverable.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"

namespace graphic::systems
{
    class HighlightRenderingSystem
    {
        public:
            /**
             * @brief Construct a new Highlight Rendering System object
             *
             * @param graphics Shared pointer to the rendering interface
             */
            HighlightRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Highlight Rendering System object
             */
            ~HighlightRenderingSystem() = default;

            /**
             * @brief Draw highlights for entities based on their hover or focus state
             *
             * @param r The ECS registry
             * @param positions Sparse array of Position components
             * @param rectangles Sparse array of Rectangle components
             * @param highlights Sparse array of Highlight components
             * @param hovers Sparse array of Hoverable components
             * @param focus Sparse array of Focusable components
             */
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                            engine::ecs::SparseArray<graphic::components::Highlight> &highlights, engine::ecs::SparseArray<graphic::components::Hoverable> &hovers,
                            engine::ecs::SparseArray<graphic::components::Focusable> &focus) -> void;

        private:
            /**
             * @brief Shared pointer to the rendering interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
