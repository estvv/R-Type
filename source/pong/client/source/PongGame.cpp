/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** PongGame
*/

#include "pong/PongGame.hpp"

namespace pong
{
    PongGame::PongGame() :
        _isRunning(true)
    {
        this->_gameEngine = std::make_shared<game::core::GameEngine>();
        this->_wrapper = std::make_shared<graphic::raylib::RaylibWrapper>();
    }

    auto PongGame::init(void) -> void
    {
        this->_wrapper->init(1920, 1080, "Pong POC", 60);

        auto &registry = this->_gameEngine->getEngine()->getRegistry();

        registry.registerComponent<engine::components::Position>();
        registry.registerComponent<engine::components::Rectangle>();
        registry.registerComponent<engine::components::Scale>();
        registry.registerComponent<game::components::Velocity>();
        registry.registerComponent<pong::components::Paddle>();
        registry.registerComponent<pong::components::Ball>();

        this->_gameEngine->getEngine()->addSystem<pong::components::Paddle, engine::components::Position>(pong::systems::PaddleSystem(this->_wrapper));
        this->_gameEngine->getEngine()->addSystem<pong::components::Ball, engine::components::Position, game::components::Velocity, engine::components::Rectangle>(pong::systems::BallSystem());

        this->_gameEngine->getEngine()->addSystem<>(graphic::systems::ClearScreenSystem(this->_wrapper));
        this->_gameEngine->getEngine()->addSystem<>(graphic::systems::DrawingStartSystem(this->_wrapper));
        this->_gameEngine->getEngine()->addSystem<engine::components::Position, engine::components::Rectangle, engine::components::Scale>(graphic::systems::RectRenderingSystem(this->_wrapper));
        this->_gameEngine->getEngine()->addSystem<>(graphic::systems::DrawingEndSystem(this->_wrapper));

        // bon ici on spawn n'importe comment les entities mais bon flm de ficheir de config
        auto p1 = registry.spawnEntity();

        registry.addComponent(p1, engine::components::Position(50, 540 - 50));
        registry.addComponent(p1, engine::components::Rectangle(20, 100, engine::math::ColorRGBA(255, 255, 255, 255)));
        registry.addComponent(p1, engine::components::Scale(1.0F));
        registry.addComponent(p1, pong::components::Paddle{pong::components::PlayerID::PLAYER_1, 10.0F});

        auto p2 = registry.spawnEntity();

        registry.addComponent(p2, engine::components::Position(1920 - 70, 540 - 50));
        registry.addComponent(p2, engine::components::Rectangle(20, 100, engine::math::ColorRGBA(255, 255, 255, 255)));
        registry.addComponent(p2, engine::components::Scale(1.0F));
        registry.addComponent(p2, pong::components::Paddle{pong::components::PlayerID::PLAYER_2, 10.0F});

        auto ball = registry.spawnEntity();

        registry.addComponent(ball, engine::components::Position(1920 / 2 - 10, 1080 / 2 - 10));
        registry.addComponent(ball, engine::components::Rectangle(20, 20, engine::math::ColorRGBA(255, 0, 0, 255)));
        registry.addComponent(ball, engine::components::Scale(1.0F));
        registry.addComponent(ball, game::components::Velocity(5, 5));
        registry.addComponent(ball, pong::components::Ball{});
    }

    auto PongGame::run(void) -> void
    {
        while (this->_isRunning && this->_wrapper->windowIsOpen()) {
            this->_gameEngine->update();
        }
        this->_wrapper->closeWindow();
        this->_wrapper->closeAudioDevice();
    }
}
