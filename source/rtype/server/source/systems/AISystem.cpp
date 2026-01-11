/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AISystem.cpp
*/

#include "systems/AISystem.hpp"

namespace server::systems
{
    AISystem::AISystem(const std::shared_ptr<engine::managers::EventManager> &event) :
        _event(event)
    {
    }

    auto AISystem::operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities,
                              engine::ecs::SparseArray<server::components::AIPattern> &ais, engine::ecs::SparseArray<rtype::components::Weapon> &weapons,
                              engine::ecs::SparseArray<rtype::components::Speed> &speeds, engine::ecs::SparseArray<rtype::components::Range> &ranges,
                              engine::ecs::SparseArray<rtype::components::Rate> &rates, engine::ecs::SparseArray<rtype::components::Hitbox> &hitboxes) -> void
    {
        this->_timer.restart();

        for (auto &&[i, pos, vel, ai] : engine::ecs::Zipper(positions, velocities, ais)) {
            float speed = 100.0F;
            if (r.entityHasComponent<rtype::components::Speed>(speeds, i)) {
                speed = speeds[i]->getSpeed();
            }

            if (ai.getStartX() == -1.0F) {
                ai.setStartX(static_cast<float>(pos.getX()));
                ai.setStartY(static_cast<float>(pos.getY()));
            }

            if (ai.getType() & server::components::AIPatternType::VERTICAL) {
                this->_updateVerticalPattern(r, pos, vel, ai, i, speed);
            }

            if (ai.getType() & server::components::AIPatternType::SHOOT_ON_SIGHT && r.entityHasComponent<rtype::components::Weapon>(weapons, i)) {
                this->_updateShootOnSightPattern(r, pos, *weapons[i]);
            }

            if (ai.getType() & server::components::AIPatternType::TRACKER && r.entityHasComponent<rtype::components::Range>(ranges, i) && r.entityHasComponent<rtype::components::Rate>(rates, i)) {
                this->_updateTrackerPattern(r, pos, vel, *ranges[i], *rates[i], *hitboxes[i], i, speed);
            }
        }
    }

    auto AISystem::_updateVerticalPattern(engine::ecs::Registry &r, engine::components::Position &pos, game::components::Velocity &vel, server::components::AIPattern &ai, std::size_t entityId,
                                          float speed) -> void
    {
        auto &netIds = r.getComponents<game::components::NetworkID>();
        float amplitude = 100.0F;
        float currentY = static_cast<float>(pos.getY());
        float startY = ai.getStartY();

        bool velocityChanged = false;

        if (vel.getVy() == 0) {
            vel.setVy(static_cast<int16_t>(speed));
            velocityChanged = true;
        }

        if (currentY <= startY - amplitude && vel.getVy() < 0) {
            vel.setVy(static_cast<int16_t>(speed));
            velocityChanged = true;
        } else if (currentY >= startY + amplitude && vel.getVy() > 0) {
            vel.setVy(static_cast<int16_t>(-speed));
            velocityChanged = true;
        }

        if (velocityChanged && entityId < netIds.size() && netIds[entityId]) {
            this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), vel.getVy()));
        }
    }

    auto AISystem::_updateShootOnSightPattern(engine::ecs::Registry &r, engine::components::Position &pos, rtype::components::Weapon &weapon) -> void
    {
        auto &types = r.getComponents<rtype::components::Type>();
        auto &positions = r.getComponents<engine::components::Position>();

        if (!weapon.isShootingRequest() && weapon.getCooldown() <= 0) {
            bool playerInSight = false;

            for (auto &&[j, targetPos, type] : engine::ecs::Zipper(positions, types)) {
                if (type.getType() == static_cast<int>(rtype::enums::EntityType::PLAYER)) {
                    float targetX = static_cast<float>(targetPos.getX());
                    float targetY = static_cast<float>(targetPos.getY());
                    float myX = static_cast<float>(pos.getX());
                    float myY = static_cast<float>(pos.getY());

                    if (targetX < myX && (myX - targetX) < 1000.0F && std::abs(targetY - myY) < 80.0F) {
                        playerInSight = true;
                        break;
                    }
                }
            }

            if (playerInSight) {
                weapon.setShootingRequest(true);
            }
        }
    }

    auto AISystem::_updateTrackerPattern(engine::ecs::Registry &r, engine::components::Position &pos, game::components::Velocity &vel, rtype::components::Range &range, rtype::components::Rate &rate,
                                         rtype::components::Hitbox &hitbox, std::size_t entityId, float speed) -> void
    {
        auto &positions = r.getComponents<engine::components::Position>();
        auto &targetHitbox = r.getComponents<rtype::components::Hitbox>();
        auto &netIds = r.getComponents<game::components::NetworkID>();

        engine::math::Point2D<uint16_t> bestTarget = {0, 0};
        float minDistSq = std::numeric_limits<float>::max();
        bool found = false;

        for (auto &&[j, targetPos, targetHit] : engine::ecs::Zipper(positions, targetHitbox)) {
            if (entityId == j) {
                continue;
            }

            int myMask = static_cast<int>(hitbox.getMask());
            int targetType = static_cast<int>(targetHit.getType());
            bool isTargetable = (myMask & targetType);

            if (isTargetable) {
                float dx = static_cast<float>(targetPos.getX()) - static_cast<float>(pos.getX());
                float dy = static_cast<float>(targetPos.getY()) - static_cast<float>(pos.getY());
                float distSq = (dx * dx) + (dy * dy);

                if (distSq < (range.getMax() * range.getMax()) && distSq < minDistSq) {
                    minDistSq = distSq;
                    bestTarget = engine::math::Point2D<uint16_t>(static_cast<uint16_t>(targetPos.getX()), static_cast<uint16_t>(targetPos.getY()));
                    found = true;
                }
            }
        }

        if (!found) {
            return;
        }

        float targetDirX = static_cast<float>(bestTarget.getX()) - static_cast<float>(pos.getX());
        float targetDirY = static_cast<float>(bestTarget.getY()) - static_cast<float>(pos.getY());
        float length = std::sqrt((targetDirX * targetDirX) + (targetDirY * targetDirY));

        if (length != 0) {
            float currentVx = static_cast<float>(vel.getVx());
            float currentVy = static_cast<float>(vel.getVy());

            targetDirX /= length;
            targetDirY /= length;

            float newVx = currentVx + ((targetDirX * speed - currentVx) * rate.getRate());
            float newVy = currentVy + ((targetDirY * speed - currentVy) * rate.getRate());
            float newLength = std::sqrt((newVx * newVx) + (newVy * newVy));

            if (newLength != 0) {
                int16_t finalVx = static_cast<int16_t>((newVx / newLength) * speed);
                int16_t finalVy = static_cast<int16_t>((newVy / newLength) * speed);

                if (finalVx != vel.getVx() || finalVy != vel.getVy()) {
                    vel.setVx(finalVx);
                    vel.setVy(finalVy);

                    if (entityId < netIds.size() && netIds[entityId]) {
                        this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), vel.getVy()));
                    }
                }
            }
        }
    }
}
