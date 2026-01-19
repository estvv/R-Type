/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** CameraEndSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "components/Camera.hpp"

#include "library/IRender.hpp"

namespace graphic::systems
{
    /**
     * @brief System to handle the camera end process
     */
    class CameraEndSystem
    {
        public:
            /**
             * @brief Construct a new Camera End System object
             *
             * @param graphics Shared pointer to the IRender interface
             */
            CameraEndSystem(const std::shared_ptr<graphic::library::IRender> &graphics);

            /**
             * @brief Destroy the Camera End System object
             */
            ~CameraEndSystem() = default;

            /**
             * @brief Update the camera
             *
             * @param r The ECS registry
             */
            void operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<graphic::components::Camera> &cameras);

        private:
            /**
             * @brief Shared pointer to the IRender interface
             */
            std::shared_ptr<graphic::library::IRender> _graphics;
    };
}
