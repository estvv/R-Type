/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SpriteRenderingSystem
*/

#pragma once

#include "enums/States.hpp"

#include "components/Animation.hpp"
#include "components/Background.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Rotation.hpp"
#include "components/Scale.hpp"

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "library/IRender.hpp"

namespace graphic::systems
{
    /**
     * @brief System to handle rendering of drawable entities
     */
    class SpriteRenderingSystem
    {
        public:
            /**
             * @brief Construct a new Game Rendering System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            SpriteRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Rendering System object
             */
            ~SpriteRenderingSystem() = default;

            /**
             * @brief Render drawable entities based on their positions
             *
             * @param r The ECS registry
             * @param positions Sparse array of Position components
             * @param sprites Sparse array of Animation components
             * @param rectangles Sparse array of Rectangle components
             * @param scales Sparse array of Scale components
             */
            void operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<graphic::components::Animation> &sprites,
                            engine::ecs::SparseArray<engine::components::Rectangle> &rectangles, engine::ecs::SparseArray<engine::components::Scale> &scales,
                            engine::ecs::SparseArray<graphic::components::Rotation> &rotations);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
