/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Application
*/

#include "core/Application.hpp"

namespace core
{
    Application::Application(int ac, char **av)
    {
        (void)ac;
        (void)av;

        this->_wrapper = std::make_shared<renderer::raylib::RaylibWrapper>();
        this->_textureFactory = std::make_unique<renderer::raylib::textures::RaylibTextureFactory>();
        this->_initLibs();
        this->_registerComponents();
        this->_registerSystems();
        this->_loadAssets();
    }

    auto Application::_initLibs(void) -> void
    {
        this->_wrapper->initWindow(W_WIDTH, W_HEIGHT, "R-Type - Client");
        this->_wrapper->setFPS(MAX_FPS);
        this->_wrapper->initAudioDevice();
    }

    auto Application::_registerComponents(void) -> void
    {
        this->_registry.registerComponent<components::Position>();
        this->_registry.registerComponent<components::Velocity>();
        this->_registry.registerComponent<components::Drawable>();
        this->_registry.registerComponent<components::Collider>();
        this->_registry.registerComponent<components::Controllable>();
    }

    auto Application::_registerSystems(void) -> void
    {
        this->_registry.addSystem<components::Position, components::Collider, components::Controllable>(systems::ClientCollisionSystem());
        this->_registry.addSystem<components::Controllable, components::Velocity>(systems::InputSystem(this->_wrapper));
        this->_registry.addSystem<components::Position, components::Velocity>(systems::MovementSystem());
        this->_registry.addSystem<components::Position, components::Drawable>(systems::RenderingSystem(this->_wrapper));
    }

    auto Application::_loadAssets(void) -> void
    {
        auto player = this->_registry.spawnEntity();

        renderer::Asset playerAsset("PLAYER", "./assets/demon.jpg");

        auto texture = this->_textureFactory->createTexture(playerAsset);

        this->_registry.addComponent(player, components::Position{100.0F, 100.0F});
        this->_registry.addComponent(player, components::Velocity{50.0F, 50.0F});
        this->_registry.addComponent(player, components::Controllable{5.0F});
        this->_registry.addComponent(player, components::Drawable{texture, 64.0F, 64.0F});
    }

    auto Application::run(void) -> void
    {
        while (this->_wrapper->windowIsOpen()) {
            if (this->_wrapper->isKeyPressed(enums::Key::ESCAPE)) {
                this->_wrapper->closeWindow();
            }
            this->_registry.runSystems();
        }
        this->_wrapper->closeAudioDevice();
    }
}
