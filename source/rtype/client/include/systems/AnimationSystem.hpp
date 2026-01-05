/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** AnimationSystem
*/

#pragma once
#include "components/Animation.hpp"
#include "components/Collider.hpp"
#include "components/Drawable.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "library/IRender.hpp"

namespace rtype::systems
{
    class AnimationSystem
    {
        public:
            using Registry = engine::ecs::Registry;
            using Collider = rtype::components::Collider;
            template <typename T>
            using SparseArray = engine::ecs::SparseArray<T>;

            /**
             * @brief Construct a new Animation System object
             */
            AnimationSystem() = default;

            /**
             * @brief Destroy the Animation System object
             */
            ~AnimationSystem() = default;

            /**
             * @brief Process animations and update their frames
             *
             * @param r The ECS registry
             * @param animation Sparse array of Animation components
             */
            auto operator()(Registry &r, SparseArray<rtype::components::Animation> &animations, SparseArray<graphic::components::Drawable> &drawables,
                            SparseArray<rtype::components::Collider> &colliders) -> void;

        private:
            /**
             * @brief Pointer to the graphics rendering interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
