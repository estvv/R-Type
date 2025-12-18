/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientApplication
*/

#include "core/ClientApplication.hpp"

namespace client::core
{
    ClientApplication::ClientApplication(const std::string &host, const std::string &port) :
        _isRunning(true),
        _isDisconnecting(false),
        _myNetworkID(-1),
        _wrapper(std::make_shared<graphic::raylib::RaylibWrapper>()),
        _client(std::make_shared<::game::network::handlers::ClientHandler>(host, port))
    {
        this->_wrapper->init(W_WIDTH, W_HEIGHT, "R-Type - Client", MAX_FPS);
        this->_gameEngine = std::make_unique<game::core::GameEngine>();
    }

    auto ClientApplication::init(const std::string &configPath) -> void
    {
        this->_bindComponents();

        engine::config::JsonObject clientConfig(configPath);

        this->_initConfig(clientConfig);
        this->_setupSystems();
        this->_setupSubscribers();
        this->_loadAssets(clientConfig);
        this->_spawnEntities(clientConfig);
    }

    auto ClientApplication::_bindComponents(void) -> void
    {
        client::managers::bindClientComponents(this->_gameEngine->getFactory());
    }

    auto ClientApplication::_initConfig(const engine::config::JsonObject &clientConfig) -> void
    {
        engine::config::JsonObject rtypeConfig((std::string)(clientConfig["game"]));

        this->_gameEngine->fetchComponents(rtypeConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(rtypeConfig));

        this->_gameEngine->fetchComponents(clientConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(clientConfig));
    }

