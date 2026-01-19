/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** BallSystem
*/

#include "wall_breaker/systems/BallSystem.hpp"
#include <iostream>

namespace wall_breaker::systems
{
    auto BallSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<wall_breaker::components::Ball> &balls, engine::ecs::SparseArray<engine::components::Position> &positions,
                                engine::ecs::SparseArray<game::components::Velocity> &velocities, engine::ecs::SparseArray<engine::components::Rectangle> &rects) -> void
    {
        auto &paddles = registry.getComponents<wall_breaker::components::Paddle>();
        auto &bricks = registry.getComponents<wall_breaker::components::Brick>();

        for (auto &&[ball_idx, ball, bPos, bVel, bRect] : engine::ecs::Zipper(balls, positions, velocities, rects)) {
            bPos.setX(bPos.getX() + bVel.getVx());
            bPos.setY(bPos.getY() + bVel.getVy());

            if (bPos.getX() <= 0) {
                bPos.setX(0);
                bVel.setVx(-bVel.getVx());
            }
            if (bPos.getX() + bRect.getWidth() >= 1920) {
                bPos.setX(1920 - static_cast<int16_t>(bRect.getWidth()));
                bVel.setVx(-bVel.getVx());
            }
            if (bPos.getY() <= 0) {
                bPos.setY(0);
                bVel.setVy(-bVel.getVy());
            }
            if (bPos.getY() > 1080) {
                ball.lives--;
                if (ball.lives <= 0) {
                    std::cout << "Game Over! You lost." << std::endl;
                    registry.killEntity(engine::ecs::Entity(ball_idx));
                    continue;
                }
                bPos.setX(1920 / 2);
                bPos.setY(1080 - 150);
                bVel.setVy(-10);
                bVel.setVx(10);
            }

            for (auto &&[paddle_idx, paddle] : engine::ecs::Zipper(paddles)) {
                if (paddle_idx < positions.size() && positions[paddle_idx] && paddle_idx < rects.size() && rects[paddle_idx]) {
                    auto &pPos = positions[paddle_idx];
                    auto &pRect = rects[paddle_idx];
                    bool collisionX = bPos.getX() < pPos->getX() + pRect->getWidth() && bPos.getX() + bRect.getWidth() > pPos->getX();
                    bool collisionY = bPos.getY() < pPos->getY() + pRect->getHeight() && bPos.getY() + bRect.getHeight() > pPos->getY();

                    if (collisionX && collisionY) {
                        bVel.setVy(-bVel.getVy());
                        bPos.setY(pPos->getY() - static_cast<int16_t>(bRect.getHeight()) - 1);
                    }
                }
            }

            for (auto &&[brick_idx, brick] : engine::ecs::Zipper(bricks)) {
                if (brick.isDestroyed) {
                    continue;
                }

                if (brick_idx < positions.size() && positions[brick_idx] && brick_idx < rects.size() && rects[brick_idx]) {
                    auto &brPos = positions[brick_idx];
                    auto &brRect = rects[brick_idx];
                    bool collisionX = bPos.getX() < brPos->getX() + brRect->getWidth() && bPos.getX() + bRect.getWidth() > brPos->getX();
                    bool collisionY = bPos.getY() < brPos->getY() + brRect->getHeight() && bPos.getY() + bRect.getHeight() > brPos->getY();

                    if (collisionX && collisionY) {
                        bVel.setVy(-bVel.getVy());
                        brick.isDestroyed = true;

                        if (std::rand() % 5 == 0) {
                            auto powerup = registry.spawnEntity();
                            wall_breaker::components::PowerUpType type =
                                (std::rand() % 2 == 0) ? wall_breaker::components::PowerUpType::LargerPaddle : wall_breaker::components::PowerUpType::SmallerPaddle;
                            engine::math::ColorRGBA color =
                                (type == wall_breaker::components::PowerUpType::LargerPaddle) ? engine::math::ColorRGBA(0, 255, 0, 255) : engine::math::ColorRGBA(255, 0, 0, 255);

                            registry.addComponent(powerup, engine::components::Position(brPos->getX() + brRect->getWidth() / 2 - 10, brPos->getY()));
                            registry.addComponent(powerup, engine::components::Rectangle(20, 20, color));
                            registry.addComponent(powerup, engine::components::Scale(1.0f));
                            registry.addComponent(powerup, game::components::Velocity(0, 3));
                            registry.addComponent(powerup, wall_breaker::components::PowerUp{type});
                        }

                        registry.killEntity(engine::ecs::Entity(brick_idx));
                    }
                }
            }
        }
    }
}
