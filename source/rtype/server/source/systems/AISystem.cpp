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

    auto AISystem::operator()(Registry &r, engine::ecs::SparseArray<Position> &positions, engine::ecs::SparseArray<Velocity> &velocities, engine::ecs::SparseArray<AIPattern> &ais,
                              engine::ecs::SparseArray<Weapon> &weapons, engine::ecs::SparseArray<Speed> &speeds, engine::ecs::SparseArray<Range> &ranges, engine::ecs::SparseArray<Rate> &rates,
                              engine::ecs::SparseArray<Hitbox> &hitboxes, engine::ecs::SparseArray<Scroll> &scrolls) -> void
    {
        double dt = this->_timer.getSeconds();
        this->_timer.restart();

        for (auto &&[i, pos, vel, ai] : engine::ecs::Zipper(positions, velocities, ais)) {
            float speed = 100.0F;
            if (r.entityHasComponent<Speed>(speeds, i)) {
                speed = speeds[i]->getSpeed();
            }

            if (ai.getStartX() == -1.0F) {
                ai.setStartX(static_cast<float>(pos.getX()));
                ai.setStartY(static_cast<float>(pos.getY()));
            }

            if (ai.getType() & AIPatternType::VERTICAL) {
                this->_updateVerticalPattern(r, pos, vel, ai, i, speed);
            }

            if (ai.getType() & server::components::AIPatternType::SHOOT_ON_SIGHT && r.entityHasComponent<rtype::components::Weapon>(weapons, i)) {
                this->_updateShootOnSightPattern(r, pos, *weapons[i], ai);
            }

            if (ai.getType() & AIPatternType::TRACKER && r.entityHasComponent<Range>(ranges, i) && r.entityHasComponent<Rate>(rates, i)) {
                this->_updateTrackerPattern(r, pos, vel, ai, *ranges[i], *rates[i], *hitboxes[i], i, speed, dt);
            }

            if (ai.getType() & AIPatternType::PATROL_ATTACK) {
                this->_updatePatrolAttackPattern(r, pos, vel, ai, i, speed);
            }

            if (ai.getType() & AIPatternType::GUARD && r.entityHasComponent<Weapon>(weapons, i)) {
                this->_updateGuardPattern(r, pos, vel, ai, *weapons[i], i, speed, dt);
            }

            if (ai.getType() & AIPatternType::BOSS && r.entityHasComponent<Weapon>(weapons, i)) {
                this->_updateBossPattern(r, pos, vel, ai, *weapons[i], i, speed, scrolls);
            }
        }
    }

    auto AISystem::_updateVerticalPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, std::size_t entityId, float speed) -> void
    {
        auto &netIds = r.getComponents<NetworkID>();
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

        if (velocityChanged) {
            this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), vel.getVy()));
        }
    }

    auto AISystem::_updateShootOnSightPattern(engine::ecs::Registry &r, engine::components::Position &pos, rtype::components::Weapon &weapon, server::components::AIPattern &ai) -> void
    {
        auto &types = r.getComponents<rtype::components::Type>();
        auto &positions = r.getComponents<engine::components::Position>();
        float sightRange = ai.getParam(server::components::AIPatternType::SHOOT_ON_SIGHT, "sight_range", 1000.0F);
        float sightToleranceY = ai.getParam(server::components::AIPatternType::SHOOT_ON_SIGHT, "sight_tolerance_y", 80.0F);

        if (!weapon.isShootingRequest() && weapon.getCooldown() <= 0) {
            bool playerInSight = false;

            for (auto &&[j, targetPos, type] : engine::ecs::Zipper(positions, types)) {
                if (type.getType() == static_cast<int>(rtype::enums::EntityType::PLAYER)) {
                    float targetX = static_cast<float>(targetPos.getX());
                    float targetY = static_cast<float>(targetPos.getY());
                    float myX = static_cast<float>(pos.getX());
                    float myY = static_cast<float>(pos.getY());

                    if (targetX < myX && (myX - targetX) < sightRange && std::abs(targetY - myY) < sightToleranceY) {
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

    auto AISystem::_handleTrackerTimer(Velocity &vel, Hitbox &hitbox, AIPattern &ai, float speed) -> bool
    {
        if (ai.getTrackingTime() <= 2.0) {
            return false;
        }
        vel.setVy(0);

        bool isPlayerMissile = (static_cast<int>(hitbox.getMask()) & static_cast<int>(rtype::components::HitboxType::ENEMY));

        if (isPlayerMissile) {
            vel.setVx(static_cast<int16_t>(speed));
        } else {
            vel.setVx(static_cast<int16_t>(-speed));
        }

        return true;
    }

    auto AISystem::_findNearestTarget(Registry &r, Position &pos, Hitbox &hitbox, Range &range, std::size_t entityId) -> std::optional<engine::math::Point2D<uint16_t>>
    {
        auto &positions = r.getComponents<engine::components::Position>();
        auto &targetHitbox = r.getComponents<rtype::components::Hitbox>();
        engine::math::Point2D<uint16_t> nearestTarget = {0, 0};
        float minDistSq = std::numeric_limits<float>::max();
        bool found = false;

        for (auto &&[j, targetPos, targetHit] : engine::ecs::Zipper(positions, targetHitbox)) {
            if (entityId == j) {
                continue;
            }

            int myMask = static_cast<int>(hitbox.getMask());
            int targetType = static_cast<int>(targetHit.getType());

            if (myMask & targetType) {
                float dx = static_cast<float>(targetPos.getX()) - static_cast<float>(pos.getX());
                float dy = static_cast<float>(targetPos.getY()) - static_cast<float>(pos.getY());
                float distSq = (dx * dx) + (dy * dy);

                if (distSq < (range.getMax() * range.getMax()) && distSq < minDistSq) {
                    minDistSq = distSq;
                    nearestTarget = engine::math::Point2D<uint16_t>(static_cast<uint16_t>(targetPos.getX()), static_cast<uint16_t>(targetPos.getY()));
                    found = true;
                }
            }
        }

        if (found) {
            return nearestTarget;
        }

        return std::nullopt;
    }

    auto AISystem::_applyTracker(engine::ecs::Registry &r, engine::components::Position &pos, game::components::Velocity &vel, rtype::components::Rate &rate, server::components::AIPattern &ai,
                                 std::size_t entityId, float speed, double dt, const engine::math::Point2D<uint16_t> &target) -> void
    {
        ai.addTrackerTime(dt);

        float targetDirX = static_cast<float>(target.getX()) - static_cast<float>(pos.getX());
        float targetDirY = static_cast<float>(target.getY()) - static_cast<float>(pos.getY());
        float length = std::sqrt((targetDirX * targetDirX) + (targetDirY * targetDirY));

        if (length == 0.0F) {
            return;
        }

        float currentVx = static_cast<float>(vel.getVx());
        float currentVy = static_cast<float>(vel.getVy());

        targetDirX /= length;
        targetDirY /= length;

        float newVx = currentVx + ((targetDirX * speed - currentVx) * rate.getRate());
        float newVy = currentVy + ((targetDirY * speed - currentVy) * rate.getRate());
        float newLength = std::sqrt((newVx * newVx) + (newVy * newVy));

        if (newLength != 0.0F) {
            int16_t finalVx = static_cast<int16_t>((newVx / newLength) * speed);
            int16_t finalVy = static_cast<int16_t>((newVy / newLength) * speed);

            if (finalVx != vel.getVx() || finalVy != vel.getVy()) {
                vel.setVx(finalVx);
                vel.setVy(finalVy);

                auto &netIds = r.getComponents<game::components::NetworkID>();

                if (entityId < netIds.size() && netIds[entityId]) {
                    this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), vel.getVy()));
                }
            }
        }
    }

    auto AISystem::_updateTrackerPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, Range &range, Rate &rate, Hitbox &hitbox, std::size_t entityId, float speed, double dt) -> void
    {
        if (this->_handleTrackerTimer(vel, hitbox, ai, speed)) {
            return;
        }

        auto target = this->_findNearestTarget(r, pos, hitbox, range, entityId);

        if (target.has_value()) {
            this->_applyTracker(r, pos, vel, rate, ai, entityId, speed, dt, target.value());
        } else {
            ai.resetTrackingTime();
        }
    }

    auto AISystem::_updatePatrolAttackPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, std::size_t entityId, float speed) -> void
    {
        auto &netIds = r.getComponents<game::components::NetworkID>();
        auto &rectangles = r.getComponents<engine::components::Rectangle>();
        auto &positions = r.getComponents<engine::components::Position>();
        auto &types = r.getComponents<rtype::components::Type>();

        bool playerInSight = false;
        float myY = static_cast<float>(pos.getY());
        float myHeight = 32.0F;

        if (entityId < rectangles.size() && rectangles[entityId]) {
            myHeight = rectangles[entityId]->getHeight();
        }

        for (auto &&[j, targetPos, type] : engine::ecs::Zipper(positions, types)) {
            if (type.getType() == static_cast<int>(rtype::enums::EntityType::PLAYER)) {
                float pY = static_cast<float>(targetPos.getY());
                float pH = 32.0F;

                if (j < rectangles.size() && rectangles[j]) {
                    pH = rectangles[j]->getHeight();
                }

                if (myY < pY + pH && myY + myHeight > pY) {
                    playerInSight = true;
                    break;
                }
            }
        }

        float startX = ai.getStartX();
        float startY = ai.getStartY();
        float currentX = static_cast<float>(pos.getX());
        float currentY = static_cast<float>(pos.getY());

        int16_t targetVx = 0;
        int16_t targetVy = vel.getVy();

        if (playerInSight) {
            targetVx = static_cast<int16_t>(-speed);
            targetVy = 0;
        } else {
            if (currentX < startX - 5.0F) {
                targetVx = static_cast<int16_t>(speed);
                targetVy = 0;
            } else {
                targetVx = 0;

                float amplitude = 100.0F;

                if (targetVy == 0) {
                    targetVy = static_cast<int16_t>(speed);
                }

                if (currentY <= startY - amplitude && targetVy < 0) {
                    targetVy = static_cast<int16_t>(speed);
                } else if (currentY >= startY + amplitude && targetVy > 0) {
                    targetVy = static_cast<int16_t>(-speed);
                }
            }
        }

        if (vel.getVx() != targetVx || vel.getVy() != targetVy) {
            vel.setVx(targetVx);
            vel.setVy(targetVy);

            if (entityId < netIds.size() && netIds[entityId]) {
                this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), vel.getVy()));
            }
        }
    }

    auto AISystem::_updateGuardPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, Weapon &weapon, std::size_t entityId, float speed, double dt) -> void
    {
        auto &netIds = r.getComponents<NetworkID>();
        auto &positions = r.getComponents<engine::components::Position>();
        auto &types = r.getComponents<rtype::components::Type>();
        float shootRange = ai.getParam(AIPatternType::GUARD, "range", 500.0F);
        float shootTimer = ai.getParam(AIPatternType::GUARD, "shoot_timer", 0.0F);
        bool playerInRange = false;
        float myX = static_cast<float>(pos.getX());
        float myY = static_cast<float>(pos.getY());

        for (auto &&[j, targetPos, type] : engine::ecs::Zipper(positions, types)) {
            if (type.getType() == static_cast<int>(rtype::enums::EntityType::PLAYER)) {
                float pX = static_cast<float>(targetPos.getX());
                float pY = static_cast<float>(targetPos.getY());

                if (pX < myX && (myX - pX) <= shootRange) {
                    if (std::abs(pY - myY) < 300.0F) {
                        playerInRange = true;
                        break;
                    }
                }
            }
        }

        if (playerInRange) {
            shootTimer = 2.0F;
        } else if (shootTimer > 0) {
            shootTimer -= static_cast<float>(dt);
        }

        ai.setParam(AIPatternType::GUARD, "shoot_timer", shootTimer);

        if (shootTimer > 0) {
            auto &hitboxes = r.getComponents<Hitbox>();
            auto &ranges = r.getComponents<Range>();

            if (entityId < hitboxes.size() && hitboxes[entityId] && entityId < ranges.size() && ranges[entityId]) {
                if (this->_findNearestTarget(r, pos, *hitboxes[entityId], *ranges[entityId], entityId) && weapon.getCooldown() <= 0) {
                    weapon.setShootingRequest(true);
                }
            }
        }

        int16_t targetVy = 0;
        int16_t targetVx = static_cast<int16_t>(-speed);

        if (vel.getVx() != targetVx || vel.getVy() != targetVy) {
            vel.setVx(targetVx);
            vel.setVy(targetVy);

            if (entityId < netIds.size() && netIds[entityId]) {
                this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), vel.getVy()));
            }
        }
    }

    auto AISystem::_updateBossPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, Weapon &weapon, std::size_t entityId, float speed, engine::ecs::SparseArray<Scroll> &scrolls) -> void
    {
        float targetX = ai.getParam(AIPatternType::BOSS, "stop_x", 1500.0F);
        float currentX = static_cast<float>(pos.getX());
        float dx = targetX - currentX;
        float distance = std::sqrt(dx * dx);

        auto &netIds = r.getComponents<NetworkID>();

        if (distance > 10.0F) {
            float vx = (dx / distance) * speed;

            if (vel.getVx() != static_cast<int16_t>(vx)) {
                vel.setVx(static_cast<int16_t>(vx));

                if (entityId < netIds.size() && netIds[entityId]) {
                    this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), 0));
                }
            }
        } else {
            if (vel.getVx() != 0 || vel.getVy() != 0) {
                vel.setVx(0);
                vel.setVy(0);
                if (entityId < netIds.size() && netIds[entityId]) {
                    this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), 0, 0));
                }
            }

            for (auto &&[j, scroll] : engine::ecs::Zipper(scrolls)) {
                if (scroll.getSpeed() != 0) {
                    scroll.setSpeed(0);
                    this->_event->publish(rtype::events::GameUpdateScrollEvent(rtype::enums::EventOrigin::LOCAL, 0, scroll.getOffset()));
                }
            }
        }
        if (weapon.getCooldown() <= 0) {
            weapon.setShootingRequest(true);
        }
    }
}
