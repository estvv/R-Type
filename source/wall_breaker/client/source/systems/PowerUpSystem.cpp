/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** PowerUpSystem
*/

#include "wall_breaker/systems/PowerUpSystem.hpp"

namespace wall_breaker::systems
{
    auto PowerUpSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<wall_breaker::components::PowerUp> &powerups,
                                   engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities,
                                   engine::ecs::SparseArray<engine::components::Rectangle> &rects) -> void
    {
        auto &paddles = registry.getComponents<wall_breaker::components::Paddle>();
        auto &pPositions = registry.getComponents<engine::components::Position>();
        auto &pRects = registry.getComponents<engine::components::Rectangle>();

        for (auto &&[idx, powerup, pos, vel, rect] : engine::ecs::Zipper(powerups, positions, velocities, rects)) {
            pos.setX(pos.getX() + vel.getVx());
            pos.setY(pos.getY() + vel.getVy());

            if (pos.getY() > 1080) {
                registry.killEntity(engine::ecs::Entity(idx));
                continue;
            }

            for (auto &&[pIdx, paddle, pPos, pRect] : engine::ecs::Zipper(paddles, pPositions, pRects)) {
                bool collisionX = pos.getX() < pPos.getX() + pRect.getWidth() && pos.getX() + rect.getWidth() > pPos.getX();
                bool collisionY = pos.getY() < pPos.getY() + pRect.getHeight() && pos.getY() + rect.getHeight() > pPos.getY();

                if (collisionX && collisionY) {
                    this->_applyPowerUp(pRect, powerup.type);
                    registry.killEntity(engine::ecs::Entity(idx));
                }
            }
        }
    }

    auto PowerUpSystem::_applyPowerUp(engine::components::Rectangle &pRect, wall_breaker::components::PowerUpType type) -> void
    {
        if (type == wall_breaker::components::PowerUpType::LargerPaddle) {
            pRect.setWidth(pRect.getWidth() + 50);
        } else if (type == wall_breaker::components::PowerUpType::SmallerPaddle) {
            if (pRect.getWidth() > 50) {
                pRect.setWidth(pRect.getWidth() - 50);
            }
        }
    }
}
