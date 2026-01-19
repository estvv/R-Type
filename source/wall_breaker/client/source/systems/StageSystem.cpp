/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** StageSystem
*/

#include "wall_breaker/systems/StageSystem.hpp"

namespace wall_breaker::systems
{
    StageSystem::StageSystem(const std::shared_ptr<game::core::GameEngine> &engine) :
        _engine(engine), _currentStage(1), _isStageTransition(false)
    {
    }

    auto StageSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<wall_breaker::components::Brick> &bricks) -> void
    {
        bool hasBricks = false;

        for (auto &&[i, _] : engine::ecs::Zipper(bricks)) {
            (void)i;
            hasBricks = true;
            break;
        }

        if (!hasBricks && !this->_isStageTransition) {
            this->_isStageTransition = true;
            this->_currentStage++;
            if (this->_currentStage > 4) {
                this->_currentStage = 1;
            }
            this->_loadStage(registry, this->_currentStage);
        } else if (this->_isStageTransition && hasBricks) {
            this->_isStageTransition = false;
        } else if (this->_isStageTransition && !hasBricks) {
            this->_currentStage = 1;
            this->_loadStage(registry, this->_currentStage);
        }
    }

    auto StageSystem::_loadStage(engine::ecs::Registry &registry, int stage) -> void
    {
        auto &balls = registry.getComponents<wall_breaker::components::Ball>();
        auto &positions = registry.getComponents<engine::components::Position>();
        auto &velocities = registry.getComponents<game::components::Velocity>();

        for (auto &&[i, ball, pos, vel] : engine::ecs::Zipper(balls, positions, velocities)) {
            pos.setX(1920 / 2);
            pos.setY(1080 - 100);
            vel.setVx(10);
            vel.setVy(-10);
        }

        int columns = 20;
        int brickWidth = 94;
        int brickHeight = 40;
        int gap = 2;
        int rows = (stage * 2) + 1;
        int startY = 50;

        for (int row = 0; row < rows; row++) {
            engine::math::ColorRGBA color(0, 0, 0, 0);

            if (row % 4 == 0) {
                color = engine::math::ColorRGBA(255, 0, 0, 255);
            } else if (row % 4 == 1) {
                color = engine::math::ColorRGBA(0, 0, 255, 255);
            } else if (row % 4 == 2) {
                color = engine::math::ColorRGBA(255, 255, 0, 255);
            } else {
                color = engine::math::ColorRGBA(0, 255, 0, 255);
            }

            for (int col = 0; col < columns; col++) {
                auto brick = registry.spawnEntity();
                int x = col * (brickWidth + gap);
                int y = startY + row * (brickHeight + gap);

                registry.addComponent(brick, engine::components::Position(x, y));
                registry.addComponent(brick, engine::components::Rectangle(brickWidth, brickHeight, color));
                registry.addComponent(brick, engine::components::Scale(1.0f));
                registry.addComponent(brick, wall_breaker::components::Brick{});
            }
        }
    }

}
