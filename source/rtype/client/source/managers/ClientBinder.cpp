/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Binder
*/

#include "managers/ClientBinder.hpp"

namespace client::managers
{
    auto bindClientComponents(engine::managers::ComponentFactory &factory) -> void
    {
        rtype::managers::bindRTypeComponents(factory);

        factory.bindComponent("render",
            [](engine::ecs::Registry &r) { r.registerComponent<graphic::components::Drawable>(); },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) {
                std::string key = (std::string)(config["key"]);
                const engine::config::JsonObject &rect = config["rect"];
                int width = (int)(rect["w"]);
                int height = (int)(rect["h"]);

                builder.with<graphic::components::Drawable>(key, width, height);
            }
        );

        factory.bindComponent("animator",
            [](engine::ecs::Registry &) { },
            [](engine::managers::EntityBuilder &, const engine::config::JsonObject &) {
            }
        );

        factory.bindComponent("parallax",
            [](engine::ecs::Registry &r) { r.registerComponent<rtype::components::ParallaxLayer>(); },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) {
                float speed = (float)(config["speed"]);

                builder.with<rtype::components::ParallaxLayer>(speed);
            }
        );
    }
}
