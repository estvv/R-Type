/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClearScreenSystem
*/

#pragma once

#include "math/ColorRGBA.hpp"

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "library/IRender.hpp"

namespace graphic::systems
{
    /**
     * @brief System to handle clearing the screen
     */
    class ClearScreenSystem
    {
        public:
            /**
             * @brief Construct a new Clear Screen System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            ClearScreenSystem(const std::shared_ptr<graphic::library::IRender> &graphics, engine::math::ColorRGBA color = engine::math::DEFAULT_GRAY);

            /**
             * @brief Destroy the Clear Screen System objec²t
             */
            ~ClearScreenSystem() = default;

            /**
             * @brief Clear the screen
             *
             * @param r The ECS registry
             */
            void operator()(engine::ecs::Registry &r);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;

            /**
             * @brief Color for background
             */
            engine::math::ColorRGBA _color;
    };
}
