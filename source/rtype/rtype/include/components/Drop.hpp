/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Drop.hpp
*/

#pragma once

#include "ecs/Entity.hpp"

namespace rtype::components
{
    class Drop
    {
        public:
            /**
             * @brief Construct a new Drop object
             *
             * @param entity entity
             */
            Drop(engine::ecs::Entity entity);

            /**
             * @brief Construct a new Drop object
             *
             * @param other the drop to copy
             */
            Drop(const Drop &other) = default;

            /**
             * @brief Construct a new Drop object
             *
             * @param other the drop to move
             */
            Drop(Drop &&other) noexcept;

            /**
             * @brief Destroy the Drop object
             */
            ~Drop() = default;

            /**
             * @brief Assignment operator
             *
             * @param other the drop to copy
             * @return Drop&
             */
            auto operator=(const Drop &other) -> Drop &;

            /**
             * @brief Assignment operator
             *
             * @param other the drop to move
             * @return Drop&
             */
            auto operator=(Drop &&other) noexcept -> Drop &;

            /**
             * @brief Get the entity object
             *
             * @return entity
             */
            auto getEntity(void) const -> engine::ecs::Entity;

            /**
             * @brief Set the entity object
             *
             * @param entity new entity
             */
            auto setEntity(engine::ecs::Entity entity) -> void;

        private:
            /**
             * @brief entity element
             */
            engine::ecs::Entity _entity;
    };
}
