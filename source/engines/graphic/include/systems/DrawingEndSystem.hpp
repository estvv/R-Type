/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DrawingEndSystem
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
    class DrawingEndSystem
    {
        public:
            /**
             * @brief Construct a new End Drawing System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            DrawingEndSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the End Drawing System object
             */
            ~DrawingEndSystem() = default;

            /**
             * @brief End the drawing process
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
