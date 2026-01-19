/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Registry
*/

#pragma once

#include <any>
#include <cstddef>
#include <cstdint>
#include <exception>
#include <functional>
#include <typeindex>
#include <unordered_map>
#include <vector>

#include "Entity.hpp"
#include "SparseArray.hpp"

namespace engine::ecs
{
    /**
     * @brief Registry class for managing entities and their components
     */
    class Registry
    {
        public:
            /**
             * @brief Construct a new Registry object
             */
            Registry() = default;

            /**
             * @brief Register a component type in the registry
             *
             * @tparam Component
             * @return SparseArray<Component> &
             */
            template <class Component>
            auto registerComponent(void) -> SparseArray<Component> &;

            /**
             * @brief Get the Components object
             *
             * @tparam Component
             * @return SparseArray<Component> &
             */
            template <class Component>
            auto getComponents(void) -> SparseArray<Component> &;

            /**
             * @brief Get the Components object
             *
             * @tparam Component
             * @return SparseArray<Component> const &
             */
            template <class Component>
            auto getComponents(void) const -> const SparseArray<Component> &;

            /**
             * @brief Add a component to an entity
             *
             * @tparam Component
             * @param to entity to add the component to
             * @param c component to add
             * @return Type of the added component
             */
            template <typename Component>
            auto addComponent(const Entity &to, Component &&c) -> typename SparseArray<Component>::value_type &;

            /**
             * @brief Add a component to an entity
             *
             * @tparam Component
             * @tparam Params
             * @param to entity to add the component to
             * @param p parameters to construct the component
             * @return SparseArray<Component>::value_type &
             */
            template <typename Component, typename... Params>
            auto emplaceComponent(const Entity &to, Params &&...p) -> typename SparseArray<Component>::value_type &;

            /**
             * @brief Remove a component from an entity
             *
             * @tparam Component
             * @param from entity to remove the component from
             */
            template <typename Component>
            auto removeComponent(const Entity &from) -> void;

            /**
             * @brief Get the components of a system
             *
             * @tparam Components
             * @tparam Function
             * @param f function to add as a system
             */
            template <class... Components, typename Function>
            auto addSystem(const Function &f, bool isGlobal = false) -> void;

            /**
             * @brief Get the components of a system
             *
             * @tparam Components
             * @tparam Function
             * @param f function to add as a system
             */
            template <class... Components, typename Function>
            auto addSystem(Function &&f, bool isGlobal = false) -> void;

            /**
             * @brief Spawn a new entity if there is no free id, reuse a free id otherwise
             *
             * @return the spawned entity
             */
            auto spawnEntity(void) -> Entity;

            /**
             * @brief Kill an entity and free its id
             *
             * @param e entity to kill
             */
            auto killEntity(const Entity &e) -> void;

            /**
             * @brief Kill all entities that are marked for deletion
             */
            auto killEntities(void) -> void;

            /**
             * @brief Get an entity by its index
             *
             * @param index index of the entity
             * @return the entity at the given index
             */
            auto getEntity(std::size_t index) const -> Entity;

            /**
             * @brief Check if an entity is valid (exists and not killed)
             *
             * @param e entity to check
             * @return true if the entity is valid, false otherwise
             */
            auto isValidEntity(const Entity &e) const -> bool;

            /**
             * @brief Check if an entity is valid (exists and not killed)
             *
             * @param id entity ID to check
             * @return true if the entity is valid, false otherwise
             */
            auto isValidEntity(std::size_t id) const -> bool;

            /**
             * @brief Check if an entity is valid (exists and not killed)
             *
             * @param id entity ID to check
             * @return true if the entity is valid, false otherwise
             */
            auto isValidEntity(uint32_t id) const -> bool;

            /**
             * @brief Check if an entity has a specific component
             *
             * @tparam T Component type
             * @param components The component storage
             * @param id The entity ID
             * @return true if the entity has the component, false otherwise
             */
            template <typename T>
            auto entityHasComponent(engine::ecs::SparseArray<T> &components, std::size_t id) const -> bool;

            /**
             * @brief Remove all systems
             */
            auto removeSystems(void) -> void;

            /**
             * @brief Run all the systems
             */
            auto runSystems(void) -> void;

        private:
            /**
             * @brief Component storage
             */
            std::unordered_map<std::type_index, std::any> _components;

            /**
             * @brief Functions to erase components when an entity is killed
             */
            std::vector<std::function<void(const Entity &)>> _erasers;

            /**
             * @brief Systems to run each frame
             */
            std::vector<std::function<void(void)>> _systems;

            /**
             * @brief Global systems to run each frame
             */
            std::vector<std::function<void(void)>> _globalSystems;

            /**
             * @brief Next available entity ID
             */
            std::size_t _nextId = 0; //! cette variable permet de donner un ID unique à chaque entité créée

            /**
             * @brief Free entity IDs
             */
            std::vector<std::size_t> _freeIds; //! cette variable permet de réutiliser les ID des entités tuées
    };
}

#include "Registry.tpp"
