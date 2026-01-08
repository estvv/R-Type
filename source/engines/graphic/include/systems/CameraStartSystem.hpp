/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CameraStartSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "components/Camera.hpp"
#include "components/Position.hpp"
#include "components/Scroll.hpp"

#include "library/IRender.hpp"

namespace graphic::systems
{
    /**
     * @brief System to handle the camera start process
     */
    class CameraStartSystem
    {
        public:
            /**
             * @brief Construct a new Camera Start System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            CameraStartSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Camera Start System object
             */
            ~CameraStartSystem() = default;

            /**
             * @brief Update the camera
             *
             * @param r The ECS registry
             */
            void operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<graphic::components::Camera> &cameras, engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<engine::components::Scroll> &scrolls);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
