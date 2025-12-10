/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** HitboxRenderingSystem
*/

#pragma once

#include "library/IRender.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "ecs/SparseArray.hpp"
#include "components/Position.hpp"
#include "components/Collider.hpp"

namespace graphic::systems
{
    class HitboxRenderingSystem {
        public:
            using Registry = engine::ecs::Registry;
            using Position = rtype::components::Position;
            using Collider = rtype::components::Collider;
            template<typename T>
            using SparseArray = engine::ecs::SparseArray<T>;

            HitboxRenderingSystem(std::shared_ptr<graphic::library::IRender> graphics);
            ~HitboxRenderingSystem() = default;

            auto operator()(Registry &r, SparseArray<Position> &positions, SparseArray<Collider> &colliders) -> void;

        private:
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
