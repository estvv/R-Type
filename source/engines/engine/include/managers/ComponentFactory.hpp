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
#include "managers/EntityBuilder.hpp"
#include "logger/Logger.hpp"

namespace engine::managers
{
    class ComponentFactory
    {
        public:
            using RegisterCallback = std::function<void(engine::ecs::Registry &)>;
            using BuildCallback = std::function<void(engine::managers::EntityBuilder &, const engine::config::JsonObject &)>;

            ComponentFactory() = default;
            ~ComponentFactory() = default;

            auto bindComponent(const std::string &name, RegisterCallback regFunc, BuildCallback buildFunc) -> void;

            auto registerFromConfig(engine::ecs::Registry &r, const std::vector<std::string> &componentList) -> void;

            auto attachComponent(engine::managers::EntityBuilder &builder, const std::string &name, const engine::config::JsonObject &data) -> void;

        private:
            std::unordered_map<std::string, RegisterCallback> _registryFuncs;
            std::unordered_map<std::string, BuildCallback>    _builders;
    };
}
