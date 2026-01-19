/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** PaddleSystem
*/

#pragma once

#include <memory>

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "library/IInput.hpp"

#include "enums/Key.hpp"

#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "wall_breaker/components/Paddle.hpp"

namespace wall_breaker::systems
{
    class PaddleSystem
    {
        public:
            /**
             * @brief Construct a new Paddle System object
             *
             * @param input Shared pointer to the input library
             */
            PaddleSystem(const std::shared_ptr<graphic::library::IInput> &input);

            /**
             * @brief Destroy the Paddle System object
             */
            ~PaddleSystem() = default;

            /**
             * @brief Update the paddle positions based on input
             *
             * @param registry The ECS registry
             * @param paddles Sparse array of Paddle components
             * @param positions Sparse array of Position components
             * @param rects Sparse array of Rectangle components
             */
            auto operator()(engine::ecs::Registry &, engine::ecs::SparseArray<wall_breaker::components::Paddle> &paddles, engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<engine::components::Rectangle> &rects) -> void;

        private:
            /**
             * @brief Shared pointer to the input library
             */
            std::shared_ptr<graphic::library::IInput> _input;
    };
}
