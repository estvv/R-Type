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
            using Registry = engine::ecs::Registry;
            using Position = rtype::components::Position;
            using Collider = rtype::components::Collider;
            template <typename T>
            using SparseArray = engine::ecs::SparseArray<T>;

            /**
             * @brief Construct a new Hitbox Rendering System object
             *
             * @param graphics The graphics library wrapper
             */
            HitboxRenderingSystem(std::shared_ptr<graphic::library::IRender> graphics);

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
            auto operator()(Registry &r, SparseArray<Position> &positions, SparseArray<Collider> &colliders) -> void;

        private:
            /**
             * @brief The graphics library wrapper
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
