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
        _isRunning(true), _tickRate(64), _gameEngine(nullptr), _server(nullptr)
    {
        this->_server = std::make_shared<game::network::handlers::ServerHandler>(std::stoi(port));
        this->_gameEngine = std::make_shared<game::core::GameEngine>();
    }

    auto ServerApplication::init(const std::string &configPath) -> void
    {
        server::managers::setupComponents(this->_gameEngine);

        engine::config::JsonObject serverConfig(configPath);

        this->_tickRate = static_cast<uint8_t>(serverConfig["network"]["ticks"]);

        this->_initConfig(serverConfig);
        server::managers::setupSystems(this->_gameEngine, this->_server);
        server::managers::setupSubscribers(this->_gameEngine, this->_server);

        auto serverEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(serverEntity, ServerDriver{this->_server});
    }

    auto ServerApplication::_initConfig(const engine::config::JsonObject &serverConfig) -> void
    {
        engine::config::JsonObject rtypeConfig((std::string)(serverConfig["game"]));

        this->_gameEngine->fetchComponents(rtypeConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(rtypeConfig));

        this->_gameEngine->fetchComponents(serverConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(serverConfig));
    }

    auto ServerApplication::run(void) -> void
    {
        const auto TICK_DURATION = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::duration<double>(1.0 / this->_tickRate));

        auto nextTickTime = std::chrono::high_resolution_clock::now();

        while (this->_isRunning) {
            this->_gameEngine->update();

            nextTickTime += TICK_DURATION;

            std::this_thread::sleep_until(nextTickTime);
        }
    }
}
