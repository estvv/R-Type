/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerApplication
*/

#include "core/ServerApplication.hpp"
#include "events/ConnectEvent.hpp"

namespace server::core
{
    ServerApplication::ServerApplication(const std::string &port) :
        _isRunning(true), _gameEngine(nullptr), _server(nullptr)
    {
        this->_server = std::make_shared<game::network::handlers::ServerHandler>(std::stoi(port));
        this->_gameEngine = std::make_unique<game::core::GameEngine>();
    }

    auto ServerApplication::init(const std::string &configPath) -> void
    {
        this->_bindComponents();

        engine::config::JsonObject serverConfig(configPath);

        this->_initConfig(serverConfig);
        this->_setupSystems();
        this->_setupSubscribers();
        this->_spawnEntities(serverConfig);
    }

    auto ServerApplication::_bindComponents(void) -> void
    {
        server::managers::bindServerComponents(this->_gameEngine->getFactory());
    }

    auto ServerApplication::_initConfig(const engine::config::JsonObject &serverConfig) -> void
    {
        engine::config::JsonObject rtypeConfig((std::string)(serverConfig["game"]));

        this->_gameEngine->fetchComponents(rtypeConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(rtypeConfig));

        this->_gameEngine->fetchComponents(serverConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(serverConfig));
    }

    auto ServerApplication::_setupSystems(void) -> void
    {
        auto receiveSystem = ServerReceiveSystem(this->_server);

        receiveSystem.setHandler(rtype::protocol::OpCode::PING, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::PingEvent>(rtype::events::unpackPingEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::CONNECT, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::ConnectEvent>(rtype::events::unpackConnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::DISCONNECT, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::DisconnectEvent>(rtype::events::unpackDisconnectEvent(data));
        });

        auto engine = this->_gameEngine->getEngine();

        engine->registerComponent<ServerDriver>();

        engine->addSystem<ServerDriver>(receiveSystem);
    }

    auto ServerApplication::_setupSubscribers(void) -> void
    {
        this->_gameEngine->getEngine()->subscribe<rtype::events::PingEvent>([this](const rtype::events::PingEvent &event) -> void {
            server::protocol::handleReceivedPing(event);

            this->_gameEngine->getEngine()->publish<rtype::events::PongEvent>({event.getSender(), 1});
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::PongEvent>([this](const rtype::events::PongEvent &event) -> void {
            server::protocol::handleSendPong(this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::ConnectEvent>([this](const rtype::events::ConnectEvent &event) -> void {
            server::protocol::handleReceiveConnect(event);
            server::protocol::handleSendSpawnEntity(this->_server, {1, 1, 100.0, 100.0});
            server::protocol::handleSendAckConnect(this->_server, {event.getSender()});
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::DisconnectEvent>([this](const rtype::events::DisconnectEvent &event) -> void {
            server::protocol::handleReceiveDisconnect(event);
            server::protocol::handleSendDisconnect(this->_server, event);
            this->_server->removeClient(event.getSender());
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::SpawnEvent>([this](const rtype::events::SpawnEvent &event) -> void {
            rtype::logic::logicSpawnEntity(*this->_gameEngine, event);
            server::protocol::handleSendSpawnEntity(this->_server, event);
        });
    }

    auto ServerApplication::_spawnEntities(const engine::config::JsonObject &serverConfig) -> void
    {
        auto serverEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();
        this->_gameEngine->getEngine()->getRegistry().addComponent(serverEntity, ServerDriver{this->_server});

        (void)serverConfig;
        // this->_gameEngine->spawnEntitiesFromConfig(serverConfig);
    }

    auto ServerApplication::run(void) -> void
    {
        while (this->_isRunning) {
            this->_gameEngine->update();
        }
    }
}
