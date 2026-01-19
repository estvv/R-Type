/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** WallBreakerGame
*/

#include "wall_breaker/WallBreakerGame.hpp"

namespace wall_breaker
{
    WallBreakerGame::WallBreakerGame() :
        _isRunning(true)
    {
        this->_gameEngine = std::make_shared<game::core::GameEngine>();
        this->_wrapper = std::make_shared<graphic::raylib::RaylibWrapper>();
    }

    auto WallBreakerGame::init(void) -> void
    {
        std::srand(std::time(nullptr));

        this->_wrapper->init(1920, 1080, "Wall Breaker POC", 60);

        auto &registry = this->_gameEngine->getEngine()->getRegistry();

        registry.registerComponent<engine::components::Position>();
        registry.registerComponent<engine::components::Rectangle>();
        registry.registerComponent<engine::components::Scale>();
        registry.registerComponent<game::components::Velocity>();
        registry.registerComponent<wall_breaker::components::Paddle>();
        registry.registerComponent<wall_breaker::components::Ball>();
        registry.registerComponent<wall_breaker::components::Brick>();
        registry.registerComponent<wall_breaker::components::PowerUp>();

        this->_gameEngine->getEngine()->addSystem<wall_breaker::components::Brick>(wall_breaker::systems::StageSystem(this->_gameEngine));
        this->_gameEngine->getEngine()->addSystem<wall_breaker::components::Paddle, engine::components::Position, engine::components::Rectangle>(wall_breaker::systems::PaddleSystem(this->_wrapper));
        this->_gameEngine->getEngine()->addSystem<wall_breaker::components::Ball, engine::components::Position, game::components::Velocity, engine::components::Rectangle>(
            wall_breaker::systems::BallSystem());
        this->_gameEngine->getEngine()->addSystem<wall_breaker::components::PowerUp, engine::components::Position, game::components::Velocity, engine::components::Rectangle>(
            wall_breaker::systems::PowerUpSystem());

        this->_gameEngine->getEngine()->addSystem<>(graphic::systems::ClearScreenSystem(this->_wrapper));
        this->_gameEngine->getEngine()->addSystem<>(graphic::systems::DrawingStartSystem(this->_wrapper));
        this->_gameEngine->getEngine()->addSystem<engine::components::Position, engine::components::Rectangle, engine::components::Scale>(graphic::systems::RectRenderingSystem(this->_wrapper));
        this->_gameEngine->getEngine()->addSystem<>(graphic::systems::DrawingEndSystem(this->_wrapper));

        auto paddle = registry.spawnEntity();

        registry.addComponent(paddle, engine::components::Position(1920 / 2 - 75, 1080 - 50));
        registry.addComponent(paddle, engine::components::Rectangle(150, 20, engine::math::ColorRGBA(255, 255, 255, 255)));
        registry.addComponent(paddle, engine::components::Scale(1.0f));
        registry.addComponent(paddle, wall_breaker::components::Paddle{10.0f});

        auto ball = registry.spawnEntity();

        registry.addComponent(ball, engine::components::Position(1920 / 2, 1080 - 80));
        registry.addComponent(ball, engine::components::Rectangle(20, 20, engine::math::ColorRGBA(255, 0, 0, 255)));
        registry.addComponent(ball, engine::components::Scale(1.0f));
        registry.addComponent(ball, game::components::Velocity(10, -10));
        registry.addComponent(ball, wall_breaker::components::Ball{});
    }

    void WallBreakerGame::run()
    {
        while (this->_isRunning && this->_wrapper->windowIsOpen()) {
            this->_gameEngine->update();
        }
        this->_wrapper->closeWindow();
        this->_wrapper->closeAudioDevice();
    }
}
