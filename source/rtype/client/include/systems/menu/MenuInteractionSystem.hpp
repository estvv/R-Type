/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** MenuInteractionSystem
*/

#pragma once

#include <memory>
#include <queue>

#include "components/Clickable.hpp"
#include "components/Hoverable.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "events/ui/UIActionEvent.hpp"
#include "library/IInput.hpp"
#include "managers/EventManager.hpp"

namespace client::systems
{
    class MenuInteractionSystem
    {
        public:
            /**
             * @brief Construct a new Menu Interaction System object
             *
             * @param input Shared pointer to the input library
             * @param eventManager Shared pointer to the EventManager to publish UI actions
             */
            MenuInteractionSystem(const std::shared_ptr<graphic::library::IInput> &input, const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Destroy the Menu Interaction System object
             */
            ~MenuInteractionSystem() = default;

            /**
             * @brief Process mouse clicks on clickable entities
             *
             * @param r The ECS registry
             * @param positions Sparse array of entity positions
             * @param clickables Sparse array of Clickable components
             * @param rectangles Sparse array of Rectangle components
             */
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<graphic::components::Clickable> &clickables,
                            engine::ecs::SparseArray<engine::components::Rectangle> &rectangles) -> void;

        private:
            /**
             * @brief Shared pointer to the input interface
             */
            std::shared_ptr<graphic::library::IInput> _input;

            /**
             * @brief Shared pointer to the event manager
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;
    };
}
