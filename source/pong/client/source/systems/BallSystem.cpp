/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** BallSystem
*/

#include "pong/systems/BallSystem.hpp"

namespace pong::systems
{
    auto BallSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<pong::components::Ball> &balls, engine::ecs::SparseArray<engine::components::Position> &positions,
                                engine::ecs::SparseArray<game::components::Velocity> &velocities, engine::ecs::SparseArray<engine::components::Rectangle> &rects) -> void
    {
        auto &paddles = registry.getComponents<pong::components::Paddle>();

        for (auto &&[ball_idx, ball, bPos, bVel, bRect] : engine::ecs::Zipper(balls, positions, velocities, rects)) {
            bPos.setX(bPos.getX() + bVel.getVx());
            bPos.setY(bPos.getY() + bVel.getVy());

            if (bPos.getY() <= 0) {
                bPos.setY(0);
                bVel.setVy(-bVel.getVy());
            }
            if (bPos.getY() + bRect.getHeight() >= 1080) {
                bPos.setY(1080 - static_cast<int16_t>(bRect.getHeight()));
                bVel.setVy(-bVel.getVy());
            }

            if (bPos.getX() < -100 || bPos.getX() > 2000) {
                bPos.setX(1920 / 2 - 10);
                bPos.setY(1080 / 2 - 10);

                int16_t newVx = (bVel.getVx() > 0) ? -5 : 5;
                int16_t newVy = (bVel.getVy() > 0) ? 5 : -5;

                bVel.setVx(newVx);
                bVel.setVy(newVy);
            }

            for (auto &&[paddle_idx, paddle] : engine::ecs::Zipper(paddles)) {
                if (paddle_idx < positions.size() && positions[paddle_idx] && paddle_idx < rects.size() && rects[paddle_idx]) {

                    auto &pPos = positions[paddle_idx];
                    auto &pRect = rects[paddle_idx];

                    bool collisionX = bPos.getX() < pPos->getX() + pRect->getWidth() && bPos.getX() + bRect.getWidth() > pPos->getX();
                    bool collisionY = bPos.getY() < pPos->getY() + pRect->getHeight() && bPos.getY() + bRect.getHeight() > pPos->getY();

                    if (collisionX && collisionY) {
                        int16_t vx = bVel.getVx();
                        int16_t vy = bVel.getVy();

                        if (vx > 0) {
                            vx += 1;
                        } else {
                            vx -= 1;
                        }
                        bVel.setVx(-vx);

                        if (vy != 0) {
                            if (vy > 0) {
                                vy += 1;
                            } else {
                                vy -= 1;
                            }
                            bVel.setVy(vy);
                        }

                        if (bVel.getVx() > 0) {
                            if (paddle.id == pong::components::PlayerID::PLAYER_1) {
                                bPos.setX(pPos->getX() + static_cast<int16_t>(pRect->getWidth()) + 1);
                                if (bVel.getVx() < 0) {
                                    bVel.setVx(-bVel.getVx());
                                }
                            } else {
                                bPos.setX(pPos->getX() - static_cast<int16_t>(bRect.getWidth()) - 1);
                                if (bVel.getVx() > 0) {
                                    bVel.setVx(-bVel.getVx());
                                }
                            }
                        } else {
                            if (paddle.id == pong::components::PlayerID::PLAYER_1) {
                                bPos.setX(pPos->getX() + static_cast<int16_t>(pRect->getWidth()) + 1);
                                if (bVel.getVx() < 0) {
                                    bVel.setVx(-bVel.getVx());
                                }
                            } else {
                                bPos.setX(pPos->getX() - static_cast<int16_t>(bRect.getWidth()) - 1);
                                if (bVel.getVx() > 0) {
                                    bVel.setVx(-bVel.getVx());
                                }
                            }
                        }
                    }
                }
            }
        }
    }
}
