/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientApplication
*/

#pragma once

#include <iostream>
#include "arguments/ArgumentParser.hpp"

#include "ecs/Registry.hpp"

#include "raylib/RaylibWrapper.hpp"

#include "managers/ComponentFactory.hpp"

#include "logger/Logger.hpp"

#include "network/Packet.hpp"
#include "network/handlers/ClientHandler.hpp"

#include "protocol/ClientProtocol.hpp"

#include "systems/InputSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"
#include "systems/ParallaxSystem.hpp"
#include "systems/RenderingSystem.hpp"

#include "components/NetworkDriver.hpp"

#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"

#include "core/GameEngine.hpp"

#include "managers/AssetLoader.hpp"
#include "managers/ClientBinder.hpp"

#define W_WIDTH 768
#define W_HEIGHT 512
#define MAX_FPS 60

namespace client::core
{
    class ClientApplication
    {
        public:
            /**
             * @brief Type aliases for network components
             */
            using ClientDriver = game::components::NetworkDriver<game::network::handlers::CLIENT_RECV_BUFFER_SIZE>;

            /**
             * @brief Type alias for the client receive system
             */
            using ClientReceiveSystem = game::systems::NetworkReceiveSystem<rtype::protocol::OpCode, game::network::handlers::CLIENT_RECV_BUFFER_SIZE>;

            /**
             * @brief Construct a new ClientApplication object
             *
             * @param ac Argument count
             * @param av Argument vector
             */
            ClientApplication(const std::string &host, const std::string &port, const std::string &configPath);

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
             * @brief Register the systems of ECS
             */
            auto _setupSystems(void) -> void;

            /**
             * @brief Setup the network systems and event handlers
             */
            auto _setupNetwork(void) -> void;

            /**
             * @brief Game engine instance
             */
            std::unique_ptr<game::core::GameEngine> _gameEngine;

            /**
             * @brief Shared pointer to the graphic wrapper
             */
            std::shared_ptr<graphic::raylib::RaylibWrapper> _wrapper;

            /**
             * @brief Shared pointer to the network client
             */
            std::shared_ptr<::game::network::handlers::ClientHandler> _client;
    };
}
