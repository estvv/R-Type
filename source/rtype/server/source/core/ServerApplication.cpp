/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerApplication
*/

#include "core/ServerApplication.hpp"

namespace server::core
{
    ServerApplication::ServerApplication(const std::string &port, const std::string &configPath) :
        _isRunning(true), _server(std::make_shared<game::network::handlers::ServerHandler>(std::stoi(port)))
    {
        this->_gameEngine = std::make_unique<game::core::GameEngine>();

        server::managers::bindServerComponents(this->_gameEngine->getFactory());

        engine::config::JsonObject serverConfig(configPath);

        engine::config::JsonObject rtypeConfig((std::string)(serverConfig["game"]));

        this->_gameEngine->fetchComponents(rtypeConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(rtypeConfig));

        this->_gameEngine->fetchComponents(serverConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(serverConfig));

        this->_setupSystems();
        this->_setupNetwork();

        // this->_gameEngine->spawnEntitiesFromConfig(serverConfig);
    }

    auto ServerApplication::_setupSystems(void) -> void
    {
        auto engine = this->_gameEngine->getEngine();

        engine->registerComponent<ServerDriver>();
    }

    auto ServerApplication::_setupNetwork(void) -> void
    {
        auto receiveSystem = ServerReceiveSystem(this->_server);

        receiveSystem.setHandler(rtype::protocol::OpCode::PING, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::PingEvent>({data});
        });

        this->_gameEngine->getEngine()->addSystem<ServerDriver>(receiveSystem);

        this->_gameEngine->getEngine()->subscribe<rtype::events::PingEvent>([this](const rtype::events::PingEvent &event) -> void {
            server::protocol::handleReceivedPing(event.getData());

            this->_gameEngine->getEngine()->publish<rtype::events::PongEvent>({event.getData()});
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::PongEvent>([this](const rtype::events::PongEvent &event) -> void {
            game::network::Packet pong;
            pong << "Pong from server to client";

            game::network::NetworkData data(pong, event.getData().getEndpoint());

            server::protocol::handleSendPong(this->_server, data);
        });

        auto serverEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();
        this->_gameEngine->getEngine()->getRegistry().addComponent(serverEntity, ServerDriver{this->_server});
    }

    auto ServerApplication::run(void) -> void
    {
        while (this->_isRunning) {
            this->_gameEngine->update();
        }
    }
}
