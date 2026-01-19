/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** PongGame
*/

#include "PongGame.hpp"
#include "systems/PaddleSystem.hpp"
#include "components/Paddle.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"

// Graphic systems
#include "systems/ClearScreenSystem.hpp"
#include "systems/DrawingStartSystem.hpp"
#include "systems/RectRenderingSystem.hpp"
#include "systems/DrawingEndSystem.hpp"

namespace pong
{
    PongGame::PongGame() : _isRunning(true)
    {
        _gameEngine = std::make_shared<game::core::GameEngine>();
        _wrapper = std::make_shared<graphic::raylib::RaylibWrapper>();
    }

    void PongGame::init()
    {
        _wrapper->init(1920, 1080, "Pong POC", 60);

        auto &registry = _gameEngine->getEngine()->getRegistry();

        // Register components
        registry.registerComponent<engine::components::Position>();
        registry.registerComponent<engine::components::Rectangle>();
        registry.registerComponent<engine::components::Scale>();
        registry.registerComponent<pong::components::Paddle>();

        // Add systems
        // Paddle Logic
        _gameEngine->getEngine()->addSystem<pong::components::Paddle, engine::components::Position>(pong::systems::PaddleSystem(_wrapper));

        // Rendering Pipeline
        _gameEngine->getEngine()->addSystem<>(graphic::systems::ClearScreenSystem(_wrapper));
        _gameEngine->getEngine()->addSystem<>(graphic::systems::DrawingStartSystem(_wrapper));
        _gameEngine->getEngine()->addSystem<engine::components::Position, engine::components::Rectangle, engine::components::Scale>(graphic::systems::RectRenderingSystem(_wrapper));
        _gameEngine->getEngine()->addSystem<>(graphic::systems::DrawingEndSystem(_wrapper));

        // Create entities
        // Player 1 (Left)
        auto p1 = registry.spawnEntity();
        registry.addComponent(p1, engine::components::Position(50, 540 - 50));
        registry.addComponent(p1, engine::components::Rectangle(20, 100, engine::math::ColorRGBA(255, 255, 255, 255)));
        registry.addComponent(p1, engine::components::Scale(1.0f));
        registry.addComponent(p1, pong::components::Paddle{pong::components::PlayerID::PLAYER_1, 5.0f});

        // Player 2 (Right)
        auto p2 = registry.spawnEntity();
        registry.addComponent(p2, engine::components::Position(1920 - 70, 540 - 50));
        registry.addComponent(p2, engine::components::Rectangle(20, 100, engine::math::ColorRGBA(255, 255, 255, 255)));
        registry.addComponent(p2, engine::components::Scale(1.0f));
        registry.addComponent(p2, pong::components::Paddle{pong::components::PlayerID::PLAYER_2, 5.0f});
    }

    void PongGame::run()
    {
        while (_isRunning && _wrapper->windowIsOpen()) {
             _gameEngine->update();
        }
        _wrapper->closeWindow();
        _wrapper->closeAudioDevice();
    }
}
