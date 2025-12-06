/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientApplication
*/

#include "core/ClientApplication.hpp"

namespace client::core
{
    ClientApplication::ClientApplication(const std::string &host, const std::string &port, const std::string &configPath) :
        _wrapper(std::make_shared<graphic::raylib::RaylibWrapper>()), _client(std::make_shared<::game::network::handlers::ClientHandler>(host, port))
    {
        auto engine = std::make_shared<engine::core::Engine>();

        this->_wrapper->initWindow(W_WIDTH, W_HEIGHT, "R-Type - Client");
        this->_wrapper->setFPS(MAX_FPS);
        this->_wrapper->initAudioDevice();

        this->_gameEngine = std::make_unique<game::core::GameEngine>(engine);

        this->_setupSystems();

        client::managers::bindClientComponents(this->_gameEngine->getFactory());

        engine::config::JsonObject clientConfig(configPath);

        engine::config::JsonObject rtypeConfig((std::string)(clientConfig["game"]));

        this->_gameEngine->fetchComponents(rtypeConfig);
        this->_gameEngine->fetchComponents(clientConfig);

        engine::config::Parser::loadTemplates(rtypeConfig);
        engine::config::Parser::loadTemplates(clientConfig);

        graphic::managers::AssetLoader::loadTextures(this->_wrapper, clientConfig);

        this->_setupNetwork();
    }

    auto ClientApplication::_setupSystems(void) -> void
    {
        auto engine = this->_gameEngine->getEngine();

        engine->registerComponent<ClientDriver>();

        engine->addSystem<rtype::components::Controllable, rtype::components::Velocity>(
            graphic::systems::InputSystem(this->_wrapper)
        );
        engine->addSystem<rtype::components::Position, rtype::components::Velocity>(
            rtype::systems::MovementSystem()
        );

        engine->addSystem<rtype::components::Position, rtype::components::ParallaxLayer>(
            graphic::systems::ParallaxSystem()
        );

        engine->addSystem<rtype::components::Position, graphic::components::Drawable>(
            graphic::systems::RenderingSystem(this->_wrapper)
        );
    }

    auto ClientApplication::_setupNetwork(void) -> void
    {
        auto receiveSystem = ClientReceiveSystem(this->_client);

        receiveSystem.setHandler(rtype::protocol::OpCode::PONG, [this](engine::ecs::Registry &, const auto &, ::game::network::NetworkData &data) -> void {
            this->_gameEngine->getEngine()->publish<rtype::events::PongEvent>({data});
        });

        this->_gameEngine->getEngine()->addSystem<ClientDriver>(receiveSystem);

        this->_gameEngine->getEngine()->subscribe<rtype::events::PingEvent>([this](const rtype::events::PingEvent &event) -> void {
            client::protocol::handleSendPing(this->_client, event.getData());
        });

        this->_gameEngine->getEngine()->subscribe<rtype::events::PongEvent>([](const rtype::events::PongEvent &event) -> void {
            client::protocol::handleReceivedPong(event.getData());
        });

        auto clientEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();
        this->_gameEngine->getEngine()->getRegistry().addComponent(clientEntity, ClientDriver{this->_client});

        auto backgroundEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();
        this->_gameEngine->getEngine()->getRegistry().addComponent(backgroundEntity, rtype::components::ParallaxLayer{50.0F});
        this->_gameEngine->getEngine()->getRegistry().addComponent(backgroundEntity, graphic::components::Drawable{"BACKGROUND", 800.0F, 600.0F});
        this->_gameEngine->getEngine()->getRegistry().addComponent(backgroundEntity, rtype::components::Position{0.0F, 0.0F});

        auto playerEntity = this->_gameEngine->getEngine()->getRegistry().spawnEntity();
        this->_gameEngine->getEngine()->getRegistry().addComponent(playerEntity, rtype::components::Controllable{10.0F});
        this->_gameEngine->getEngine()->getRegistry().addComponent(playerEntity, rtype::components::Velocity{5.0F, 5.0F});
        this->_gameEngine->getEngine()->getRegistry().addComponent(playerEntity, rtype::components::Position{100.0F, 100.0F});
        this->_gameEngine->getEngine()->getRegistry().addComponent(playerEntity, graphic::components::Drawable{"PLAYER", 64.0F, 64.0F});
    }

    auto ClientApplication::run(void) -> void
    {
        game::network::Packet connectPacket(static_cast<uint8_t>(rtype::protocol::OpCode::PING));
        connectPacket << "Init Ping";
        this->_gameEngine->getEngine()->publish<rtype::events::PingEvent>({game::network::NetworkData(connectPacket, this->_client->getServerEndpoint())});

        while (this->_wrapper->windowIsOpen()) {
            if (this->_wrapper->isKeyPressed(engine::enums::Key::ESCAPE)) {
                this->_wrapper->closeWindow();
            }
            this->_gameEngine->update();
        }

        this->_wrapper->closeAudioDevice();
    }
}
