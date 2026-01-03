/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AISystem.cpp
*/

#include "systems/AISystem.hpp"

namespace rtype::systems
{
    // AISystem::AISystem(const std::shared_ptr<engine::core::Engine> &engine) :
    //     _engine(engine)
    // {
    // }

    // auto AISystem::operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities,
    //                           engine::ecs::SparseArray<rtype::components::EntityAI> &ais, engine::ecs::SparseArray<rtype::components::Weapon> &weapons) -> void
    // {
    //     auto &types = r.getComponents<rtype::components::Type>();
    //     auto &netIds = r.getComponents<game::components::NetworkID>();
    //     std::vector<uint32_t> enemiesShooting;

    //     float dt = static_cast<float>(this->_timer.getSeconds());
    //     this->_timer.restart();

    //     for (auto &&[i, pos, vel, ai] : engine::ecs::Zipper(positions, velocities, ais)) {
    //         bool changedDirection = false;

    //         if ((static_cast<float>(pos.getY()) <= ai.getMinY() && vel.getVy() < 0) || (static_cast<float>(pos.getY()) >= ai.getMaxY() && vel.getVy() > 0)) {
    //             // vel.setVy(pos.getY() <= ai.getMinY() && vel.getVy() < 0 ? std::abs(vel.getVy()) : -std::abs(vel.getVy()));
    //             changedDirection = true;
    //         }

    //         if (changedDirection && i < netIds.size() && netIds[i]) {
    //             this->_engine->publish(
    //                 rtype::events::EntityMoveEvent(rtype::enums::EventOrigin::LOCAL, netIds[i]->getID(), pos.getX(), pos.getY(), static_cast<int8_t>(vel.getVx()),
    //                 static_cast<int8_t>(vel.getVy())));
    //         }

    //         ai.decreaseTimer(dt);

    //         if (ai.getTimer() <= 0 && weapons[i] && netIds[i]) {
    //             for (auto &&[j, playerPos, type] : engine::ecs::Zipper(positions, types)) {

    //                 if (type.getType() == (int)rtype::enums::EntityType::PLAYER && playerPos.getX() < pos.getX() && std::abs(pos.getY() - playerPos.getY()) < 60) {
    //                     enemiesShooting.push_back(netIds[i]->getID());

    //                     ai.setTimer(ai.getFrequency());

    //                     break;
    //                 }
    //             }
    //         }
    //     }

    //     // for (auto id : enemiesShooting) {
    //     //     this->_engine->publish(rtype::events::EnemyShootEvent(rtype::enums::EventOrigin::LOCAL, id));
    //     // }
    // }
}
