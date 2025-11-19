/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RenderingSystem
*/

#pragma once

#include "interfaces/renderer/IGraphic.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "components/Position.hpp"
#include "components/Drawable.hpp"
#include "ecs/Zipper.hpp"

namespace systems
{
    class RenderingSystem
    {
        public:
            RenderingSystem(std::shared_ptr<renderer::IGraphic> graphics);

            void operator()(ecs::Registry &r, ecs::SparseArray<common::components::Position> &positions, ecs::SparseArray<components::Drawable> &sprites);

        private:
            std::shared_ptr<renderer::IGraphic> _graphics;
    };
}
