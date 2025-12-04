/*
** EPITECH PROJECT, 2025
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
             * @brief Destroy the Drop object
             */
            ~Drop() = default;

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
            Drop(Drop &&other) noexcept = default;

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
             * @brief Equality operator
             *
             * @param other the Drop to compare
             * @return true if the drop are equal
             * @return false if the drop are not equal
             */
            auto operator==(const Drop &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other the Drop to compare
             * @return true if the drop are not equal
             * @return false if the drop are equal
             */
            auto operator!=(const Drop &other) const noexcept -> bool;

            /**
             * @brief Get the entity object
             *
             * @return entity
             */
            [[nodiscard]] auto getEntity(void) const noexcept -> engine::ecs::Entity;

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
