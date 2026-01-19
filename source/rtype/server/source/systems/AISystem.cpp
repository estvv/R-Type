/*
** EPITECH PROJECT, 2026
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
                              engine::ecs::SparseArray<Hitbox> &hitboxes, engine::ecs::SparseArray<Life> &lives, engine::ecs::SparseArray<State> &states) -> void
    {
        double dt = this->_timer.getSeconds();
        this->_timer.restart();
        this->_globalTime += dt;

        bool bossEnraged = false;
        for (auto &&[i, ai, life] : engine::ecs::Zipper(ais, lives)) {
            if (ai.getType() & AIPatternType::BOSS) {
                if (life.getHealth() <= life.getMaxHealth() / 2) {
                    bossEnraged = true;
                    break;
                }
            }
        }

        float bossSpeedMultiplier = bossEnraged ? 2.5F : 1.0F;
        this->_bossPhase += dt * static_cast<double>(bossSpeedMultiplier);

        std::vector<VelocityUpdate> updates;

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
                this->_updateVerticalPattern(r, pos, vel, ai, i, speed, updates);
            }

            if (ai.getType() & server::components::AIPatternType::SHOOT_ON_SIGHT && r.entityHasComponent<rtype::components::Weapon>(weapons, i)) {
                this->_updateShootOnSightPattern(r, pos, *weapons[i], ai);
            }

            if (ai.getType() & AIPatternType::TRACKER && r.entityHasComponent<Range>(ranges, i) && r.entityHasComponent<Rate>(rates, i)) {
                this->_updateTrackerPattern(r, pos, vel, ai, *ranges[i], *rates[i], *hitboxes[i], i, speed, dt, updates, *states[i]);
            }

            if (ai.getType() & AIPatternType::PATROL_ATTACK) {
                this->_updatePatrolAttackPattern(r, pos, vel, ai, i, speed);
            }

            if (ai.getType() & AIPatternType::GUARD && r.entityHasComponent<Weapon>(weapons, i)) {
                this->_updateGuardPattern(r, pos, vel, ai, *weapons[i], i, speed, dt);
            }

            if (ai.getType() & AIPatternType::BOSS) {
                Weapon *weapon = nullptr;
                if (r.entityHasComponent<Weapon>(weapons, i)) {
                    weapon = &(*weapons[i]);
                }
                this->_updateBossPattern(r, pos, vel, ai, weapon, i, speed, bossEnraged);
            }
        }

        for (const auto &u : updates) {
            this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, u.networkId, u.vx, u.vy));
        }
    }

    auto AISystem::_updateVerticalPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, std::size_t entityId, float baseSpeed, std::vector<VelocityUpdate> &updates) -> void
    {
        auto &netIds = r.getComponents<NetworkID>();
        float amplitude = ai.getParam(AIPatternType::VERTICAL, "amplitude", 100.0F);
        float speed = ai.getParam(AIPatternType::VERTICAL, "speed", baseSpeed);
        float direction = ai.getParam(AIPatternType::VERTICAL, "direction", -1.0F);
        float currentY = static_cast<float>(pos.getY());
        float startY = ai.getStartY();

        bool velocityChanged = false;

        int16_t targetVx = static_cast<int16_t>(-speed);
        if (vel.getVx() != targetVx) {
            vel.setVx(targetVx);
            velocityChanged = true;
        }

        if (vel.getVy() == 0) {
            vel.setVy(static_cast<int16_t>(-1.0F * direction * speed));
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
            updates.push_back({netIds[entityId]->getID(), vel.getVx(), vel.getVy()});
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

    auto AISystem::_findNearestTarget(Registry &r, Position &pos, Hitbox &hitbox, Range &range, std::size_t entityId) -> std::optional<engine::math::Point2D<int16_t>>
    {
        auto &positions = r.getComponents<engine::components::Position>();
        auto &targetHitbox = r.getComponents<rtype::components::Hitbox>();
        auto &lives = r.getComponents<rtype::components::Life>();
        engine::math::Point2D<int16_t> nearestTarget = {0, 0};
        float minDistSq = std::numeric_limits<float>::max();
        bool found = false;

        for (auto &&[j, targetPos, targetHit] : engine::ecs::Zipper(positions, targetHitbox)) {
            if (entityId == j) {
                continue;
            }

            auto type = targetHit.getType();
            if (type == rtype::components::HitboxType::ALLY_BULLET || type == rtype::components::HitboxType::ENEMY_BULLET) {
                continue;
            }

            if (j < lives.size() && lives[j] && lives[j]->isInvincible()) {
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
                    nearestTarget = engine::math::Point2D<int16_t>(targetPos.getX(), targetPos.getY());
                    found = true;
                }
            }
        }

        if (found) {
            return nearestTarget;
        }

        return std::nullopt;
    }

    auto AISystem::_applyTracker(engine::ecs::Registry &r, engine::components::Position &pos, game::components::Velocity &vel, rtype::components::Rate &rate, std::size_t entityId, float speed,
                                 const engine::math::Point2D<int16_t> &target, std::vector<VelocityUpdate> &updates) -> void
    {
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
                    updates.push_back({netIds[entityId]->getID(), vel.getVx(), vel.getVy()});
                }
            }
        }
    }

    auto AISystem::_updateTrackerPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, Range &range, Rate &rate, Hitbox &hitbox, std::size_t entityId, float speed, double dt,
                                         std::vector<VelocityUpdate> &updates, State &states) -> void
    {
        float currentTime = ai.getParam(AIPatternType::TRACKER, "current_time");

        currentTime += static_cast<float>(dt);
        ai.setParam(AIPatternType::TRACKER, "current_time", currentTime);

        if (currentTime >= ai.getParam(AIPatternType::TRACKER, "tracking_delay", 2.0F)) {
            states.setNewState(8);
            return;
        }

        auto target = this->_findNearestTarget(r, pos, hitbox, range, entityId);

        if (target.has_value()) {
            this->_applyTracker(r, pos, vel, rate, entityId, speed, target.value(), updates);
        }
    }

    auto AISystem::_updatePatrolAttackPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, std::size_t entityId, float speed) -> void
    {
        auto &netIds = r.getComponents<game::components::NetworkID>();
        auto &rectangles = r.getComponents<engine::components::Rectangle>();
        auto &positions = r.getComponents<engine::components::Position>();
        auto &types = r.getComponents<rtype::components::Type>();
        auto &states = r.getComponents<engine::components::State>();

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

        if (entityId < states.size() && states[entityId]) {
            auto currentState = states[entityId]->getCurrentState();
            auto targetState = playerInSight ? rtype::enums::STATE_TYPE::MOVING : rtype::enums::STATE_TYPE::DEFAULT;

            if (currentState != targetState) {
                if (entityId < netIds.size() && netIds[entityId]) {
                    this->_event->publish(rtype::events::EntityUpdateStateEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), targetState));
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

    // auto AISystem::_updatePatrolAttackPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, std::size_t entityId, float speed) -> void
    // {
    //     auto &netIds = r.getComponents<game::components::NetworkID>();

    //     vel.setVx(static_cast<int16_t>(-speed));
    //     vel.setVy(0);

    //     if (entityId < netIds.size() && netIds[entityId]) {
    //         this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), vel.getVy()));
    //     }
    // }

    auto AISystem::_updateGuardPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, Weapon &weapon, std::size_t entityId, float speed, double dt) -> void
    {
        auto &netIds = r.getComponents<NetworkID>();
        auto &positions = r.getComponents<engine::components::Position>();
        auto &types = r.getComponents<rtype::components::Type>();
        auto &states = r.getComponents<engine::components::State>();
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

        int16_t targetVy = 0;
        int16_t targetVx = 0;
        auto targetState = rtype::enums::STATE_TYPE::MOVING;

        if (shootTimer > 0) {
            auto &hitboxes = r.getComponents<Hitbox>();
            auto &ranges = r.getComponents<Range>();

            targetVx = 0;
            targetState = rtype::enums::STATE_TYPE::ATTACKING;

            if (entityId < hitboxes.size() && hitboxes[entityId] && entityId < ranges.size() && ranges[entityId]) {
                if (this->_findNearestTarget(r, pos, *hitboxes[entityId], *ranges[entityId], entityId) && weapon.getCooldown() <= 0) {
                    weapon.setShootingRequest(true);
                }
            }
        } else {
            targetVx = static_cast<int16_t>(-speed);
            targetState = rtype::enums::STATE_TYPE::MOVING;
        }

        if (entityId < states.size() && states[entityId]) {
            if (states[entityId]->getCurrentState() != targetState) {
                if (entityId < netIds.size() && netIds[entityId]) {
                    this->_event->publish(rtype::events::EntityUpdateStateEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), targetState));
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

    auto AISystem::_updateBossPattern(Registry &r, Position &, Velocity &vel, AIPattern &, Weapon *weapon, std::size_t entityId, float speed, bool isEnraged) -> void
    {
        if (weapon) {
            weapon->setShootingRequest(true);
            weapon->setFireRate(isEnraged ? 0.4F : 1.0F);
        }

        float effectiveSpeed = isEnraged ? speed * 2.5F : speed;
        float amplitude = 150.0F;
        auto &netIds = r.getComponents<NetworkID>();

        float T = 2.0F * amplitude / speed;
        if (T <= 0)
            T = 1.0F;

        bool moveDown = (static_cast<int>(this->_bossPhase / static_cast<double>(T)) % 2 == 0);
        int16_t vy = moveDown ? static_cast<int16_t>(effectiveSpeed) : static_cast<int16_t>(-effectiveSpeed);

        if (vel.getVy() != vy) {
            vel.setVy(vy);

            if (entityId < netIds.size() && netIds[entityId]) {
                this->_event->publish(rtype::events::EntityUpdateVelocityEvent(rtype::enums::EventOrigin::LOCAL, netIds[entityId]->getID(), vel.getVx(), vel.getVy()));
            }
        }
    }
}
