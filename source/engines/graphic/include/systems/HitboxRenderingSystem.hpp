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

            HitboxRenderingSystem(std::shared_ptr<graphic::library::IRender> graphics);
            ~HitboxRenderingSystem() = default;

            auto operator()(Registry &r, SparseArray<Position> &positions, SparseArray<Collider> &colliders) -> void;

        private:
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
