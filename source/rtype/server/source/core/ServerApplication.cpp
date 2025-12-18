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
        this->_gameEngine = std::make_unique<game::core::GameEngine>();
    }

    auto ServerApplication::init(const std::string &configPath) -> void
    {
        this->_bindComponents();

        engine::config::JsonObject serverConfig(configPath);

        this->_tickRate = static_cast<uint8_t>(serverConfig["network"]["ticks"]);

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
            this->_gameEngine->getEngine()->publish<rtype::events::PingEvent>(rtype::network::unpackPingEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::CONNECT, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::ConnectEvent>(rtype::network::unpackConnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::DISCONNECT, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::DisconnectEvent>(rtype::network::unpackDisconnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::CLIENT_ACTION, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::ClientActionEvent>(rtype::network::unpackClientActionEvent(data));
        });

        auto engine = this->_gameEngine->getEngine();

        engine->registerComponent<ServerDriver>();

        engine->addSystem<ServerDriver>(receiveSystem);
        engine->addSystem<rtype::components::Position, rtype::components::Velocity, rtype::components::Type>(rtype::systems::MovementSystem());
        engine->addSystem<rtype::components::Position, rtype::components::Collider, game::components::NetworkID, game::components::Scale>(rtype::systems::CollisionSystem(*engine));
        engine->addSystem<rtype::components::Position, rtype::components::Velocity, rtype::components::EntityAI, rtype::components::Weapon>(rtype::systems::AISystem(*engine));
    }

    auto ServerApplication::_setupSubscribers(void) -> void
    {
        this->_gameEngine->getEngine()->subscribe<rtype::events::PingEvent>([this](const rtype::events::PingEvent &event) -> void {
            server::logic::onPing(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::PongEvent>([this](const rtype::events::PongEvent &event) -> void {
            server::logic::onPong(this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::ConnectEvent>([this](const rtype::events::ConnectEvent &event) -> void {
            server::logic::onConnect(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::DisconnectEvent>([this](const rtype::events::DisconnectEvent &event) -> void {
            server::logic::onDisconnect(this->_server, event);
            this->_gameEngine->getEngine()->publish<rtype::events::KillEntityEvent>({rtype::enums::EventOrigin::LOCAL, event.getNetworkId()});
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::SpawnEntityEvent>([this](const rtype::events::SpawnEntityEvent &event) -> void {
            server::logic::onSpawnEntity(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::KillEntityEvent>([this](const rtype::events::KillEntityEvent &event) -> void {
            server::logic::onKillEntity(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::MoveEntityEvent>([this](const rtype::events::MoveEntityEvent &event) -> void {
            server::logic::onMoveEntity(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::ClientActionEvent>([this](const rtype::events::ClientActionEvent &event) -> void {
            server::logic::onClientAction(*this->_gameEngine, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::CollisionEntityEvent>([this](const rtype::events::CollisionEntityEvent &event) -> void {
            server::logic::onCollisionEntity(*this->_gameEngine, this->_server, event);
        });

        // this->_gameEngine->getEngine()->subscribe<rtype::events::CollisionEvent>([this](const rtype::events::CollisionEvent &event) -> void {
        //     server::logic::onDamage(*this->_gameEngine, this->_server, event);
        // });

        // this->_gameEngine->getEngine()->subscribe<rtype::events::EnemyShootEvent>([this](const rtype::events::EnemyShootEvent &event) -> void {
        //     server::logic::onEnemyShoot(*this->_gameEngine, event);
        // });
    }

    auto ServerApplication::_spawnEntities(const engine::config::JsonObject &serverConfig) -> void
    {
        auto serverEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(serverEntity, ServerDriver{this->_server});
        // this->_gameEngine->spawnEntitiesFromConfig(serverConfig);

        (void)serverConfig;

        // this->_gameEngine->getEngine()->publish<rtype::events::SpawnEntityEvent>(
        //     {rtype::enums::EventOrigin::LOCAL, server::logic::getNextNetworkId(), this->_gameEngine->getTemplateId("SUOTRON"), 400, 100});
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
