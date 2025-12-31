/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** AnimationSystem
*/

#pragma once
#include "components/Animation.hpp"
#include "components/Drawable.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "raylib/RaylibRender.hpp"

namespace rtype::systems
{
    class AnimationSystem
    {
        public:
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
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<rtype::components::Animation> &animations, engine::ecs::SparseArray<graphic::components::Drawable> &drawables) -> void;
    };
}
