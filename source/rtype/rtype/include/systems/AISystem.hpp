#pragma once

#include "Timer.hpp"
#include "components/EntityAI.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "components/Weapon.hpp"
#include "core/Engine.hpp"
#include "ecs/Zipper.hpp"
#include "enums/EntityType.hpp"
// #include "events/EnemyShootEvent.hpp"
#include "events/MoveEntityEvent.hpp"

namespace rtype::systems
{
    class AISystem
    {
        public:
            AISystem(engine::core::Engine &engine);

            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<rtype::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Velocity> &velocities,
                            engine::ecs::SparseArray<rtype::components::EntityAI> &ais, engine::ecs::SparseArray<rtype::components::Weapon> &weapons) -> void;

        private:
            engine::core::Engine *_engine;
            engine::Timer _timer;
    };
}
