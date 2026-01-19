/*
** EPITECH PROJECT, 2026
** Pong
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
#include "pong/components/Paddle.hpp"

namespace pong::systems
{
    class PaddleSystem
    {
        public:
            /**
             * @brief Construct a new Paddle System object
             *
             * @param input Shared pointer to the input system
             */
            PaddleSystem(const std::shared_ptr<graphic::library::IInput> &input);

            /**
             * @brief Update the paddles positions based on input
             *
             * @param registry The ECS registry
             * @param paddles Sparse array of Paddle components
             * @param positions Sparse array of Position components
             */
            auto operator()(engine::ecs::Registry &, engine::ecs::SparseArray<pong::components::Paddle> &paddles, engine::ecs::SparseArray<engine::components::Position> &positions) -> void;

        private:
            /**
             * @brief Shared pointer to the input system
             */
            std::shared_ptr<graphic::library::IInput> _input;
    };
}
