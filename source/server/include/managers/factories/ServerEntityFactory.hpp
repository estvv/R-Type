/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerEntityFactory
*/

#pragma once

#include "interfaces/factories/IEntityFactory.hpp"
#include "logger/Logger.hpp"

#include "components/Collider.hpp"
#include "components/NetworkClient.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"

namespace managers::factories
{
    class ServerEntityFactory : public interfaces::factories::IEntityFactory
    {
        public:
            ServerEntityFactory();
            ~ServerEntityFactory() override = default;
            auto create(ecs::Registry &r, enums::EntityType type) -> managers::builders::EntityBuilder override;

        private:
            std::unordered_map<enums::EntityType, std::function<void(managers::builders::EntityBuilder &)>> _factories;
    };
}
