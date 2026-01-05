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

        this->_timer.restart();

        for (auto &&[i, pos, weapon] : engine::ecs::Zipper(positions, weapons)) {
            weapon.decreaseCooldown(dt);

            if (weapon.isShootingRequest() && weapon.getCooldown() <= 0) {
                weapon.setShootingRequest(false);
                weapon.setCooldown(weapon.getFireRate());

                auto &colliders = registry.getComponents<rtype::components::Collider>();
                auto &scales = registry.getComponents<engine::components::Scale>();

                if (i < colliders.size() && colliders[i] && i < scales.size() && scales[i]) {
                    float scale = scales[i]->getFactor();

                    uint16_t spawnX = pos.getX() + static_cast<uint16_t>((colliders[i]->getXOffset() + colliders[i]->getWidth()) * scale);
                    uint16_t spawnY = pos.getY() + static_cast<uint16_t>((colliders[i]->getYOffset() + (colliders[i]->getHeight() / 2)) * scale);

                    this->_eventManager->publish<rtype::events::EntitySpawnEvent>(
                        {rtype::enums::EventOrigin::LOCAL, server::logic::getNextNetworkId(), weapon.getProjectileRef(), spawnX, spawnY, weapon.getVelocity().getX(), weapon.getVelocity().getY()});
                } else {
                    this->_eventManager->publish<rtype::events::EntitySpawnEvent>({rtype::enums::EventOrigin::LOCAL, server::logic::getNextNetworkId(), weapon.getProjectileRef(),
                                                                                   static_cast<uint16_t>(pos.getX() + 30), pos.getY(), weapon.getVelocity().getX(), weapon.getVelocity().getY()});
                }
            }
        }
    }
}
