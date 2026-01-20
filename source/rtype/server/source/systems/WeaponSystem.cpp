/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** WeaponSystem
*/

#include "systems/WeaponSystem.hpp"

namespace server::systems
{
    WeaponSystem::WeaponSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _eventManager(eventManager)
    {
    }

    auto WeaponSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Weapon> &weapons)
        -> void
    {
        float dt = static_cast<float>(this->_timer.getSeconds());
        auto &hitboxes = registry.getComponents<rtype::components::Hitbox>();
        auto &rectangles = registry.getComponents<engine::components::Rectangle>();
        auto &scales = registry.getComponents<engine::components::Scale>();
        auto &stats = registry.getComponents<rtype::components::PlayerStats>();
        auto &netIds = registry.getComponents<game::components::NetworkID>();

        this->_timer.restart();

        struct SpawnRequest
        {
            public:
                uint32_t networkId;
                uint8_t projectileRef;
                float x;
                float y;
                float velX;
                float velY;
                uint32_t ownerId;
        };
        std::vector<SpawnRequest> spawnList;

        for (auto &&[i, pos, weapon] : engine::ecs::Zipper(positions, weapons)) {
            weapon.decreaseCooldown(dt);

            if (weapon.isShootingRequest() && weapon.getCooldown() <= 0) {
                weapon.setShootingRequest(false);
                weapon.setCooldown(weapon.getFireRate());

                uint32_t networkId = server::logic::getNextNetworkId();

                float spawnX = pos.getX();
                float spawnY = pos.getY();
                float scale = 1.0F;

                if (registry.entityHasComponent<engine::components::Scale>(scales, i)) {
                    scale = scales[i]->getFactor();
                }

                if (registry.entityHasComponent<engine::components::Rectangle>(rectangles, i) && registry.entityHasComponent<rtype::components::Hitbox>(hitboxes, i)) {
                    float hitboxStartX = static_cast<float>(pos.getX()) + (hitboxes[i]->getLeftMargin() * scale);
                    float hitboxStartY = static_cast<float>(pos.getY()) + (hitboxes[i]->getTopMargin() * scale);

                    float hitboxWidth = (rectangles[i]->getWidth() - hitboxes[i]->getRightMargin() - hitboxes[i]->getLeftMargin()) * scale;
                    float hitboxHeight = (rectangles[i]->getHeight() - hitboxes[i]->getBottomMargin() - hitboxes[i]->getTopMargin()) * scale;

                    if (weapon.getVelocity().getX() < 0) {
                        spawnX = hitboxStartX - (16.0F * scale);
                    } else {
                        spawnX = hitboxStartX + hitboxWidth;
                    }
                    spawnY = hitboxStartY + (hitboxHeight / 2.0F) - (2.0F * scale);
                }

                if (registry.entityHasComponent<rtype::components::PlayerStats>(stats, i)) {
                    stats[i]->bulletsFired++;
                }

                uint32_t ownerId = 0;
                if (registry.entityHasComponent<game::components::NetworkID>(netIds, i)) {
                    ownerId = netIds[i]->getID();
                }

                spawnList.push_back({networkId, weapon.getProjectileRef(), spawnX, spawnY, static_cast<float>(weapon.getVelocity().getX()), static_cast<float>(weapon.getVelocity().getY()), ownerId});
            }
        }

        for (const auto &req : spawnList) {
            this->_eventManager->publish<rtype::events::EntitySpawnEvent>({rtype::enums::EventOrigin::LOCAL, req.networkId, req.projectileRef});

            this->_eventManager->publish<rtype::events::EntityUpdatePositionEvent>({rtype::enums::EventOrigin::LOCAL, req.networkId, static_cast<int16_t>(req.x), static_cast<int16_t>(req.y)});

            this->_eventManager->publish<rtype::events::EntityUpdateVelocityEvent>({rtype::enums::EventOrigin::LOCAL, req.networkId, static_cast<int16_t>(req.velX), static_cast<int16_t>(req.velY)});

            if (req.ownerId != 0) {
                this->_eventManager->publish<server::events::BulletFiredEvent>({req.networkId, req.ownerId});
            }
        }
    }
}
