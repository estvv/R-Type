/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ClientPredictionSystem
*/

#include "systems/game/ClientPredictionSystem.hpp"

namespace client::systems
{
    ClientPredictionSystem::ClientPredictionSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _eventManager(eventManager)
    {
    }

    auto ClientPredictionSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &, engine::ecs::SparseArray<game::components::Velocity> &,
                                            engine::ecs::SparseArray<game::components::NetworkID> &, engine::ecs::SparseArray<rtype::components::Controllable> &) -> void
    {
    }

    auto ClientPredictionSystem::onEntityUpdatePosition(const rtype::events::EntityUpdatePositionEvent &event, const std::shared_ptr<game::core::GameEngine> &engine) -> void
    {
        while (!this->_pendingInputs.empty() && this->_pendingInputs.front().sequenceId <= event.getLastProcessedInputId()) {
            this->_pendingInputs.pop_front();
        }

        try {
            auto &registry = engine->getEngine()->getRegistry();
            auto entity = rtype::logic::findEntityByNetworkID(registry, event.getNetworkId());
            auto &positions = registry.getComponents<engine::components::Position>();
            auto &velocities = registry.getComponents<game::components::Velocity>();
            auto &controllables = registry.getComponents<rtype::components::Controllable>();
            auto &speeds = registry.getComponents<rtype::components::Speed>();

            if (entity < positions.size() && positions[entity] && registry.entityHasComponent<rtype::components::Controllable>(controllables, entity)) {
                float targetX = static_cast<float>(event.getPosition().getX());
                float targetY = static_cast<float>(event.getPosition().getY());

                float speed = 0.0F;
                if (registry.entityHasComponent<rtype::components::Speed>(speeds, entity)) {
                    speed = speeds[entity]->getSpeed();
                }

                for (const auto &input : this->_pendingInputs) {
                    int16_t targetVx = velocities[entity]->getVx();
                    int16_t targetVy = velocities[entity]->getVy();

                    switch (input.action) {
                        case rtype::enums::GameAction::MOVE_UP:
                            targetVy = static_cast<int16_t>(-speed);
                            break;
                        case rtype::enums::GameAction::MOVE_DOWN:
                            targetVy = static_cast<int16_t>(speed);
                            break;
                        case rtype::enums::GameAction::MOVE_LEFT:
                            targetVx = static_cast<int16_t>(-speed);
                            break;
                        case rtype::enums::GameAction::MOVE_RIGHT:
                            targetVx = static_cast<int16_t>(speed);
                            break;
                        case rtype::enums::GameAction::IDLE:
                            targetVx = static_cast<int16_t>(speed / 4);
                            targetVy = 0;
                            break;
                        default:
                            break;
                    }

                    targetX += static_cast<float>(targetVx) * input.dt;
                    targetY += static_cast<float>(targetVy) * input.dt;
                }

                float currentX = static_cast<float>(positions[entity]->getX());
                float currentY = static_cast<float>(positions[entity]->getY());

                float distSq = ((targetX - currentX) * (targetX - currentX)) + ((targetY - currentY) * (targetY - currentY));

                if (distSq > SNAP_THRESHOLD_SQ) {
                    positions[entity]->setX(static_cast<int16_t>(std::round(targetX)));
                    positions[entity]->setY(static_cast<int16_t>(std::round(targetY)));
                } else {
                    float newX = currentX + ((targetX - currentX) * SMOOTH_FACTOR);
                    float newY = currentY + ((targetY - currentY) * SMOOTH_FACTOR);

                    positions[entity]->setX(static_cast<int16_t>(std::round(newX)));
                    positions[entity]->setY(static_cast<int16_t>(std::round(newY)));
                }
            }
        } catch (...) {
            return;
        }
    }

    auto ClientPredictionSystem::onGameClientAction(const rtype::events::GameClientActionEvent &event) -> void
    {
        if (event.getOrigin() == rtype::enums::EventOrigin::LOCAL) {
            this->addInput(event.getSequenceId(), event.getAction(), event.getDt());
        }
    }

    auto ClientPredictionSystem::addInput(uint32_t sequenceId, rtype::enums::GameAction action, float dt) -> void
    {
        this->_pendingInputs.push_back({sequenceId, action, dt});
    }

    auto ClientPredictionSystem::resetState(void) -> void
    {
        this->_pendingInputs.clear();
    }
}
