/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientApplication
*/

#pragma once

#include <iostream>
#include "arguments/ArgumentParser.hpp"
#include "components/Drop.hpp"
#include "components/Hitbox.hpp"
#include "components/Life.hpp"
#include "components/NetworkDriver.hpp"
#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"
#include "network/Packet.hpp"
#include "network/handlers/ClientHandler.hpp"
#include "protocol/ClientProtocol.hpp"
#include "renderer/Asset.hpp"
#include "renderer/raylib/RaylibWrapper.hpp"
#include "renderer/raylib/textures/RaylibTextureFactory.hpp"
#include "systems/ClientCollisionSystem.hpp"
#include "systems/InputSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"
#include "systems/RenderingSystem.hpp"

#include "components/ParallaxLayer.hpp"
#include "events/types/PingEventType.hpp"
#include "events/types/PongEventType.hpp"
#include "game/MapManager.hpp"
#include "managers/EventManager.hpp"
#include "systems/ParallaxSystem.hpp"

#define W_WIDTH 768
#define W_HEIGHT 512
#define MAX_FPS 60

namespace core
{
    class ClientApplication
    {
        public:
            using ClientDriver        = components::NetworkDriver<network::handlers::CLIENT_RECV_BUFFER_SIZE>;
            using ClientReceiveSystem = systems::NetworkReceiveSystem<network::handlers::CLIENT_RECV_BUFFER_SIZE>;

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

            auto _spawnEntities(void) -> void;

            /**
             * @brief Load initial assets (Menu, Player, etc.)
             */
            auto _loadAssets(void) -> void;

            /**
             * @brief Load the background from the map data
             *
             * @param bg Background data
             */
            auto _loadBackground(const game::Background &bg, const game::ScreenSize &screen) -> void;

            /**
             * @brief Load the level from a file
             *
             * @param filepath Path to the level file
             */
            auto _loadLevel(const std::string &filepath) -> void;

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
            std::shared_ptr<network::handlers::ClientHandler> _client;

            /**
             * @brief Shared pointer to the event manager
             */
            std::shared_ptr<managers::EventManager> _eventManager;

            /**
             * @brief The Map Manager
             *
             */
            game::MapManager _mapManager;
    };
}
