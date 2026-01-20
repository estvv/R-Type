/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientApplication
*/

#pragma once

#include <atomic>
#include <csignal>
#include <iostream>

#include "application/IApplication.hpp"

#include "arguments/ArgumentParser.hpp"

#include "ecs/Registry.hpp"

#include "raylib/RaylibWrapper.hpp"

#include "managers/ClientSetup.hpp"
#include "managers/ComponentFactory.hpp"
#include "managers/EventManager.hpp"

#include "logger/Logger.hpp"

#include "protocol/ClientProtocol.hpp"

#include "logic/RTypeLogic.hpp"

#include "enums/GameAction.hpp"

#include "components/NetworkDriver.hpp"
#include "components/NetworkID.hpp"
#include "components/Scale.hpp"

#include "events/Events.hpp"

#include "logic/ClientLogic.hpp"

#include "core/GameEngine.hpp"

#include "managers/AssetLoader.hpp"
#include "managers/ClientBinder.hpp"
#include "managers/SceneManager.hpp"

#include "systems/NetworkReceiveSystem.hpp"

#include "network/Pack.hpp"
#include "network/Unpack.hpp"

#include "utils/Keybinds.hpp"

#include "library/IAudio.hpp"

#define W_WIDTH 1920
#define W_HEIGHT 1080
#define MAX_FPS 60

namespace client::core
{
    class ClientApplication : virtual public game::application::IApplication
    {
        public:
            /**
             * @brief Type aliases for network components
             */
            using ClientDriver = game::components::NetworkDriver<game::network::PACKET_MAX_SIZE>;

            /**
             * @brief Type alias for the client receive system
             */
            using ClientReceiveSystem = game::systems::NetworkReceiveSystem<rtype::protocol::OpCode, game::network::PACKET_MAX_SIZE>;

            /**
             * @brief Construct a new ClientApplication object
             *
             * @param host Host address
             * @param port Port number
             * @param isDevMode Flag to indicate if developer mode is enabled
             */
            ClientApplication(const std::string &host, const std::string &port, bool isDevMode = false);

            /**
             * @brief Run the ClientApplication
             */
            auto run(void) -> void override;

            /**
             * @brief Initialize the ClientApplication
             *
             * @param configPath Path to the configuration file
             */
            auto init(const std::string &configPath) -> void override;

            /**
             * @brief Stop the ClientApplication
             */
            auto stop(void) -> void;

        private:
            /**
             * @brief Initialize configuration from JSON object
             *
             * @param clientConfig Configuration JSON object
             */
            auto _initConfig(const engine::config::JsonObject &clientConfig) -> void override;

            /**
             * @brief Load assets from configuration
             *
             * @param clientConfig Configuration JSON object
             */
            auto _loadAssets(const engine::config::JsonObject &clientConfig) -> void;

            /**
             * @brief Network ID of the client
             */
            uint32_t _myNetworkID;

            /**
             * @brief Flag to indicate if the application is running
             */
            std::atomic<bool> _isRunning;

            /**
             * @brief Flag to indicate if a stop was requested (e.g. by signal)
             */
            std::atomic<bool> _stopRequest;

            /**
             * @brief Game is disconnecting flag
             */
            bool _isDisconnecting;

            /**
             * @brief Shared pointer to the network client
             */
            std::shared_ptr<::game::network::handlers::ClientHandler> _client;

            /**
             * @brief Shared pointer to the graphic wrapper
             */
            std::shared_ptr<graphic::raylib::RaylibWrapper> _wrapper;

            /**
             * @brief Game engine instance
             */
            std::shared_ptr<game::core::GameEngine> _gameEngine;

            /**
             * @brief The scene manager
             */
            std::shared_ptr<rtype::managers::SceneManager> _sceneManager;

            /**
             * @brief Developer mode flag
             */
            bool _isDevMode;
    };
}
