/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityBuilder
*/

#pragma once

#include "ecs/Registry.hpp"

namespace engine::managers
{
    /**
     * @brief Entity Builder class
     */
    class EntityBuilder
    {
        public:
            /**
             * @brief Construct a new Entity Builder object
             *
             * @param r The ECS registry
             * @param e The entity to build
             */
            EntityBuilder(engine::ecs::Registry &r, engine::ecs::Entity e);

            /**
             * @brief Destroy the Entity Builder object
             */
            ~EntityBuilder() = default;

            /**
             * @brief Get the Entity object
             *
             * @return The entity being built
             */
            [[nodiscard]] auto getEntity(void) const -> engine::ecs::Entity;

            /**
             * @brief Add a component to the entity being built
             *
             * @tparam Component The type of the component
             * @tparam Args The types of the constructor arguments for the component
             * @param args The constructor arguments for the component
             * @return Reference to the current EntityBuilder for chaining
             */
            template <typename Component, typename... Args>
            auto with(Args &&...args) -> EntityBuilder &;

            /**
             * @brief Finalize the entity building process
             *
             * @return The built entity
             */
            auto build(void) -> engine::ecs::Entity;

        private:
            /**
             * @brief Reference to the ECS registry
             */
            engine::ecs::Registry *_registry;

            /**
             * @brief The entity being built
             */
            engine::ecs::Entity _entity;
    };
}

#include "EntityBuilder.tpp"
