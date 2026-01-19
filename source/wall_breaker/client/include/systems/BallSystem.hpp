/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** BallSystem
*/

#pragma once

#include "components/Ball.hpp"
#include "components/Brick.hpp"
#include "components/Paddle.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Velocity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "ecs/Entity.hpp"

namespace wall_breaker::systems
{
    class BallSystem
    {
        public:
            BallSystem() = default;

            void operator()(engine::ecs::Registry &registry,
                            engine::ecs::SparseArray<wall_breaker::components::Ball> &balls,
                            engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<game::components::Velocity> &velocities,
                            engine::ecs::SparseArray<engine::components::Rectangle> &rects)
            {
                auto &paddles = registry.getComponents<wall_breaker::components::Paddle>();
                auto &bricks = registry.getComponents<wall_breaker::components::Brick>();

                for (auto &&[ball_idx, ball, bPos, bVel, bRect] : engine::ecs::Zipper(balls, positions, velocities, rects)) {
                    // Update Position
                    bPos.setX(bPos.getX() + bVel.getVx());
                    bPos.setY(bPos.getY() + bVel.getVy());

                    // Wall Collision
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
                        // Game Over / Reset
                        bPos.setX(1920 / 2);
                        bPos.setY(1080 - 150);
                        bVel.setVy(-abs(bVel.getVy()));
                        bVel.setVx(5);
                    }

                    // Paddle Collision
                    for (auto &&[paddle_idx, paddle] : engine::ecs::Zipper(paddles)) {
                         if (paddle_idx < positions.size() && positions[paddle_idx] &&
                             paddle_idx < rects.size() && rects[paddle_idx]) {
                             
                             auto &pPos = positions[paddle_idx];
                             auto &pRect = rects[paddle_idx];

                             bool collisionX = bPos.getX() < pPos->getX() + pRect->getWidth() &&
                                               bPos.getX() + bRect.getWidth() > pPos->getX();
                             
                             bool collisionY = bPos.getY() < pPos->getY() + pRect->getHeight() &&
                                               bPos.getY() + bRect.getHeight() > pPos->getY();

                             if (collisionX && collisionY) {
                                 bVel.setVy(-bVel.getVy());
                                 bPos.setY(pPos->getY() - static_cast<int16_t>(bRect.getHeight()) - 1);
                             }
                         }
                    }

                    // Brick Collision
                     for (auto &&[brick_idx, brick] : engine::ecs::Zipper(bricks)) {
                        if (brick.isDestroyed) continue;

                         if (brick_idx < positions.size() && positions[brick_idx] &&
                             brick_idx < rects.size() && rects[brick_idx]) {
                             
                             auto &brPos = positions[brick_idx];
                             auto &brRect = rects[brick_idx];

                             bool collisionX = bPos.getX() < brPos->getX() + brRect->getWidth() &&
                                               bPos.getX() + bRect.getWidth() > brPos->getX();
                             
                             bool collisionY = bPos.getY() < brPos->getY() + brRect->getHeight() &&
                                               bPos.getY() + bRect.getHeight() > brPos->getY();

                             if (collisionX && collisionY) {
                                 // Simple logic: Reverse Y usually, but ideally should check overlap
                                 bVel.setVy(-bVel.getVy());
                                 brick.isDestroyed = true;
                                 registry.killEntity(engine::ecs::Entity(brick_idx));
                             }
                         }
                    }
                }
            }
    };
}
