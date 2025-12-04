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

#include "graphic/Asset.hpp"
#include "graphic/raylib/RaylibWrapper.hpp"
#include "graphic/raylib/textures/RaylibTextureFactory.hpp"

#include "logger/Logger.hpp"

#include "network/Packet.hpp"
#include "network/handlers/ClientHandler.hpp"

#include "protocol/ClientProtocol.hpp"

#include "systems/InputSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"
#include "systems/ParallaxSystem.hpp"
#include "systems/RenderingSystem.hpp"

#include "components/Collider.hpp"
#include "components/Controllable.hpp"
#include "components/Drawable.hpp"
#include "components/Drop.hpp"
#include "components/Hitbox.hpp"
#include "components/Life.hpp"
#include "components/NetworkDriver.hpp"
#include "components/ParallaxLayer.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"

#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"

#include "game/MapManager.hpp"
#include "game/MapParser.hpp"

#include "core/Engine.hpp"

#define W_WIDTH 768
#define W_HEIGHT 512
#define MAX_FPS 60

namespace client::core
{
    class ClientApplication
    {
        public:
            using ClientDriver        = ::rtype::components::NetworkDriver<::game::network::handlers::CLIENT_RECV_BUFFER_SIZE>;
            using ClientReceiveSystem = ::game::systems::NetworkReceiveSystem<::rtype::protocol::OpCode, ::game::network::handlers::CLIENT_RECV_BUFFER_SIZE>;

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
             * @brief Initialize the components of ECS
             */
            auto _setupComponents(void) -> void;

            /**
             * @brief Register the systems of ECS
             */
            auto _setupSystems(void) -> void;

            /**
             * @brief Setup the network systems and event handlers
             */
            auto _setupNetwork(void) -> void;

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
             * @brief Game engine instance
             */
            std::unique_ptr<::game::core::Engine> _engine;

            /**
             * @brief Shared pointer to the Raylib wrapper
             */
            std::shared_ptr<graphic::raylib::RaylibWrapper> _wrapper;

            /**
             * @brief Unique pointer to the Raylib texture factory
             */
            std::unique_ptr<graphic::raylib::textures::RaylibTextureFactory> _textureFactory;

            /**
             * @brief Shared pointer to the network client
             */
            std::shared_ptr<::game::network::handlers::ClientHandler> _client;

            /**
             * @brief The Map Manager
             *
             */
            game::MapManager _mapManager;
    };
}
