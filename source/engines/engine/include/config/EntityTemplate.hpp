/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityTemplate
*/

#pragma once

#include <iostream>
#include <string>
#include <unordered_map>
#include "config/JsonObject.hpp"
#include "config/JsonObjectIterator.hpp"

namespace engine::config
{
    class EntityTemplate
    {
        public:
            /**
             * @brief Construct a new Entity Template object
             */
            EntityTemplate() = default;

            /**
             * @brief Destroy the Entity Template object
             */
            ~EntityTemplate() = default;

            /**
             * @brief Get the components data of the Entity Template
             *
             * @return const std::unordered_map<std::string, engine::config::JsonObject>& Components data
             */
            auto getComponentsData(void) const -> const std::unordered_map<std::string, engine::config::JsonObject> &;

            /**
             * @brief Set the components data of the Entity Template
             *
             * @param newData New components data
             */
            auto setComponentsData(const std::unordered_map<std::string, engine::config::JsonObject> &newData) -> void;

            /**
             * @brief Add component data to the Entity Template
             *
             * @param compName Name of the component
             * @param compData Data of the component
             */
            auto addComponentData(const std::string &compName, const engine::config::JsonObject &compData) -> void;

        private:
            /**
             * @brief Components data of the Entity Template
             */
            std::unordered_map<std::string, engine::config::JsonObject> _componentsData;
    };

    /**
     * @brief Output stream operator for EntityTemplate
     *
     * @param os Output stream
     * @param tpl EntityTemplate to output
     * @return Output stream
     */
    auto operator<<(std::ostream &os, const EntityTemplate &tpl) -> std::ostream &;
}
