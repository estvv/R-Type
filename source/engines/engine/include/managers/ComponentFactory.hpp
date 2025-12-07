/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ComponentFactory
*/

#pragma once

#include <functional>
#include <iostream>
#include <string>
#include <unordered_map>

#include "config/JsonObject.hpp"
#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"
#include "managers/EntityBuilder.hpp"

namespace engine::managers
{
    class ComponentFactory
    {
        public:
            /**
             * @brief Type alias for component registration callback
             */
            using RegisterCallback = std::function<void(engine::ecs::Registry &)>;

            /**
             * @brief Type alias for component build callback
             */
            using BuildCallback = std::function<void(engine::managers::EntityBuilder &, const engine::config::JsonObject &)>;

            /**
             * @brief Construct a new Component Factory object
             */
            ComponentFactory() = default;

            /**
             * @brief Destroy the Component Factory object
             */
            ~ComponentFactory() = default;

            /**
             * @brief Bind a component type with its registration and build functions
             *
             * @param name Name of the component
             * @param regFunc Function to register the component in the registry
             * @param buildFunc Function to build the component from JSON data
             */
            auto bindComponent(const std::string &name, RegisterCallback regFunc, BuildCallback buildFunc) -> void;

            /**
             * @brief Register components in the registry from a list of component names
             *
             * @param r The ECS registry
             * @param componentList List of component names to register
             */
            auto registerFromConfig(engine::ecs::Registry &r, const std::vector<std::string> &componentList) -> void;

            /**
             * @brief Attach a component to an entity builder from JSON data
             *
             * @param builder The entity builder
             * @param name Name of the component to attach
             * @param data JSON data for the component
             */
            auto attachComponent(engine::managers::EntityBuilder &builder, const std::string &name, const engine::config::JsonObject &data) -> void;

        private:
            /**
             * @brief Map of component names to their registration functions
             */
            std::unordered_map<std::string, RegisterCallback> _registryFuncs;

            /**
             * @brief Map of component names to their build functions
             */
            std::unordered_map<std::string, BuildCallback> _builders;
    };
}
