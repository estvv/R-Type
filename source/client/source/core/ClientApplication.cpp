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
        this->_client         = std::make_shared<network::Client>(host, port);
        this->_wrapper        = std::make_shared<renderer::raylib::RaylibWrapper>();
        this->_textureFactory = std::make_unique<renderer::raylib::textures::RaylibTextureFactory>();

        this->_registerComponents();
        this->_registerSystems();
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
    }

    auto ClientApplication::_registerSystems(void) -> void
    {
        this->_registry.addSystem<components::Position, components::Collider, components::Controllable>(systems::ClientCollisionSystem());
        this->_registry.addSystem<components::Controllable, components::Velocity>(systems::InputSystem(this->_wrapper));
        this->_registry.addSystem<components::Position, components::Velocity>(systems::MovementSystem());
        this->_registry.addSystem<components::Position, components::Drawable>(systems::RenderingSystem(this->_wrapper));
    }

    auto ClientApplication::_loadAssets(void) -> void
    {
        auto player = this->_registry.spawnEntity();

        renderer::Asset playerAsset("PLAYER", "./assets/demon.jpg");

        auto texture = this->_textureFactory->createTexture(playerAsset);

        this->_registry.addComponent(player, components::Position{100.0F, 100.0F});
        this->_registry.addComponent(player, components::Velocity{50.0F, 50.0F});
        this->_registry.addComponent(player, components::Controllable{5.0F});
        this->_registry.addComponent(player, components::Drawable{texture, 64.0F, 64.0F});
    }

    auto ClientApplication::run(void) -> void
    {
        network::Packet p(enums::OpCode::CONNECT);

        this->_client->send(p);

        while (1) {
            while (this->_client->hasMessages()) {
                auto msg = this->_client->popMessage();
                std::cout << "Received Opcode: " << (int)msg.getOpcode() << "\n";

                if (msg.getOpcode() == enums::OpCode::CONNECT_ACK) {
                    break;
                }
            }
        }

        this->_initLibs();
        this->_loadAssets();

        while (this->_wrapper->windowIsOpen()) {
            if (this->_wrapper->isKeyPressed(enums::Key::ESCAPE)) {
                this->_wrapper->closeWindow();
            }
            this->_registry.runSystems();
            if (this->_client->hasMessages()) {
                auto msg = this->_client->popMessage();
                std::cout << "Received Opcode: " << (int)msg.getOpcode() << "\n";
            }
        }
        this->_wrapper->closeAudioDevice();
    }
}
