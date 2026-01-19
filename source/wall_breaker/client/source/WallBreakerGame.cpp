/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** WallBreakerGame
*/

#include "WallBreakerGame.hpp"
#include "systems/PaddleSystem.hpp"
#include "systems/BallSystem.hpp"
#include "components/Paddle.hpp"
#include "components/Ball.hpp"
#include "components/Brick.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Velocity.hpp"

// Graphic systems
#include "systems/ClearScreenSystem.hpp"
#include "systems/DrawingStartSystem.hpp"
#include "systems/RectRenderingSystem.hpp"
#include "systems/DrawingEndSystem.hpp"

namespace wall_breaker
{
    WallBreakerGame::WallBreakerGame() : _isRunning(true)
    {
        _gameEngine = std::make_shared<game::core::GameEngine>();
        _wrapper = std::make_shared<graphic::raylib::RaylibWrapper>();
    }

    void WallBreakerGame::init()
    {
        _wrapper->init(1920, 1080, "Wall Breaker POC", 60);

        auto &registry = _gameEngine->getEngine()->getRegistry();

        // Register components
        registry.registerComponent<engine::components::Position>();
        registry.registerComponent<engine::components::Rectangle>();
        registry.registerComponent<engine::components::Scale>();
        registry.registerComponent<game::components::Velocity>();
        registry.registerComponent<wall_breaker::components::Paddle>();
        registry.registerComponent<wall_breaker::components::Ball>();
        registry.registerComponent<wall_breaker::components::Brick>();

        // Add systems
        // Paddle Logic
        _gameEngine->getEngine()->addSystem<wall_breaker::components::Paddle, engine::components::Position>(wall_breaker::systems::PaddleSystem(_wrapper));
        
        // Ball Logic
        _gameEngine->getEngine()->addSystem<wall_breaker::components::Ball, engine::components::Position, game::components::Velocity, engine::components::Rectangle>(wall_breaker::systems::BallSystem());

        // Rendering Pipeline
        _gameEngine->getEngine()->addSystem<>(graphic::systems::ClearScreenSystem(_wrapper));
        _gameEngine->getEngine()->addSystem<>(graphic::systems::DrawingStartSystem(_wrapper));
        _gameEngine->getEngine()->addSystem<engine::components::Position, engine::components::Rectangle, engine::components::Scale>(graphic::systems::RectRenderingSystem(_wrapper));
        _gameEngine->getEngine()->addSystem<>(graphic::systems::DrawingEndSystem(_wrapper));

        // Create entities
        
        // Paddle
        auto paddle = registry.spawnEntity();
        registry.addComponent(paddle, engine::components::Position(1920 / 2 - 75, 1080 - 50));
        registry.addComponent(paddle, engine::components::Rectangle(150, 20, engine::math::ColorRGBA(255, 255, 255, 255)));
        registry.addComponent(paddle, engine::components::Scale(1.0f));
        registry.addComponent(paddle, wall_breaker::components::Paddle{10.0f});

        // Ball
        auto ball = registry.spawnEntity();
        registry.addComponent(ball, engine::components::Position(1920 / 2, 1080 - 80));
        registry.addComponent(ball, engine::components::Rectangle(20, 20, engine::math::ColorRGBA(255, 0, 0, 255)));
        registry.addComponent(ball, engine::components::Scale(1.0f));
        registry.addComponent(ball, game::components::Velocity(5, -5));
        registry.addComponent(ball, wall_breaker::components::Ball{});

        // Bricks (5x2 grid)
        // 10 cubes. 5 width, 2 height.
        int startX = 200;
        int startY = 100;
        int width = 100;
        int height = 50;
        int gap = 20;

        for (int row = 0; row < 2; ++row) {
            for (int col = 0; col < 5; ++col) {
                auto brick = registry.spawnEntity();
                int x = startX + col * (width + gap);
                int y = startY + row * (height + gap);
                
                registry.addComponent(brick, engine::components::Position(x, y));
                registry.addComponent(brick, engine::components::Rectangle(width, height, engine::math::ColorRGBA(0, 255, 0, 255)));
                registry.addComponent(brick, engine::components::Scale(1.0f));
                registry.addComponent(brick, wall_breaker::components::Brick{});
            }
        }
    }

    void WallBreakerGame::run()
    {
        while (_isRunning && _wrapper->windowIsOpen()) {
             _gameEngine->update();
        }
        _wrapper->closeWindow();
        _wrapper->closeAudioDevice();
    }
}
