/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ClientApplication
*/

#pragma once

#include <iostream>
#include "arguments/ArgumentParser.hpp"
#include "ecs/Registry.hpp"
#include "enums/Key.hpp"
#include "logger/Logger.hpp"
#include "network/Client.hpp"
#include "network/Packet.hpp"
#include "renderer/Asset.hpp"
#include "renderer/raylib/RaylibWrapper.hpp"
#include "renderer/raylib/textures/RaylibTextureFactory.hpp"
#include "systems/ClientCollisionSystem.hpp"
#include "systems/InputSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/RenderingSystem.hpp"

#define W_WIDTH 768
#define W_HEIGHT 512
#define MAX_FPS 60

namespace core
{
    class ClientApplication
    {
        public:
            /**
             * @brief Construct a new ClientApplication object
             *
             * @param ac Argument count
             * @param av Argument vector
             */
            ClientApplication(const std::string &host, const std::string &port);

            /**
             * @brief Destroy the ClientApplication object
             */
            ~ClientApplication() = default;

            /**
             * @brief Run the ClientApplication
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

            /**
             * @brief The ECS registry
             */
            ecs::Registry _registry;

            /**
             * @brief Shared pointer to the Raylib wrapper
             */
            std::shared_ptr<renderer::raylib::RaylibWrapper> _wrapper;

            /**
             * @brief Unique pointer to the Raylib texture factory
             */
            std::unique_ptr<renderer::raylib::textures::RaylibTextureFactory> _textureFactory;

            /**
             * @brief Shared pointer to the network client
             */
            std::shared_ptr<network::Client> _client;
    };
}
