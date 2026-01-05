/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#include "managers/ServerBinder.hpp"

namespace server::managers
{
    auto bindServerComponents(engine::managers::ComponentFactory &factory) -> void
    {
        rtype::managers::bindRTypeComponents(factory);

        factory.bindComponent(
            "behavior",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<server::components::AIPattern>();
            },
            [](engine::managers::EntityBuilder &, const engine::config::JsonObject &) -> void {
                // float minY = (float)(config["min_y"]);
                // float maxY = (float)(config["max_y"]);
                // float freq = (float)(config["frequency"]);

                // builder.with<rtype::components::EntityAI>(minY, maxY, freq);
            });
    }
}
