/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionEvent
*/

#pragma once

#include "ecs/Entity.hpp"
#include "network/NetworkData.hpp"

namespace rtype::events
{
    class CollisionEvent
    {
        public:
            using EntityId    = engine::ecs::Entity;
            using NetworkData = game::network::NetworkData;

            /**
             * @brief Construct a new Collision Event object
             *
             * @param entityA
             * @param entityB
             */
            CollisionEvent(const EntityId &entityA, const EntityId &entityB);

            /**
             * @brief Destroy the Collision Event object
             */
            ~CollisionEvent() = default;

            /**
             * @brief Get the NetworkData object
             *
             * @return The NetworkData object
             */
            auto getData(void) const -> NetworkData;

            /**
             * @brief Set the NetworkData object
             *
             * @param data The NetworkData object
             */
            auto setData(const NetworkData &data) -> void;

            /**
             * @brief Get the Entity A object
             *
             * @return EntityId
             */
            auto getEntityA() const -> EntityId;

            /**
             * @brief Get the Entity B object
             *
             * @return EntityId
             */
            auto getEntityB() const -> EntityId;

        private:
            EntityId    _entityA;
            EntityId    _entityB;
            NetworkData _data;
    };
}
