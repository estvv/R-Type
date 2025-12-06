/*
** EPITECH PROJECT, 2025
** mirror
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
            auto entities = config["entities"];
            auto entityNames = entities.getKeys();

            for (const auto &name : entityNames) {
                auto entityData = entities[name];
                auto componentKeys = entityData.getKeys();

                for (const auto &compKey : componentKeys) {
                    requirements.insert(compKey);
                    engine::logger::Logger::debug("Discovered requirement: " + compKey);
                }
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not fetch requirements: " + std::string(e.what()));
        }

        return std::vector<std::string>(requirements.begin(), requirements.end());
    }

    auto Parser::loadTemplates(const JsonObject &config) -> std::unordered_map<std::string, EntityTemplate>
    {
        std::unordered_map<std::string, EntityTemplate> templates;

        try {
            auto entitiesMap = config["entities"];

            for (auto &&[templateName, componentsData] : entitiesMap) {
                EntityTemplate tpl;

                for (auto &&[compName, compData] : componentsData) {
                    tpl.componentsData[compName] = compData;
                }

                templates[templateName] = tpl;
                engine::logger::Logger::debug("Template loaded: " + templateName);
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not load templates: " + std::string(e.what()));
        }

        return templates;
    }
}
