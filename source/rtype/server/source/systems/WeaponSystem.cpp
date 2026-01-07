/*
** EPITECH PROJECT, 2026
** mirror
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

    void WeaponSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Weapon> &weapons)
    {
        float dt = static_cast<float>(this->_timer.getSeconds());
        auto &colliders = registry.getComponents<rtype::components::Collider>();
        auto &scales = registry.getComponents<engine::components::Scale>();

        this->_timer.restart();

        for (auto &&[i, pos, weapon] : engine::ecs::Zipper(positions, weapons)) {
            weapon.decreaseCooldown(dt);

            if (weapon.isShootingRequest() && weapon.getCooldown() <= 0) {
                weapon.setShootingRequest(false);
                weapon.setCooldown(weapon.getFireRate());

                uint32_t networkId = server::logic::getNextNetworkId();

                float spawnX = pos.getX();
                float spawnY = pos.getY();

                if (i < colliders.size() && colliders[i] && i < scales.size() && scales[i]) {
                    float scale = scales[i]->getFactor();

                    spawnX = pos.getX() + ((colliders[i]->getWidth() + colliders[i]->getXOffset()) * scale);
                    spawnY = pos.getY() + (((colliders[i]->getHeight() + colliders[i]->getYOffset()) / 2.0F) * scale);
                }

                this->_eventManager->publish<rtype::events::EntitySpawnEvent>({rtype::enums::EventOrigin::LOCAL, networkId, weapon.getProjectileRef()});
                this->_eventManager->publish<rtype::events::EntityUpdatePositionEvent>({rtype::enums::EventOrigin::LOCAL, networkId, static_cast<uint16_t>(spawnX), static_cast<uint16_t>(spawnY)});
                this->_eventManager->publish<rtype::events::EntityUpdateVelocityEvent>({rtype::enums::EventOrigin::LOCAL, networkId, weapon.getVelocity().getX(), weapon.getVelocity().getY()});
            }
        }
    }
}
