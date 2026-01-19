/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** SystemFactory
*/

#pragma once

#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

#include "config/JsonObject.hpp"
#include "ecs/Registry.hpp"
#include "logger/Logger.hpp"
#include "managers/EventManager.hpp"

namespace engine::managers
{
    /**
     * @brief Factory class to manage system creation and registration
     */
    class SystemFactory
    {
        public:
            /**
             * @brief Type alias for system creation function
             */
            using SystemCreator = std::function<void(const std::shared_ptr<managers::EventManager> &, engine::ecs::Registry &, const engine::config::JsonObject &)>;

            /**
             * @brief Construct a new System Factory object
             */
            SystemFactory() = default;

            /**
             * @brief Destroy the System Factory object
             */
            ~SystemFactory() = default;

            /**
             * @brief Bind a system creation function to a system name
             *
             * @param name Name of the system
             * @param creator Function to create the system
             */
            auto bindSystem(const std::string &name, SystemCreator creator) -> void;

            /**
             * @brief Add systems to the registry based on a list of system names
             *
             * @param eventManager The event manager
             * @param r The ECS registry
             * @param systemList List of system names to add
             * @param config The configuration object
             */
            auto addSystemsFromConfig(const std::shared_ptr<managers::EventManager> &eventManager, engine::ecs::Registry &r, const std::vector<std::string> &systemList,
                                      const engine::config::JsonObject &config) -> void;

            /**
             * @brief Add a single system to the registry based on its name
             *
             * @param eventManager The event manager
             * @param r The ECS registry
             * @param system Name of the system to add
             * @param config The configuration object
             */
            auto addSystemFromConfig(const std::shared_ptr<managers::EventManager> &eventManager, engine::ecs::Registry &r, const std::string &system, const engine::config::JsonObject &config)
                -> void;

        private:
            /**
             * @brief Map of system names to their creation functions
             */
            std::unordered_map<std::string, SystemCreator> _creators;
    };
}
