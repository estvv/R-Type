/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Entity
*/

#pragma once

#include <cstddef>

namespace engine::ecs
{
    /**
     * @brief Entity class representing an entity in the ECS system with a unique ID
     */
    class Entity
    {
        public:
            /**
             * @brief Construct a new Entity object
             *
             * @param id unique identifier for the entity
             */
            explicit Entity(std::size_t id); //! Ici le explicit sert à éviter les conversions implicites et donc les bugs

            /**
             * @brief Construct a new Entity object
             */
            Entity(void) = delete; //! On empèche les constructions sans ID

            /**
             * @brief Convert Entity to std::size_t
             *
             * @return the cast of the entity to its ID
             */
            operator std::size_t(void) const noexcept;

            /**
             * @brief Equality operator for Entity
             *
             * @param o other entity to compare with
             * @return true if both entities have the same ID, false otherwise
             */
            auto operator==(const Entity &o) const noexcept -> bool;

            /**
             * @brief Get the ID of the entity
             *
             * @return the ID of the entity
             */
            [[nodiscard]] auto getID(void) const noexcept -> std::size_t;

        private:
            /**
             * @brief Entity ID
             */
            std::size_t _id;
    };
}
