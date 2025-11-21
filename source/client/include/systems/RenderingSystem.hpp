/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RenderingSystem
*/

#pragma once

#include "components/Drawable.hpp"
#include "components/Position.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "interfaces/renderer/IGraphic.hpp"

namespace systems
{
    class RenderingSystem
    {
        public:
            RenderingSystem(std::shared_ptr<renderer::IGraphic> graphics);

            void operator()(ecs::Registry &r, ecs::SparseArray<components::Position> &positions, ecs::SparseArray<components::Drawable> &sprites);

        private:
            std::shared_ptr<renderer::IGraphic> _graphics;
    };
}
