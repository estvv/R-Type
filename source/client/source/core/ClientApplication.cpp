/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Application
*/

#include "core/ClientApplication.hpp"

namespace core
{
    ClientApplication::ClientApplication(const std::string &host, const std::string &port)
    {
        this->_registry = ecs::Registry();
        this->_client   = std::make_shared<network::handlers::ClientHandler>(host, port);

        this->_wrapper        = std::make_shared<renderer::raylib::RaylibWrapper>();
        this->_textureFactory = std::make_unique<renderer::raylib::textures::RaylibTextureFactory>();

        this->_initLibs();

        this->_registerComponents();
        this->_registerSystems();
        this->_spawnEntities();

        this->_loadAssets();
    }

    auto ClientApplication::_initLibs(void) -> void
    {
        this->_wrapper->initWindow(W_WIDTH, W_HEIGHT, "R-Type - Client");
        this->_wrapper->setFPS(MAX_FPS);
        this->_wrapper->initAudioDevice();
    }

    auto ClientApplication::_registerComponents(void) -> void
    {
        this->_registry.registerComponent<components::Position>();
        this->_registry.registerComponent<components::Velocity>();
        this->_registry.registerComponent<components::Drawable>();
        this->_registry.registerComponent<components::Collider>();
        this->_registry.registerComponent<components::Controllable>();
        this->_registry.registerComponent<ClientDriver>();
    }

    auto ClientApplication::_registerSystems(void) -> void
    {
        this->_registry.addSystem<components::Position, components::Collider, components::Controllable>(systems::ClientCollisionSystem());
        this->_registry.addSystem<components::Controllable, components::Velocity>(systems::InputSystem(this->_wrapper));
        this->_registry.addSystem<components::Position, components::Velocity>(systems::MovementSystem());
        this->_registry.addSystem<components::Position, components::Drawable>(systems::RenderingSystem(this->_wrapper));

        auto receiveSystem = ClientReceiveSystem(this->_client);

        receiveSystem.setHandler(enums::OpCode::PING, [](ecs::Registry &r, auto client, network::NetworkData &data) {
            auto clientHandler = std::static_pointer_cast<network::handlers::ClientHandler>(client);
            protocol::commandPing(r, clientHandler, data);
        });

        receiveSystem.setHandler(enums::OpCode::PONG, [](ecs::Registry &r, auto client, network::NetworkData &data) {
            auto clientHandler = std::static_pointer_cast<network::handlers::ClientHandler>(client);
            protocol::commandPong(r, clientHandler, data);
        });
        this->_registry.addSystem<ClientDriver>(receiveSystem);
    }

    auto ClientApplication::_spawnEntities(void) -> void
    {
        renderer::Asset playerAsset("PLAYER", "./assets/demon.jpg");

        auto texture = this->_textureFactory->createTexture(playerAsset);

        auto player = this->_registry.spawnEntity();

        this->_registry.addComponent(player, components::Position{100.0F, 100.0F});
        this->_registry.addComponent(player, components::Velocity{50.0F, 50.0F});
        this->_registry.addComponent(player, components::Controllable{5.0F});
        this->_registry.addComponent(player, components::Drawable{texture, 64.0F, 64.0F});

        auto client = this->_registry.spawnEntity();

        this->_registry.addComponent(client, ClientDriver{this->_client});
    }

    auto ClientApplication::_loadAssets(void) -> void
    {
        // renderer::Asset playerAsset("PLAYER", "./assets/demon.jpg");

        // auto texture = this->_textureFactory->createTexture(playerAsset);
    }

    auto ClientApplication::run(void) -> void
    {
        network::Packet ping(enums::OpCode::PING);
        ping << "Hello, Server!";
        this->_client->sendTo(ping);

        while (this->_wrapper->windowIsOpen()) {
            if (this->_wrapper->isKeyPressed(enums::Key::ESCAPE)) {
                this->_wrapper->closeWindow();
            }
            this->_registry.runSystems();
            if (this->_client->hasMessages()) {
                auto msg = this->_client->popMessage();
                std::cout << "Received Opcode: " << (int)msg.getPacket().getOpcode() << "\n";
            }
        }
        this->_wrapper->closeAudioDevice();
    }
}