    auto ClientApplication::_setupSystems(void) -> void
    {
        auto receiveSystem = ClientReceiveSystem(this->_client);

        receiveSystem.setHandler(rtype::protocol::OpCode::CONNECT_ACK, [this](engine::ecs::Registry &, const auto &, ::game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::AckConnectEvent>(rtype::network::unpackAckConnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::DISCONNECT, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::DisconnectEvent>(rtype::network::unpackDisconnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::PONG, [this](engine::ecs::Registry &, const auto &, ::game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::PongEvent>(rtype::network::unpackPongEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::SPAWN_ENTITY, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::SpawnEntityEvent>(rtype::network::unpackSpawnEntityEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::MOVE_ENTITY, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::MoveEntityEvent>(rtype::network::unpackMoveEntityEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::COLLISION_ENTITY, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::CollisionEntityEvent>(rtype::network::unpackCollisionEntityEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::KILL_ENTITY, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::KillEntityEvent>(rtype::network::unpackKillEntityEvent(data));
        });

        auto engine = this->_gameEngine->getEngine();

        engine->registerComponent<ClientDriver>();

        engine->addSystem<rtype::components::Controllable, game::components::NetworkID>(this->_setupKeybinds(engine->getEventManager()));
        engine->addSystem<rtype::components::Position, rtype::components::Velocity, rtype::components::Type>(rtype::systems::MovementSystem());
        // engine->addSystem<rtype::components::Position, rtype::components::ParallaxLayer>(client::systems::ParallaxSystem());
        engine->addSystem<rtype::components::Position, graphic::components::Drawable, graphic::components::Text, graphic::components::Camera, game::components::Scale>(
            client::systems::RenderingSystem(this->_wrapper));
        engine->addSystem<rtype::components::Position, rtype::components::Collider, game::components::NetworkID, game::components::Scale>(rtype::systems::CollisionSystem(*engine));
        engine->addSystem<ClientDriver>(receiveSystem);
    }

    auto ClientApplication::_setupKeybinds(const std::shared_ptr<engine::managers::EventManager> &eventManager) -> client::systems::InputSystem
    {
        auto inputSystem = client::systems::InputSystem(this->_wrapper, eventManager);

        inputSystem.bindKey(engine::enums::Key::UP, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP), false);
        inputSystem.bindKey(engine::enums::Key::DOWN, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN), false);
        inputSystem.bindKey(engine::enums::Key::LEFT, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT), false);
        inputSystem.bindKey(engine::enums::Key::RIGHT, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT), false);
        inputSystem.bindKey(engine::enums::Key::Z, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP), false);
        inputSystem.bindKey(engine::enums::Key::S, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN), false);
        inputSystem.bindKey(engine::enums::Key::Q, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT), false);
        inputSystem.bindKey(engine::enums::Key::D, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT), false);
        inputSystem.bindKey(engine::enums::Key::SPACE, static_cast<unsigned int>(rtype::enums::GameAction::SHOOT), true);

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::ClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::MOVE_UP));
            // if (this->_myNetworkID != -1) {
            // }
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::ClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::MOVE_DOWN));
            // if (this->_myNetworkID != -1) {
            // }
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::ClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::MOVE_LEFT));
            // if (this->_myNetworkID != -1) {
            // }
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::ClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::MOVE_RIGHT));
            // if (this->_myNetworkID != -1) {
            // }
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::SHOOT), [eventManager, this]() -> void {
            eventManager->publish(rtype::events::ClientActionEvent(rtype::enums::EventOrigin::LOCAL, this->_myNetworkID, rtype::enums::GameAction::SHOOT));
            // if (this->_myNetworkID != -1) {
            // }
        });

        return inputSystem;
    }

    auto ClientApplication::_setupSubscribers(void) -> void
    {
        auto receiveSystem = ClientReceiveSystem(this->_client);

        receiveSystem.setHandler(rtype::protocol::OpCode::PONG, [this](engine::ecs::Registry &, const auto &, ::game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::PongEvent>(rtype::network::unpackPongEvent(data));
        });

        this->_gameEngine->getEngine()->addSystem<ClientDriver>(receiveSystem);

        this->_gameEngine->getEngine()->subscribe<rtype::events::ConnectEvent>([this](const rtype::events::ConnectEvent &event) -> void {
            client::logic::onConnect(this->_client, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::AckConnectEvent>([this](const rtype::events::AckConnectEvent &event) -> void {
            this->_myNetworkID = event.getNetworkId();
            client::logic::onAckConnect(event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::DisconnectEvent>([this](const rtype::events::DisconnectEvent &event) -> void {
            auto closeCallback = [this]() -> void {
                this->_isRunning = false;
            };
            client::logic::onDisconnect(this->_client, event, closeCallback);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::PingEvent>([this](const rtype::events::PingEvent &event) -> void {
            client::logic::onPing(*this->_gameEngine, this->_client, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::PongEvent>([this](const rtype::events::PongEvent &event) -> void {
            client::logic::onPong(this->_client, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::ClientActionEvent>([this](const rtype::events::ClientActionEvent &event) -> void {
            client::logic::onClientAction(*this->_gameEngine, this->_client, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::SpawnEntityEvent>([this](const rtype::events::SpawnEntityEvent &event) -> void {
            client::logic::onSpawnEntity(*this->_gameEngine, event, this->_myNetworkID);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::KillEntityEvent>([this](const rtype::events::KillEntityEvent &event) -> void {
            client::logic::onKillEntity(*this->_gameEngine, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::MoveEntityEvent>([this](const rtype::events::MoveEntityEvent &event) -> void {
            client::logic::onMoveEntity(*this->_gameEngine, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::CollisionEntityEvent>([this](const rtype::events::CollisionEntityEvent &event) -> void {
            client::logic::onCollisionEntity(*this->_gameEngine, event);
        });
    }

    auto ClientApplication::_loadAssets(const engine::config::JsonObject &clientConfig) -> void
    {
        graphic::managers::AssetLoader::loadTextures(this->_wrapper, clientConfig);
    }

    auto ClientApplication::_spawnEntities(const engine::config::JsonObject &clientConfig) -> void
    {
        auto clientEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();

        this->_gameEngine->getEngine()->getRegistry().addComponent(clientEntity, ClientDriver{this->_client});
        this->_gameEngine->spawnEntitiesFromConfig(clientConfig);
    }

    auto ClientApplication::_sendConnectPacket(void) -> void
    {
        rtype::events::ConnectEvent connectEvent(rtype::enums::EventOrigin::LOCAL, this->_client->getClientEndpoint(), "Player1"); // TODO: get username from config or input

        this->_gameEngine->getEngine()->publish<rtype::events::ConnectEvent>(connectEvent);
    }

    auto ClientApplication::run(void) -> void
    {
        this->_sendConnectPacket();
        while (this->_isRunning) {
            if (this->_isDisconnecting) {
                continue;
            }

            if (!this->_wrapper->windowIsOpen()) {
                this->_isDisconnecting = true;
                this->_gameEngine->getEngine()->publish<rtype::events::DisconnectEvent>({rtype::enums::EventOrigin::LOCAL, this->_client->getClientEndpoint(), this->_myNetworkID});
                continue;
            }

            if (this->_wrapper->windowIsOpen()) {
                this->_gameEngine->update();
            }
        }
        this->_wrapper->closeWindow();
        this->_wrapper->closeAudioDevice();
    }
}
