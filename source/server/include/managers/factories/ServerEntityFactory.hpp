/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerEntityFactory
*/

#pragma once

#include "logger/Logger.hpp"
#include "managers/factories/IEntityFactory.hpp"

#include "components/Collider.hpp"
#include "components/NetworkClient.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"

namespace managers::factories
{
    /**
     * @brief Server Entity Factory class
     */
    class ServerEntityFactory : public managers::factories::IEntityFactory
    {
        public:
            /**
             * @brief Construct a new Server Entity Factory object
             */
            ServerEntityFactory(void);

            /**
             * @brief Destroy the Server Entity Factory object
             */
            ~ServerEntityFactory() override = default;

            /**
             * @brief Create an entity of the specified type
             *
             * @param r The ECS registry
             * @param type The type of entity to create
             * @return managers::builders::EntityBuilder The entity builder for the created entity
             */
            auto create(ecs::Registry &r, enums::EntityType type) -> managers::builders::EntityBuilder override;

        private:
            /**
             * @brief Map of entity type to factory functions
             */
            std::unordered_map<enums::EntityType, std::function<void(managers::builders::EntityBuilder &)>> _factories;
    };
}
