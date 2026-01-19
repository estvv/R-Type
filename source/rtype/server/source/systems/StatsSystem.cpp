/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** StatsSystem
*/

#include "systems/StatsSystem.hpp"
#include "logic/RTypeLogic.hpp"

namespace server::systems
{
    StatsSystem::StatsSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _eventManager(eventManager)
    {
    }

    auto StatsSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<rtype::components::PlayerStats> &) -> void
    {
    }

    auto StatsSystem::onBulletFired(const server::events::BulletFiredEvent &event) -> void
    {
        this->_bulletToPlayer[event.getBulletId()] = event.getOwnerId();
    }

    auto StatsSystem::onEntityCollision(engine::ecs::Registry &registry, const rtype::events::EntityCollisionEvent &event) -> void
    {
        auto getInfo = [&registry](uint32_t netId) -> std::pair<engine::ecs::Entity, rtype::components::HitboxType> {
            try {
                auto ent = rtype::logic::findEntityByNetworkID(registry, netId);
                auto &hitboxes = registry.getComponents<rtype::components::Hitbox>();
                if (ent < hitboxes.size() && hitboxes[ent]) {
                    return {ent, hitboxes[ent]->getType()};
                }
            } catch (const std::exception &e) {
                engine::logger::Logger::debug("StatsSystem: Failed to get entity info: " + std::string(e.what()));
            }
            return {engine::ecs::Entity(0), rtype::components::HitboxType::NONE};
        };

        auto [entA, typeA] = getInfo(event.getNetworkIdA());
        auto [entB, typeB] = getInfo(event.getNetworkIdB());

        if (typeA == rtype::components::HitboxType::NONE || typeB == rtype::components::HitboxType::NONE)
            return;

        auto checkBulletHit = [this, &registry](uint32_t bulletNetId, rtype::components::HitboxType bulletType, rtype::components::HitboxType targetType) -> void {
            if (bulletType == rtype::components::HitboxType::ALLY_BULLET && targetType == rtype::components::HitboxType::ENEMY) {
                if (this->_bulletToPlayer.contains(bulletNetId)) {
                    uint32_t ownerId = this->_bulletToPlayer[bulletNetId];
                    try {
                        auto ownerEnt = rtype::logic::findEntityByNetworkID(registry, ownerId);
                        auto &stats = registry.getComponents<rtype::components::PlayerStats>();
                        if (ownerEnt < stats.size() && stats[ownerEnt]) {
                            stats[ownerEnt]->bulletsHit++;
                        }
                    } catch (const std::exception &e) {
                        engine::logger::Logger::debug("StatsSystem: Failed to update bullets hit: " + std::string(e.what()));
                    }
                    this->_bulletToPlayer.erase(bulletNetId);
                }
            }
        };

        checkBulletHit(event.getNetworkIdA(), typeA, typeB);
        checkBulletHit(event.getNetworkIdB(), typeB, typeA);

        auto checkPowerUp = [&registry](uint32_t entNetId, rtype::components::HitboxType type, rtype::components::HitboxType targetType) -> void {
            if (type == rtype::components::HitboxType::ALLY && (targetType == rtype::components::HitboxType::ALLY_POWERUP || targetType == rtype::components::HitboxType::PICKUP)) {
                try {
                    auto ent = rtype::logic::findEntityByNetworkID(registry, entNetId);
                    auto &stats = registry.getComponents<rtype::components::PlayerStats>();
                    if (ent < stats.size() && stats[ent]) {
                        stats[ent]->powerUpsTaken++;
                    }
                } catch (const std::exception &e) {
                    engine::logger::Logger::debug("StatsSystem: Failed to update powerups taken: " + std::string(e.what()));
                }
            }
        };

        checkPowerUp(event.getNetworkIdA(), typeA, typeB);
        checkPowerUp(event.getNetworkIdB(), typeB, typeA);
    }
}
