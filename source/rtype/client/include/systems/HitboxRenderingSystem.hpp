/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** HitboxRenderingSystem
*/

#pragma once

#include "components/Hitbox.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "library/IRender.hpp"

namespace client::systems
{
    /**
     * @brief System to handle rendering of hitboxes
     */
    class HitboxRenderingSystem
    {
        public:
            /**
             * @brief Construct a new Hitbox Rendering System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            HitboxRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Hitbox Rendering System object
             */
            ~HitboxRenderingSystem() = default;

            /**
             * @brief Operator to render hitboxes
             *
             * @param registry The ECS registry
             * @param positions Sparse array of Position components
             * @param rectangles Sparse array of Rectangle components
             * @param hitboxes Sparse array of Hitbox components
             * @param scales Sparse array of Scale components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                            engine::ecs::SparseArray<rtype::components::Hitbox> &hitboxes, engine::ecs::SparseArray<engine::components::Scale> &scales) -> void;

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
