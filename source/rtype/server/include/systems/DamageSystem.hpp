/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** DamageSystem
*/

#pragma once
#include "components/Damage.hpp"
#include "components/Life.hpp"
#include "ecs/Registry.hpp"
#include "events/CollisionEvent.hpp"
#include "network/handlers/ServerHandler.hpp"
#include "protocol/GameProtocol.hpp"

namespace rtype::systems
{
    class DamageSystem
    {
        public:
            /**
             * @brief Construct a new Damage System object
             *
             * @param server Server network handler
             */
            DamageSystem(std::shared_ptr<game::network::handlers::ServerHandler> server);

            /**
             * @brief Destroy the Damage System object
             */
            ~DamageSystem() = default;

            /**
             * @brief Handle a collision event
             *
             * @param r Registry
             * @param event CollisionEvent
             */
            auto handleCollision(engine::ecs::Registry &r, const rtype::events::CollisionEvent &event) -> void;

            /**
             * @brief Send entity destroyed event to clients
             *
             * @param entityId
             */
            auto sendEntityDestroyed(int entityId) -> void;

        private:
            /**
             * @brief Server network handler
             */
            std::shared_ptr<game::network::handlers::ServerHandler> _server;
    };
}
