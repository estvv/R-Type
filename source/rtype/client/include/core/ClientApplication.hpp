/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientApplication
*/

#pragma once

#include <atomic>
#include <iostream>

#include "application/IApplication.hpp"

#include "arguments/ArgumentParser.hpp"

#include "ecs/Registry.hpp"

#include "raylib/RaylibWrapper.hpp"

#include "managers/ComponentFactory.hpp"
#include "managers/EventManager.hpp"

#include "logger/Logger.hpp"

#include "network/Packet.hpp"
#include "network/handlers/ClientHandler.hpp"

#include "protocol/ClientProtocol.hpp"

#include "logic/RTypeLogic.hpp"

#include "systems/CollisionSystem.hpp"
#include "systems/HitboxRenderingSystem.hpp"
#include "systems/InputSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"
#include "systems/ParallaxSystem.hpp"
#include "systems/RenderingSystem.hpp"

#include "enums/GameAction.hpp"

#include "components/NetworkDriver.hpp"
#include "components/NetworkID.hpp"
#include "components/Scale.hpp"

#include "events/InputEvent.hpp"
#include "events/MoveEntityEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"

#include "events/Pack.hpp"
#include "events/Unpack.hpp"

#include "logic/ClientLogic.hpp"

#include "core/GameEngine.hpp"

#include "managers/AssetLoader.hpp"
#include "managers/ClientBinder.hpp"

#define W_WIDTH 768
#define W_HEIGHT 512
#define MAX_FPS 60

namespace client::core
{
    class ClientApplication : virtual public game::application::IApplication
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
            ClientApplication(const std::string &host, const std::string &port);

            /**
             * @brief Run the ClientApplication
             */
            auto run(void) -> void override;

            /**
             * @brief Initialize the ClientApplication
             */
            auto init(const std::string &configPath) -> void override;

        private:
            /**
             * @brief Bind all client components to the factory
             */
            auto _bindComponents(void) -> void override;

            /**
             * @brief Initialize configuration from JSON object
             *
             * @param clientConfig Configuration JSON object
             */
            auto _initConfig(const engine::config::JsonObject &clientConfig) -> void override;

            /**
             * @brief Register the systems of ECS
             */
            auto _setupSystems(void) -> void override;

            /**
             * @brief Setup the subscriber for network events
             */
            auto _setupSubscribers(void) -> void override;

            /**
             * @brief Setup the keybinds for inputs events
             */
            auto _setupKeybinds(const std::shared_ptr<engine::managers::EventManager> &eventManager) -> client::systems::InputSystem;

            /**
             * @brief Load assets from configuration
             *
             * @param clientConfig Configuration JSON object
             */
            auto _loadAssets(const engine::config::JsonObject &clientConfig) -> void;

            /**
             * @brief Spawn entities from configuration
             *
             * @param clientConfig Configuration JSON object
             */
            auto _spawnEntities(const engine::config::JsonObject &clientConfig) -> void override;

            /**
             * @brief Send a connect packet to the server
             */
            auto _sendConnectPacket(void) -> void;

            /**
             * @brief Flag to indicate if the application is running
             */
            std::atomic<bool> _isRunning;

            /**
             * @brief Game is disconnecting flag
             */
            bool _isDisconnecting;

            /**
             * @brief Network ID of the client
             */
            int _myNetworkID;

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

            /**
             * @brief Packet used for pinging the server
             */
            game::network::Packet _pingPacket;
    };
}
