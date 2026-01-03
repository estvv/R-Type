/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** HitboxRenderingSystem
*/

#pragma once

#include "components/Collider.hpp"
#include "components/Position.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "library/IRender.hpp"

namespace graphic::systems
{
    class HitboxRenderingSystem
    {
        public:
            /**
             * @brief Construct a new Hitbox Rendering System object
             *
             * @param graphics The graphics library wrapper
             */
            HitboxRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Hitbox Rendering System object
             */
            ~HitboxRenderingSystem() = default;

            /**
             * @brief Render hitboxes for entities with Position and Collider components
             *
             * @param r The ECS registry
             * @param positions SparseArray of Position components
             * @param colliders SparseArray of Collider components
             */
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Collider> &colliders) -> void;

        private:
            /**
             * @brief The graphics library wrapper
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
