/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** DamageSystem
*/

#include "systems/DamageSystem.hpp"

namespace rtype::systems
{
    DamageSystem::DamageSystem(std::shared_ptr<game::network::handlers::ServerHandler> server) :
        _server(std::move(server))
    {
    }

    auto DamageSystem::handleCollision(engine::ecs::Registry &r, const rtype::events::CollisionEvent &event) -> void
    {
        auto processDamage = [&](engine::ecs::Entity damagedEntity, engine::ecs::Entity damagingEntity) -> void {
            auto &life = r.getComponents<rtype::components::Life>();
            auto &damage = r.getComponents<rtype::components::Damage>();

            if (!life[damagedEntity].has_value()) {
                return;
            }

            if (!damage[damagingEntity].has_value()) {
                return;
            }

            auto &healthComp = life[damagedEntity].value();
            auto &damageComp = damage[damagingEntity].value();

            healthComp.setHealth(healthComp.getHealth() - static_cast<float>(damageComp.getDamageAmount()));

            if (healthComp.getHealth() <= 0) {
                this->sendEntityDestroyed(static_cast<int>(damagedEntity));
                r.killEntity(damagedEntity);
            }
        };

        processDamage(event.getEntityA(), event.getEntityB());
    }

    auto DamageSystem::sendEntityDestroyed(int entityId) -> void
    {
        engine::logger::Logger::info("Entity " + std::to_string(entityId) + " destroyed, sending to clients.");
    }
}
