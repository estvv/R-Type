/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeBinder
*/

#include "managers/RTypeBinder.hpp"

namespace rtype::managers
{
    auto bindRTypeComponents(engine::managers::ComponentFactory &factory) -> void
    {
        game::managers::bindGameComponents(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("RType", MY_YELLOW) + " Components");

        factory.bindComponent(
            "state",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<engine::components::State>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                uint8_t initial = static_cast<uint8_t>(config["initialState"]);
                builder.with<engine::components::State>(initial);
            });

        factory.bindComponent(
            "type",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Type>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int id = static_cast<int>(config["ref"]);

                builder.with<rtype::components::Type>(id);
            });

        factory.bindComponent(
            "hitbox",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Hitbox>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                rtype::components::HitboxType hitboxType = rtype::components::HitboxType::NONE;
                rtype::components::HitboxType mask = rtype::components::HitboxType::NONE;

                auto type = static_cast<std::string>(config["type"]);

                if (type == "enemy" || type == "ENEMY") {
                    hitboxType |= rtype::components::HitboxType::ENEMY;
                } else if (type == "ally" || type == "ALLY") {
                    hitboxType |= rtype::components::HitboxType::ALLY;
                } else if (type == "enemy_bullet" || type == "ENEMY_BULLET") {
                    hitboxType |= rtype::components::HitboxType::ENEMY_BULLET;
                } else if (type == "ally_bullet" || type == "ALLY_BULLET") {
                    hitboxType |= rtype::components::HitboxType::ALLY_BULLET;
                } else if (type == "wall" || type == "WALL") {
                    hitboxType |= rtype::components::HitboxType::WALL;
                } else if (type == "ally_powerup" || type == "ALLY_POWERUP") {
                    hitboxType |= rtype::components::HitboxType::ALLY_POWERUP;
                } else if (type == "pickup" || type == "PICKUP") {
                    hitboxType |= rtype::components::HitboxType::PICKUP;
                }

                for (const auto &val : config["mask"].getArray()) {
                    auto m = static_cast<std::string>(val);

                    if (m == "enemy" || m == "ENEMY") {
                        mask |= rtype::components::HitboxType::ENEMY;
                    } else if (m == "ally" || m == "ALLY") {
                        mask |= rtype::components::HitboxType::ALLY;
                    } else if (m == "enemy_bullet" || m == "ENEMY_BULLET") {
                        mask |= rtype::components::HitboxType::ENEMY_BULLET;
                    } else if (m == "ally_bullet" || m == "ALLY_BULLET") {
                        mask |= rtype::components::HitboxType::ALLY_BULLET;
                    } else if (m == "wall" || m == "WALL") {
                        mask |= rtype::components::HitboxType::WALL;
                    } else if (m == "ally_powerup" || m == "ALLY_POWERUP") {
                        mask |= rtype::components::HitboxType::ALLY_POWERUP;
                    } else if (m == "pickup" || m == "PICKUP") {
                        mask |= rtype::components::HitboxType::PICKUP;
                    }
                    mask |= rtype::components::HitboxType::NONE;
                }

                float topMargin = static_cast<float>(config["margins"]["top"]);
                float rightMargin = static_cast<float>(config["margins"]["right"]);
                float bottomMargin = static_cast<float>(config["margins"]["bottom"]);
                float leftMargin = static_cast<float>(config["margins"]["left"]);

                builder.with<rtype::components::Hitbox>(topMargin, rightMargin, bottomMargin, leftMargin, hitboxType, mask);
            });

        factory.bindComponent(
            "damage",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Damage>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                uint16_t damage = static_cast<uint16_t>(config["factor"]);

                builder.with<rtype::components::Damage>(damage);
            });

        factory.bindComponent(
            "life",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Life>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int16_t health = static_cast<int16_t>(config["health"]);
                int16_t maxHealth = static_cast<int16_t>(config["maxHealth"]);
                uint8_t invincible = static_cast<uint8_t>(config["invincible"]);

                builder.with<rtype::components::Life>(health, maxHealth, invincible);
            });

        factory.bindComponent(
            "controllable",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Controllable>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &) -> void {
                builder.with<rtype::components::Controllable>();
            });

        factory.bindComponent(
            "speed",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Speed>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float speed = static_cast<float>(config["speed"]);

                builder.with<rtype::components::Speed>(speed);
            });

        factory.bindComponent(
            "weapon",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Weapon>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                uint8_t projectile_ref = static_cast<uint8_t>(config["projectile_ref"]);
                float fire_rate = static_cast<float>(config["fire_rate"]);
                auto vx = static_cast<int16_t>(config["velocity"]["x"]);
                auto vy = static_cast<int16_t>(config["velocity"]["y"]);

                builder.with<rtype::components::Weapon>(projectile_ref, fire_rate, vx, vy);
            });

        factory.bindComponent(
            "rate",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Rate>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float rate = static_cast<float>(config["rate"]);

                builder.with<rtype::components::Rate>(rate);
            });

        factory.bindComponent(
            "range",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Range>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float range = static_cast<float>(config["range"]);
                builder.with<rtype::components::Range>(range);
            });

        factory.bindComponent(
            "powerup",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::PowerUp>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string typeStr = static_cast<std::string>(config["type"]);
                float value = static_cast<float>(config["value"]);
                rtype::components::PowerUpType type = rtype::components::PowerUpType::SPEED_BOOST;

                if (typeStr == "weapon_upgrade" || typeStr == "WEAPON_UPGRADE") {
                    type = rtype::components::PowerUpType::WEAPON_UPGRADE;
                } else if (typeStr == "heal" || typeStr == "HEAL") {
                    type = rtype::components::PowerUpType::HEAL;
                } else if (typeStr == "big_weapon" || typeStr == "BIG_WEAPON") {
                    type = rtype::components::PowerUpType::BIG_WEAPON;
                } else if (typeStr == "ai_tracking" || typeStr == "AI_TRACKING") {
                    type = rtype::components::PowerUpType::AI_TRACKING;
                }

                builder.with<rtype::components::PowerUp>(type, value);
            });

        factory.bindComponent(
            "latency",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Latency>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &) -> void {
                builder.with<rtype::components::Latency>();
            });

        factory.bindComponent(
            "player_stats",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::PlayerStats>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &) -> void {
                builder.with<rtype::components::PlayerStats>();
            });
    }

    auto bindRTypeSystems(engine::managers::SystemFactory &factory) -> void
    {
        game::managers::bindGameSystems(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("RType", MY_YELLOW) + " Systems");

        factory.bindSystem("MovementSystem", [](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, game::components::Velocity, engine::components::State>(rtype::systems::MovementSystem());
        });

        factory.bindSystem("HitboxSystem", [](const auto &e, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, rtype::components::Hitbox, engine::components::Scale>(rtype::systems::HitboxSystem(e));
        });
    }
}
