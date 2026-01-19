/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** BallSystem
*/

#pragma once

#include "components/Ball.hpp"
#include "components/Paddle.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Velocity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

namespace pong::systems
{
    class BallSystem
    {
        public:
            BallSystem() = default;

            void operator()(engine::ecs::Registry &registry,
                            engine::ecs::SparseArray<pong::components::Ball> &balls,
                            engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<game::components::Velocity> &velocities,
                            engine::ecs::SparseArray<engine::components::Rectangle> &rects)
            {
                auto &paddles = registry.getComponents<pong::components::Paddle>();
                // We need access to positions/rects for collision check.
                // Since we already have references to positions/rects sparse arrays passed as arguments, we can use them.

                for (auto &&[ball_idx, ball, bPos, bVel, bRect] : engine::ecs::Zipper(balls, positions, velocities, rects)) {
                    // Update Position
                    bPos.setX(bPos.getX() + bVel.getVx());
                    bPos.setY(bPos.getY() + bVel.getVy());

                    // Wall Collision (Top/Bottom)
                    if (bPos.getY() <= 0) {
                        bPos.setY(0);
                        bVel.setVy(-bVel.getVy());
                    }
                    if (bPos.getY() + bRect.getHeight() >= 1080) {
                        bPos.setY(1080 - static_cast<int16_t>(bRect.getHeight()));
                        bVel.setVy(-bVel.getVy());
                    }

                    // Reset if out of bounds (Left/Right)
                    if (bPos.getX() < -100 || bPos.getX() > 2000) {
                        bPos.setX(1920 / 2 - 10);
                        bPos.setY(1080 / 2 - 10);
                        bVel.setVx(-bVel.getVx()); // Switch server side or random ideally
                    }

                    // Paddle Collision
                    // Iterate over all paddles
                    for (auto &&[paddle_idx, paddle] : engine::ecs::Zipper(paddles)) {
                         // Check if paddle entity has position and rectangle
                         if (paddle_idx < positions.size() && positions[paddle_idx] &&
                             paddle_idx < rects.size() && rects[paddle_idx]) {

                             auto &pPos = positions[paddle_idx];
                             auto &pRect = rects[paddle_idx];

                             // AABB Collision
                             bool collisionX = bPos.getX() < pPos->getX() + pRect->getWidth() &&
                                               bPos.getX() + bRect.getWidth() > pPos->getX();

                             bool collisionY = bPos.getY() < pPos->getY() + pRect->getHeight() &&
                                               bPos.getY() + bRect.getHeight() > pPos->getY();

                             if (collisionX && collisionY) {
                                 // Simple bounce
                                 bVel.setVx(-bVel.getVx());

                                 // Prevent sticking by pushing out
                                 if (bVel.getVx() > 0) { // Moving right, hit left paddle? No, moving right means hit left side of something?
                                     // If we are moving right and hit something, we must have hit the left side of the right paddle.
                                     // But let's just use the relative position to be sure or just push based on velocity

                                     // Simplification:
                                     // If we hit Player 1 (Left), we are usually moving Left. Push Right.
                                     // If we hit Player 2 (Right), we are usually moving Right. Push Left.

                                     if (paddle.id == pong::components::PlayerID::PLAYER_1) {
                                          bPos.setX(pPos->getX() + static_cast<int16_t>(pRect->getWidth()) + 1);
                                          if (bVel.getVx() < 0) bVel.setVx(-bVel.getVx());
                                     } else {
                                          bPos.setX(pPos->getX() - static_cast<int16_t>(bRect.getWidth()) - 1);
                                          if (bVel.getVx() > 0) bVel.setVx(-bVel.getVx());
                                     }
                                 } else {
                                     // Moving left
                                      if (paddle.id == pong::components::PlayerID::PLAYER_1) {
                                          bPos.setX(pPos->getX() + static_cast<int16_t>(pRect->getWidth()) + 1);
                                          if (bVel.getVx() < 0) bVel.setVx(-bVel.getVx());
                                     } else {
                                          bPos.setX(pPos->getX() - static_cast<int16_t>(bRect.getWidth()) - 1);
                                          if (bVel.getVx() > 0) bVel.setVx(-bVel.getVx());
                                     }
                                 }
                             }
                         }
                    }
                }
            }
    };
}
