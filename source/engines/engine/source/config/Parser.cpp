/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Parser
*/

#include "config/Parser.hpp"
#include <set>

namespace engine::config
{
    auto Parser::fetchRequirements(const JsonObject &config) -> std::vector<std::string>
    {
        std::set<std::string> requirements;

        try {
            auto entities    = config["entities"];
            auto entityNames = entities.getKeys();

            for (const auto &name : entityNames) {
                auto entityData    = entities[name];
                auto componentKeys = entityData.getKeys();

                for (const auto &compKey : componentKeys) {
                    if (compKey == "id") {
                        continue;
                    }
                    requirements.insert(compKey);
                }
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not fetch components: " + std::string(e.what()));
        }

        return {requirements.begin(), requirements.end()};
    }

    auto Parser::loadTemplates(const JsonObject &config) -> std::unordered_map<std::string, EntityTemplate>
    {
        std::unordered_map<std::string, EntityTemplate> templates;

        try {
            auto entitiesMap   = config["entities"];
            auto templateNames = entitiesMap.getKeys();

            for (const auto &templateName : templateNames) {
                EntityTemplate tpl;

                for (const auto &key : entitiesMap[templateName].getKeys()) {
                    if (key == "id") {
                        tpl.setID((int)entitiesMap[templateName][key]);
                        continue;
                    }
                    tpl.addComponentData(key, entitiesMap[templateName][key]);
                }

                templates[templateName] = tpl;
                engine::logger::Logger::debug("Template loaded: " + templateName);
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not load templates: " + std::string(e.what()));
        }

        return templates;
    }

    auto Parser::parseSpawns(const JsonObject &config) -> std::vector<JsonObject>
    {
        try {
            auto spawnList = config["spawns"];

            return spawnList.getArray();
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not parse spawns: " + std::string(e.what()));
            return {};
        }
    }
}
