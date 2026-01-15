/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerReconciliationSystem
*/

#include "systems/ServerReconciliationSystem.hpp"
#include "ecs/Zipper.hpp"

namespace server::systems
{
    ServerReconciliationSystem::ServerReconciliationSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _eventManager(eventManager)
    {
    }

    auto ServerReconciliationSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<game::components::NetworkID> &netIds,
                                                engine::ecs::SparseArray<engine::components::Position> &positions) -> void
    {
        for (auto &&[i, netId, pos] : engine::ecs::Zipper(netIds, positions)) {
            uint32_t id = netId.getID();

            if (this->_dirty[id]) {
                this->_eventManager->publish<rtype::events::EntityUpdatePositionEvent>({rtype::enums::EventOrigin::LOCAL, id, pos.getX(), pos.getY(), this->_committedSequenceIds[id]});

                this->_committedSequenceIds[id] = this->_pendingSequenceIds[id];
                this->_dirty[id] = false;
            }
        }
    }

    auto ServerReconciliationSystem::onGameClientAction(const rtype::events::GameClientActionEvent &event) -> void
    {
        if (event.getOrigin() == rtype::enums::EventOrigin::NETWORK) {
            this->_pendingSequenceIds[event.getNetworkId()] = event.getSequenceId();

            // Initialize committed if not present
            if (this->_committedSequenceIds.find(event.getNetworkId()) == this->_committedSequenceIds.end()) {
                this->_committedSequenceIds[event.getNetworkId()] = event.getSequenceId();
            }

            this->_dirty[event.getNetworkId()] = true;
        }
    }
}
