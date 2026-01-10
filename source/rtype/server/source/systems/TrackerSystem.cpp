/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** TrackerSystem
*/

#include "systems/TrackerSystem.hpp"
#include <iostream>

namespace server::systems
{
    TrackerSystem::TrackerSystem(const std::shared_ptr<engine::managers::EventManager> &event) :
        _event(event)
    {
    }

    auto TrackerSystem::operator()(Registry &r, engine::ecs::SparseArray<Position> &positions, engine::ecs::SparseArray<Velocity> &velocities, engine::ecs::SparseArray<Tracker> &trackers, engine::ecs::SparseArray<NetworkID> &networkIDs) -> void
    {
        std::vector<engine::math::Point2D<int16_t>> targetPositions;
        auto &types = r.getComponents<rtype::components::Type>();

        for (size_t i = 0; i < positions.size() && i < types.size(); ++i) {
            if (positions[i] && types[i] && types[i]->getType() == static_cast<uint8_t>(rtype::enums::EntityType::PLAYER)) {
                targetPositions.push_back(positions[i]->getPosition());
            }
        }

        if (targetPositions.empty()) {
            return;
        }

        for (auto &&[i, pos, vel, tracker, netId] : engine::ecs::Zipper(positions, velocities, trackers, networkIDs)) {

            auto bestTarget = targetPositions[0];
            float minDistSq = std::numeric_limits<float>::max();
            bool found = false;

            for (const auto &target : targetPositions) {
                float dx = static_cast<float>(target.getX()) - pos.getX();
                float dy = static_cast<float>(target.getY()) - pos.getY();
                float distSq = dx * dx + dy * dy;

                if (distSq < (tracker.getMaxDistance() * tracker.getMaxDistance()) && distSq < minDistSq) {
                    minDistSq = distSq;
                    bestTarget = target;
                    found = true;
                }
            }

            if (!found) {
                continue;
            }

            float targetDirX = static_cast<float>(bestTarget.getX()) - pos.getX();
            float targetDirY = static_cast<float>(bestTarget.getY()) - pos.getY();
            float length = std::sqrt(targetDirX * targetDirX + targetDirY * targetDirY);

            if (length != 0) {
                float currentVx = static_cast<float>(vel.getVx());
                float currentVy = static_cast<float>(vel.getVy());
                float currentSpeed = std::sqrt(currentVx * currentVx + currentVy * currentVy);

                if (currentSpeed == 0) {
                    currentSpeed = tracker.getSpeed();
                }

                float rate = tracker.getFollowRate();

                targetDirX /= length;
                targetDirY /= length;

                float newDirX = currentVx + (targetDirX * currentSpeed - currentVx) * rate;
                float newDirY = currentVy + (targetDirY * currentSpeed - currentVy) * rate;
                float newLength = std::sqrt(newDirX * newDirX + newDirY * newDirY);

                if (newLength != 0) {
                    int16_t finalVx = static_cast<int16_t>((newDirX / newLength) * currentSpeed);
                    int16_t finalVy = static_cast<int16_t>((newDirY / newLength) * currentSpeed);

                    if (finalVx != vel.getVx() || finalVy != vel.getVy()) {

                        vel.setVx(finalVx);
                        vel.setVy(finalVy);

                        this->_event->publish<rtype::events::EntityUpdateVelocityEvent>({
                            rtype::enums::EventOrigin::LOCAL,
                            netId.getID(),
                            finalVx,
                            finalVy
                        });
                    }
                }
            }
        }
    }
}
