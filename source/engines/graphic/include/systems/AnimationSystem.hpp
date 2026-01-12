/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** AnimationSystem
*/

#pragma once
#include "components/Animation.hpp"
#include "components/Drawable.hpp"
#include "components/Rectangle.hpp"

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "library/IRender.hpp"

namespace graphic::systems
{
    class AnimationSystem
    {
        public:
            using Registry = engine::ecs::Registry;
            using Animation = graphic::components::Animation;
            using Drawable = graphic::components::Drawable;
            using Rectangle = engine::components::Rectangle;

            template <typename T>
            using SparseArray = engine::ecs::SparseArray<T>;

            /**
             * @brief Construct a new Animation System object
             *
             * @param graphics Pointer to the graphics rendering interface
             */
            AnimationSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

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
            auto operator()(Registry &r, SparseArray<Animation> &animations, SparseArray<Drawable> &drawables, SparseArray<Rectangle> &rectangles) -> void;

        private:
            /**
             * @brief Pointer to the graphics rendering interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
