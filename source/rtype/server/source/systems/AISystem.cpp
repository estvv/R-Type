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
                              engine::ecs::SparseArray<rtype::components::Speed> &speeds) -> void
    {
        this->_timer.restart();

        for (auto &&[i, pos, vel, ai, weapon] : engine::ecs::Zipper(positions, velocities, ais, weapons)) {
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

            if (ai.getType() & server::components::AIPatternType::SHOOT_ON_SIGHT) {
                this->_updateShootOnSightPattern(r, pos, weapon);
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
}
