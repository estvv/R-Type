/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionEvent
*/

#pragma once

#include "ecs/Entity.hpp"
#include "events/Event.hpp"
#include "network/NetworkData.hpp"

namespace rtype::events
{
    class CollisionEvent : public Event
    {
        public:
            using EntityId = engine::ecs::Entity;
            using NetworkData = game::network::NetworkData;

            /**
             * @brief Construct a new Collision Event object
             *
             * @param entityA
             * @param entityB
             */
            CollisionEvent(EventOrigin origin, int networkId, const EntityId &entityA, const EntityId &entityB);

            /**
             * @brief Destroy the Collision Event object
             */
            ~CollisionEvent() = default;

            /**
             * @brief Get the Network ID object
             *
             * @return int The network ID
             */
            auto getNetworkId(void) const -> int;

            /**
             * @brief Set the Network ID object
             *
             * @param networkId int
             */
            auto setNetworkId(int networkId) -> void;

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
            /**
             * @brief The network ID
             */
            int _networkId;

            /**
             * @brief The first entity involved in the collision
             */
            EntityId _entityA;

            /**
             * @brief The second entity involved in the collision
             */
            EntityId _entityB;

            /**
             * @brief The NetworkData object
             */
            NetworkData _data;
    };

    /**
     * @brief Stream insertion operator for CollisionEvent
     *
     * @param os Output stream
     * @param event CollisionEvent to insert into the stream
     * @return std::ostream& Reference to the output stream
     */
    auto operator<<(std::ostream &os, const CollisionEvent &event) -> std::ostream &;
}
