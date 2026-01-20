/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerApplication
*/

#include "core/ServerApplication.hpp"

namespace server::core
{
    ServerApplication::ServerApplication(const std::string &port) :
        _isRunning(true), _tickRate(64), _server(nullptr), _gameEngine(nullptr), _sceneManager(nullptr), _database(nullptr)
    {
        this->_server = std::make_shared<game::network::handlers::ServerHandler>(std::stoi(port));
        this->_gameEngine = std::make_shared<game::core::GameEngine>();
        this->_sceneManager = std::make_shared<rtype::managers::SceneManager>(this->_gameEngine);
        this->_database = std::make_shared<server::managers::ServerDatabase>();
        this->_lobbyManager = std::make_shared<server::managers::LobbyManager>(this->_database);
    }

    auto ServerApplication::init(const std::string &configPath) -> void
    {
        engine::config::JsonObject serverConfig(configPath);

        this->_tickRate = static_cast<uint8_t>(serverConfig["network"]["ticks"]);

        server::managers::setup(this->_gameEngine, this->_server);
        server::managers::setupNetworkSystems(this->_gameEngine, this->_server, this->_lobbyManager);
        server::managers::setupSubscribers(this->_gameEngine, this->_server, this->_sceneManager, this->_lobbyManager, this->_database);

        auto serverEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(serverEntity, ServerDriver{this->_server});

        this->_initConfig(serverConfig);
        try {
            this->_database->init("rtype.db");
        } catch (const std::exception &e) {
            engine::logger::Logger::error(e.what());
        }
    }

    auto ServerApplication::_initConfig(const engine::config::JsonObject &serverConfig) -> void
    {
        this->_sceneManager->init(serverConfig);
    }

    auto ServerApplication::run(void) -> void
    {
        const auto TICK_DURATION = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(1.0 / this->_tickRate));

        auto nextTickTime = std::chrono::high_resolution_clock::now();

        while (this->_isRunning) {
            auto timedOutClients = this->_server->checkTimeouts();
            for (const auto &endpoint : timedOutClients) {
                this->_gameEngine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>({rtype::enums::EventOrigin::LOCAL, endpoint});
            }
            this->_gameEngine->update();
            this->_lobbyManager->cleanupFinishedLobbies();

            nextTickTime += TICK_DURATION;

            std::this_thread::sleep_until(nextTickTime);
        }
    }

    auto ServerApplication::stop(void) -> void
    {
        this->_isRunning = false;
    }
}
