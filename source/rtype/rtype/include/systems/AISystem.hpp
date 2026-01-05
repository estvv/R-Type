#pragma once

#include "Timer.hpp"
// #include "components/AIPattern.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "components/Weapon.hpp"
#include "core/Engine.hpp"
#include "ecs/Zipper.hpp"
#include "enums/EntityType.hpp"
// #include "events/EnemyShootEvent.hpp"
#include "events/Events.hpp"

namespace rtype::systems
{
    class AISystem
    {
        public:
            // AISystem(const std::shared_ptr<engine::core::Engine> &engine);

            // auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities,
            //                 engine::ecs::SparseArray<rtype::components::AIPattern> &ais, engine::ecs::SparseArray<rtype::components::Weapon> &weapons) -> void;

        private:
            // std::shared_ptr<engine::core::Engine> _engine;
            // engine::Timer _timer;
    };
}
