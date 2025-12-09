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
        _isRunning(true), _isDisconnecting(false), _wrapper(std::make_shared<graphic::raylib::RaylibWrapper>()), _client(std::make_shared<::game::network::handlers::ClientHandler>(host, port))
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
        // Permets de lier une string à une factory de composant
        client::managers::bindClientComponents(this->_gameEngine->getFactory());
    }

    auto ClientApplication::_initConfig(const engine::config::JsonObject &clientConfig) -> void
    {
        engine::config::JsonObject rtypeConfig((std::string)(clientConfig["game"]));

        // Recupération des composants et templates
        this->_gameEngine->fetchComponents(rtypeConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(rtypeConfig));

        this->_gameEngine->fetchComponents(clientConfig);
        this->_gameEngine->addTemplates(engine::config::Parser::loadTemplates(clientConfig));
    }

    auto ClientApplication::_setupSystems(void) -> void
    {
        auto receiveSystem = ClientReceiveSystem(this->_client);

        receiveSystem.setHandler(rtype::protocol::OpCode::CONNECT_ACK, [this](engine::ecs::Registry &, const auto &, ::game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::AckConnectEvent>(rtype::events::unpackAckConnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::DISCONNECT, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::DisconnectEvent>(rtype::events::unpackDisconnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::PONG, [this](engine::ecs::Registry &, const auto &, ::game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::PongEvent>(rtype::events::unpackPongEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::SPAWN_ENTITY, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::SpawnEvent>(rtype::events::unpackSpawnEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::MOVE_ENTITY, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::MoveEntityEvent>(rtype::events::unpackMoveEntityEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::COLLISION, [this](engine::ecs::Registry &, const auto &, game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::CollisionEvent>(rtype::events::unpackCollisionEvent(data));
        });

        auto engine = this->_gameEngine->getEngine();

        // Obligé de le mettre en 'dur' ici car c'est un peu en dehors de la config, ça permets de communiquer avec le serveur
        engine->registerComponent<rtype::components::Life>();
        engine->registerComponent<rtype::components::Damage>();
        engine->registerComponent<ClientDriver>();

        engine->addSystem<rtype::components::Controllable, game::components::NetworkID>(this->_setupKeybinds(engine->getEventManager()));
        engine->addSystem<rtype::components::Position, rtype::components::ParallaxLayer>(graphic::systems::ParallaxSystem());
        engine->addSystem<rtype::components::Position, rtype::components::Velocity>(rtype::systems::MovementSystem());
        engine->addSystem<rtype::components::Position, rtype::components::Collider>(rtype::systems::CollisionSystem(*engine));
        engine->addSystem<rtype::components::Position, graphic::components::Drawable, graphic::components::Text, graphic::components::Camera>(graphic::systems::RenderingSystem(this->_wrapper));
        engine->addSystem<ClientDriver>(receiveSystem);
    }

    auto ClientApplication::_setupKeybinds(const std::shared_ptr<engine::managers::EventManager> &eventManager) -> client::systems::InputSystem
    {
        auto inputSystem = client::systems::InputSystem(this->_wrapper, eventManager);

        inputSystem.bindKey(engine::enums::Key::UP, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP));
        inputSystem.bindKey(engine::enums::Key::DOWN, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN));
        inputSystem.bindKey(engine::enums::Key::LEFT, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT));
        inputSystem.bindKey(engine::enums::Key::RIGHT, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT));
        inputSystem.bindKey(engine::enums::Key::Z, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP));
        inputSystem.bindKey(engine::enums::Key::S, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN));
        inputSystem.bindKey(engine::enums::Key::Q, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT));
        inputSystem.bindKey(engine::enums::Key::D, static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT));

        // TODO: remove le '1' en dur et recuperer le networkID du joueur courant
        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_UP), [eventManager]() -> void {
            eventManager->publish(rtype::events::InputEvent(rtype::events::EventOrigin::LOCAL, 1, rtype::enums::GameAction::MOVE_UP));
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_DOWN), [eventManager]() -> void {
            eventManager->publish(rtype::events::InputEvent(rtype::events::EventOrigin::LOCAL, 1, rtype::enums::GameAction::MOVE_DOWN));
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_LEFT), [eventManager]() -> void {
            eventManager->publish(rtype::events::InputEvent(rtype::events::EventOrigin::LOCAL, 1, rtype::enums::GameAction::MOVE_LEFT));
        });

        inputSystem.bindAction(static_cast<unsigned int>(rtype::enums::GameAction::MOVE_RIGHT), [eventManager]() -> void {
            eventManager->publish(rtype::events::InputEvent(rtype::events::EventOrigin::LOCAL, 1, rtype::enums::GameAction::MOVE_RIGHT));
        });

        return inputSystem;
    }

    auto ClientApplication::_setupSubscribers(void) -> void
    {
        auto receiveSystem = ClientReceiveSystem(this->_client);

        receiveSystem.setHandler(rtype::protocol::OpCode::PONG, [this](engine::ecs::Registry &, const auto &, ::game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::PongEvent>(rtype::events::unpackPongEvent(data));
        });

        this->_gameEngine->getEngine()->addSystem<ClientDriver>(receiveSystem);

        this->_gameEngine->getEngine()->subscribe<rtype::events::PingEvent>([this](const rtype::events::PingEvent &event) -> void {
            client::logic::onPing(*this->_gameEngine, this->_client, event);
        });

<<<<<<< HEAD
        this->_gameEngine->getEngine()->subscribe<rtype::events::PongEvent>([this](const rtype::events::PongEvent &event) -> void {
            client::logic::onPong(this->_client, event);
=======
        this->_gameEngine->getEngine()->subscribe<rtype::events::ShootEvent>([this](const rtype::events::ShootEvent &event) -> void {
            client::protocol::handleSendShoot(this->_client, event.getData());
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::PongEvent>([](const rtype::events::PongEvent &event) -> void {
            client::protocol::handleReceivedPong(event.getData());
>>>>>>> b8b05a1 (feat: [ADD] subscription on shootevent and callback)
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::ConnectEvent>([this](const rtype::events::ConnectEvent &event) -> void {
            client::logic::onConnect(this->_client, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::AckConnectEvent>([](const rtype::events::AckConnectEvent &event) -> void {
            client::logic::onAckConnect(event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::DisconnectEvent>([this](const rtype::events::DisconnectEvent &event) -> void {
            auto closeCallback = [this]() -> void {
                this->_isRunning = false;
            };
            client::logic::onDisconnect(this->_client, event, closeCallback);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::SpawnEvent>([this](const rtype::events::SpawnEvent &event) -> void {
            client::logic::onSpawnEntity(*this->_gameEngine, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::MoveEntityEvent>([this](const rtype::events::MoveEntityEvent &event) -> void {
            client::logic::onMoveEntity(*this->_gameEngine, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::CollisionEvent>([this](const rtype::events::CollisionEvent &event) -> void {
            client::logic::onCollision(*this->_gameEngine, event);
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::InputEvent>([this](const rtype::events::InputEvent &event) -> void {
            client::logic::onInput(*this->_gameEngine, this->_client, event);
        });
    }

    auto ClientApplication::_loadAssets(const engine::config::JsonObject &clientConfig) -> void
    {
        graphic::managers::AssetLoader::loadTextures(this->_wrapper, clientConfig);
    }

    auto ClientApplication::_spawnEntities(const engine::config::JsonObject &clientConfig) -> void
    {
        // l'entity ici représente le client dans le jeu, pas le client physique / qu'on voit
        auto clientEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();
        this->_gameEngine->getEngine()->getRegistry().addComponent(clientEntity, ClientDriver{this->_client});

        this->_gameEngine->spawnEntitiesFromConfig(clientConfig);
    }

    auto ClientApplication::_sendConnectPacket(void) -> void
    {
        rtype::events::ConnectEvent connectEvent(rtype::events::EventOrigin::LOCAL, this->_client->getClientEndpoint(), "Player1"); // TODO: get username from config or input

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
                this->_gameEngine->getEngine()->publish<rtype::events::DisconnectEvent>({rtype::events::EventOrigin::LOCAL, this->_client->getClientEndpoint()});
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
