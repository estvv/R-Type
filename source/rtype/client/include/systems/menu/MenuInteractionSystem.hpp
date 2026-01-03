/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** MenuInteractionSystem
*/

#pragma once

#include <memory>

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "components/Position.hpp"
#include "components/Clickable.hpp"
#include "enums/Key.hpp"
#include "library/IInput.hpp"
#include "math/Vector2D.hpp"

#include "managers/EventManager.hpp"

namespace client::systems
{
    class MenuInteractionSystem
    {
        public:
            MenuInteractionSystem(const std::shared_ptr<graphic::library::IInput> &input, const std::shared_ptr<engine::managers::EventManager> &eventManager);
            ~MenuInteractionSystem() = default;

            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &pos, engine::ecs::SparseArray<graphic::components::Clickable> &clickables) -> void;

        private:
            // auto _checkCollision(const engine::math::Vector2D<float> &mousePos, const engine::components::Position &pos, const engine::math::Vector2D<float> &size) -> bool;

            std::shared_ptr<graphic::library::IInput> _input;
            std::shared_ptr<engine::managers::EventManager> _eventManager;
    };
}
