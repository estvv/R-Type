/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** PlayerBoundarySystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "components/Controllable.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scroll.hpp"
#include "components/Viewport.hpp"

namespace server::systems
{
    class PlayerBoundarySystem
    {
        public:
            /**
             * @brief Construct a new Player Boundary System object
             */
            PlayerBoundarySystem() = default;

            /**
             * @brief Destroy the Player Boundary System object
             */
            ~PlayerBoundarySystem() = default;

            /**
             * @brief Update the Player Boundary System
             *
             * @param r The ECS registry
             * @param positions The Position components sparse array
             * @param rects The Rectangle components sparse array
             * @param controllables The Controllable components sparse array
             */
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<engine::components::Rectangle> &rects,
                            engine::ecs::SparseArray<rtype::components::Controllable> &controllables) -> void;
    };
}
