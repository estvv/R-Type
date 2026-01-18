/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MetadataSystem
*/

#include "systems/MetadataSystem.hpp"
#include "logic/ServerLogic.hpp"

namespace server::systems
{
    MetadataSystem::MetadataSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _eventManager(eventManager), _tickCount(0)
    {
    }

    auto MetadataSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<game::components::NetworkID> &networkIds, engine::ecs::SparseArray<engine::components::Text> &) -> void
    {
        this->_tickCount++;

        if (this->_tickCount != 1 && this->_tickCount % 64 != 0) {
            return;
        }

        auto events = std::vector<rtype::events::GameUpdateMetadataEvent>{};

        for (auto [id, netId] : engine::ecs::Zipper(networkIds)) {
            std::string username = server::logic::getPlayerName(netId.getID());

            if (username == "Unknown") {
                continue;
            }

            events.emplace_back(rtype::events::GameUpdateMetadataEvent{rtype::enums::EventOrigin::LOCAL, netId.getID(), 0, 0, username});
        }

        for (auto &event : events) {
            this->_eventManager->publish<rtype::events::GameUpdateMetadataEvent>(event);
        }
    }
}
