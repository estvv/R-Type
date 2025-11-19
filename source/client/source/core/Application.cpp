/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Application
*/

#include "core/Application.hpp"
#include "systems/RenderingSystem.hpp"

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

    void Application::_initLibs(void)
    {
        this->_wrapper->initWindow(W_WIDTH, W_HEIGHT, "R-Type - Client");
        this->_wrapper->setFPS(MAX_FPS);
        this->_wrapper->initAudioDevice();
    }

    void Application::_registerComponents(void)
    {
        this->_registry.registerComponent<common::components::Position>();
        this->_registry.registerComponent<components::Drawable>();
    }

    void Application::_registerSystems(void)
    {
        this->_registry.addSystem<common::components::Position, components::Drawable>(systems::RenderingSystem(*this->_wrapper));
    }

    void Application::_loadAssets(void)
    {
        auto player = this->_registry.spawnEntity();

        renderer::Asset playerAsset("PLAYER", "./assets/demon.jpg");

        auto texture = this->_textureFactory->createTexture(playerAsset);

        this->_registry.addComponent(player, common::components::Position{100.0f, 100.0f});
        this->_registry.addComponent(player, components::Drawable{texture, 64.0f, 64.0f});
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
