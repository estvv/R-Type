/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ServerApplication
*/

#pragma once

#include <atomic>
#include <csignal>
#include <cstdint>
#include <iostream>
#include <string>

#include "components/Damage.hpp"
#include "components/Hitbox.hpp"
#include "components/NetworkDriver.hpp"
#include "components/Position.hpp"
#include "components/Scale.hpp"

#include "ecs/Registry.hpp"
#include "network/handlers/ClientHandler.hpp"
#include "network/handlers/ServerHandler.hpp"
#include "protocol/ServerProtocol.hpp"

#include "managers/EventManager.hpp"
#include "managers/LobbyManager.hpp"
#include "managers/SceneManager.hpp"
#include "managers/ServerBinder.hpp"
#include "managers/ServerDatabase.hpp"
#include "managers/ServerSetup.hpp"

#include "events/Events.hpp"

#include "logic/ServerLogic.hpp"

#include "enums/OpCode.hpp"

#include "logic/RTypeLogic.hpp"

#include "application/IApplication.hpp"
#include "core/GameEngine.hpp"

#include "network/Pack.hpp"
#include "network/Unpack.hpp"

namespace server::core
{
    /**
     * @brief Network Driver specialized for the server
     */
    using ServerDriver = game::components::NetworkDriver<game::network::PACKET_MAX_SIZE>;

    /**
     * @brief ServerApplication class
     */
    class ServerApplication : virtual public game::application::IApplication
    {
        public:
            /**
             * @brief Construct a new Server Application object
             *
             * @param port The port to listen on
             */
            ServerApplication(const std::string &port);

            /**
             * @brief Run the server application
             */
            auto run(void) -> void override;

            /**
             * @brief Initialize the server application
             */
            auto init(const std::string &configPath) -> void override;

            /**
             * @brief Stop the server application
             */
            auto stop(void) -> void;

        private:
            /**
             * @brief Initialize configuration from JSON object
             *
             * @param serverConfig Configuration JSON object
             */
            auto _initConfig(const engine::config::JsonObject &serverConfig) -> void override;

            /**
             * @brief Is the server running
             */
            std::atomic<bool> _isRunning;

            /**
             * @brief The tick rate of the server
             */
            uint8_t _tickRate;

            /**
             * @brief The server handler
             */
            std::shared_ptr<game::network::handlers::ServerHandler> _server;

            /**
             * @brief The ECS registry
             */
            std::shared_ptr<game::core::GameEngine> _gameEngine;

            /**
             * @brief The scene manager
             */
            std::shared_ptr<rtype::managers::SceneManager> _sceneManager;

            /**
             * @brief The server database manager
             */
            std::shared_ptr<server::managers::ServerDatabase> _database;

            /**
             * @brief The lobby manager
             */
            std::shared_ptr<server::managers::LobbyManager> _lobbyManager;
    };
}
