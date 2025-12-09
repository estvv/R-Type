/*
** EPITECH PROJECT, 2025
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
            friend auto operator<<(std::ostream &os, const EntityTemplate &tpl) -> std::ostream &
            {
                os << "EntityTemplate n°" << tpl.getID() << " {\n";
                for (const auto &[compName, compData] : tpl.getComponentsData()) {
                    os << "  " << compName << ": " << compData << "\n";
                }
                os << "}";
                return os;
            }

            EntityTemplate();

            ~EntityTemplate() = default;

            auto getID(void) const -> int;

            auto getComponentsData(void) const -> const std::unordered_map<std::string, engine::config::JsonObject> &;

            auto setID(int newID) -> void;

            auto setComponentsData(const std::unordered_map<std::string, engine::config::JsonObject> &newData) -> void;

            auto addComponentData(const std::string &compName, const engine::config::JsonObject &compData) -> void;

        private:
            int                                                         id;
            std::unordered_map<std::string, engine::config::JsonObject> componentsData;
    };
}
