/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DrawingStartSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "library/IRender.hpp"

namespace graphic::systems
{
    /**
     * @brief System to handle ending the drawing process
     */
    class DrawingStartSystem
    {
        public:
            /**
             * @brief Construct a new Start Drawing System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            DrawingStartSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Start Drawing System object
             */
            ~DrawingStartSystem() = default;

            /**
             * @brief Start the drawing process
             *
             * @param r The ECS registry
             */
            void operator()(engine::ecs::Registry &r);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
