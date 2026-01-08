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

    void WeaponSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Weapon> &weapons)
    {
        float dt = static_cast<float>(this->_timer.getSeconds());
        auto &hitboxes = registry.getComponents<rtype::components::Hitbox>();
        auto &rectangles = registry.getComponents<engine::components::Rectangle>();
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
                this->_eventManager->publish<rtype::events::EntitySpawnEvent>({rtype::enums::EventOrigin::LOCAL, networkId, weapon.getProjectileRef()});
                this->_eventManager->publish<rtype::events::EntityUpdatePositionEvent>({rtype::enums::EventOrigin::LOCAL, networkId, static_cast<int16_t>(spawnX), static_cast<int16_t>(spawnY)});
                this->_eventManager->publish<rtype::events::EntityUpdateVelocityEvent>({rtype::enums::EventOrigin::LOCAL, networkId, weapon.getVelocity().getX(), weapon.getVelocity().getY()});
            }
        }
    }
}
