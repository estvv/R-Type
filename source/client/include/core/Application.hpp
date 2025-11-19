/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Application
*/

#pragma once

#include "arguments/ArgumentParser.hpp"
#include "enums/Key.hpp"
#include "renderer/Asset.hpp"
#include "renderer/raylib/textures/RaylibTextureFactory.hpp"
#include "renderer/raylib/RaylibWrapper.hpp"
#include "systems/RenderingSystem.hpp"
#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"

#define W_WIDTH 1920
#define W_HEIGHT 1080
#define MAX_FPS 60

namespace core
{
    class Application
    {
        public:
            /**
             * @brief Construct a new Application object
             *
             * @param ac Argument count
             * @param av Argument vector
             */
            Application(int ac, char **av);

            /**
             * @brief Destroy the Application object
             */
            ~Application() = default;

            /**
             * @brief Run the application
             */
            auto run(void) -> void;

        private:
            /**
             * @brief Initialize the libraries (Raylib, etc.)
             */
            auto _initLibs(void) -> void;

            /**
             * @brief Initialize the components of ECS
             */
            auto _registerComponents(void) -> void;

            /**
             * @brief Register the systems of ECS
             */
            auto _registerSystems(void) -> void;

            /**
             * @brief Load initial assets (Menu, Player, etc.)
             */
            auto _loadAssets(void) -> void;

            ecs::Registry _registry;
            std::shared_ptr<renderer::raylib::RaylibWrapper> _wrapper;
            std::unique_ptr<renderer::raylib::textures::RaylibTextureFactory> _textureFactory;
    };
}
