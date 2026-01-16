/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CleanupSystem
*/

#include "systems/CleanupSystem.hpp"

namespace server::systems
{
    CleanupSystem::CleanupSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _eventManager(eventManager)
    {
    }

    auto CleanupSystem::operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions) -> void
    {
        auto &scrolls = r.getComponents<engine::components::Scroll>();
        auto &viewports = r.getComponents<engine::components::Viewport>();
        auto &netIds = r.getComponents<game::components::NetworkID>();
        auto &controllables = r.getComponents<rtype::components::Controllable>();
        auto &hitboxes = r.getComponents<rtype::components::Hitbox>();

        float minX = 0;
        float maxX = 0;
        float minY = 0;
        float maxY = 0;
        bool worldFound = false;

        auto zipper = engine::ecs::Zipper(scrolls, viewports);
        auto it = zipper.begin();
        if (it != zipper.end()) {
            auto &&[_, scroll, viewport] = *it;
            minX = scroll.getOffset();
            maxX = minX + viewport.getWidth();
            minY = 0;
            maxY = viewport.getHeight();
            worldFound = true;
        }

        if (!worldFound)
            return;

        float margin = 200.0F;
        std::vector<uint32_t> entitiesToKill;

        for (auto &&[i, pos] : engine::ecs::Zipper(positions)) {
            if (!r.entityHasComponent<game::components::NetworkID>(netIds, i)) {
                continue;
            }

            if (r.entityHasComponent<rtype::components::Controllable>(controllables, i) || r.entityHasComponent<engine::components::Scroll>(scrolls, i)) {
                continue;
            }

            if (r.entityHasComponent<rtype::components::Hitbox>(hitboxes, i) && hitboxes[i]->getType() == rtype::components::HitboxType::WALL) {
                continue;
            }

            float x = static_cast<float>(pos.getX());
            float y = static_cast<float>(pos.getY());

            if (x < minX - margin || x > maxX + margin || y < minY - margin || y > maxY + margin) {
                entitiesToKill.push_back(netIds[i]->getID());
            }
        }

        for (uint32_t id : entitiesToKill) {
            this->_eventManager->publish<rtype::events::EntityKillEvent>({rtype::enums::EventOrigin::LOCAL, id});
        }
    }
}
