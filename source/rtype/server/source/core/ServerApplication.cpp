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
        _isRunning(true), _tickRate(64), _sceneManager(nullptr), _gameEngine(nullptr), _server(nullptr)
    {
        this->_server = std::make_shared<game::network::handlers::ServerHandler>(std::stoi(port));
        this->_gameEngine = std::make_shared<game::core::GameEngine>();
        this->_sceneManager = std::make_shared<rtype::managers::SceneManager>(this->_gameEngine);
        this->_database = std::make_shared<server::managers::ServerDatabase>();
    }

    auto ServerApplication::init(const std::string &configPath) -> void
    {
        server::managers::setupComponents(this->_gameEngine);

        engine::config::JsonObject serverConfig(configPath);

        this->_tickRate = static_cast<uint8_t>(serverConfig["network"]["ticks"]);

        server::managers::setupSystems(this->_gameEngine, this->_server);
        server::managers::setupSubscribers(this->_gameEngine, this->_server, this->_sceneManager);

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

        receiveSystem.setHandler(rtype::protocol::OpCode::INPUT, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::InputEvent>(rtype::events::unpackInputEvent(data));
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
            this->_gameEngine->getEngine()->publish<rtype::events::KillEntityEvent>({rtype::events::EventOrigin::LOCAL, event.getNetworkId()});
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::SpawnEvent>([this](const rtype::events::SpawnEvent &event) -> void {
            server::logic::onSpawnEntity(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::KillEntityEvent>([this](const rtype::events::KillEntityEvent &event) -> void {
            server::logic::onKillEntity(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::MoveEntityEvent>([this](const rtype::events::MoveEntityEvent &event) -> void {
            server::logic::onMoveEntity(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::InputEvent>([this](const rtype::events::InputEvent &event) -> void {
            server::logic::onInput(*this->_gameEngine, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::CollisionEvent>([this](const rtype::events::CollisionEvent &event) -> void {
            server::logic::onCollision(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::CollisionEvent>([this](const rtype::events::CollisionEvent &event) -> void {
            server::logic::onDamage(*this->_gameEngine, this->_server, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::EnemyShootEvent>([this](const rtype::events::EnemyShootEvent &event) -> void {
            server::logic::onEnemyShoot(*this->_gameEngine, event);
        });
    }

    auto ServerApplication::_spawnEntities(const engine::config::JsonObject &serverConfig) -> void
    {
        auto serverEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(serverEntity, ServerDriver{this->_server});
        // this->_gameEngine->spawnEntitiesFromConfig(serverConfig);

        (void)serverConfig;

        this->_gameEngine->getEngine()->publish<rtype::events::SpawnEvent>(
            {rtype::events::EventOrigin::LOCAL, server::logic::getNextNetworkId(), this->_gameEngine->getTemplateId("SUOTRON"), 400.0F, 100.0F});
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
