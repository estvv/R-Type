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
    MetadataSystem::MetadataSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager, const std::shared_ptr<game::network::handlers::ServerHandler> &serverHandler) :
        _eventManager(eventManager), _serverHandler(serverHandler), _tickCount(0)
    {
    }

    auto MetadataSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<game::components::NetworkID> &networkIds) -> void
    {
        this->_tickCount++;

        if (this->_tickCount != 1 && this->_tickCount % 64 != 0) {
            return;
        }

        auto events = std::vector<rtype::events::GameUpdateMetadataEvent>{};
        auto &lives = registry.getComponents<rtype::components::Life>();
        auto &stats = registry.getComponents<rtype::components::PlayerStats>();

        for (auto [id, netId] : engine::ecs::Zipper(networkIds)) {
            std::string username = server::logic::getPlayerName(netId.getID());

            if (username == "Unknown") {
                continue;
            }

            uint32_t score = stats[id].has_value() ? stats[id]->bulletsHit : 0;
            int16_t life = lives[id].has_value() ? lives[id]->getHealth() : static_cast<int16_t>(0);
            double rtt = this->_serverHandler ? this->_serverHandler->getRTT(netId.getID()) : 0.0;

            events.emplace_back(rtype::enums::EventOrigin::LOCAL, netId.getID(), score, static_cast<uint16_t>(rtt), username, life);
        }

        for (auto &event : events) {
            this->_eventManager->publish<rtype::events::GameUpdateMetadataEvent>(event);
        }
    }
}
