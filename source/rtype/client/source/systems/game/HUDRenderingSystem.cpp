/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** HUDRenderingSystem.cpp
*/

#include "systems/game/HUDRenderingSystem.hpp"

namespace client::systems
{
    HUDRenderingSystem::HUDRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    void HUDRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<rtype::components::Life> &lives, engine::ecs::SparseArray<engine::components::Text> &texts,
                                        engine::ecs::SparseArray<rtype::components::Type> &types, engine::ecs::SparseArray<game::components::NetworkID> &netIds,
                                        engine::ecs::SparseArray<rtype::components::Latency> &latencies)
    {
        float height = 40.0F;
        float width = 350.0F;
        int count = 0;

        for (auto &&[_, life, text, type, netId, latency] : engine::ecs::Zipper(lives, texts, types, netIds, latencies)) {
            if (type.getType() != static_cast<uint8_t>(rtype::enums::EntityType::PLAYER)) {
                continue;
            }

            float y = 10.0F + (static_cast<float>(count) * (height + 5.0F));
            float usernameY = y + (height / 2.0F) - 10.0F;

            this->_graphics->drawRectangle(10, y, width, height, engine::math::ColorRGBA(0, 0, 0, 150));
            this->_graphics->drawText(text.getText() + ":", 20, static_cast<int>(usernameY), 20.0F, engine::math::DEFAULT_WHITE, engine::math::DEFAULT_TRANSPARENT);

            float textX = 20 + this->_graphics->getTextSize(text.getText(), 20).getX() + 15.0F;

            if (life.getHealth() <= 0) {
                this->_graphics->drawText("DEAD", static_cast<int>(textX), static_cast<int>(usernameY), 20.0F, engine::math::ColorRGBA(150, 150, 150, 255), engine::math::DEFAULT_TRANSPARENT);
                this->_graphics->drawTexture("SKULL", static_cast<int>(textX + this->_graphics->getTextSize("DEAD", 20).getX() + 10.0F), static_cast<int>(y + 8), 24, 24);
            } else {
                engine::math::ColorRGBA color =
                    static_cast<float>(life.getHealth()) < (static_cast<float>(life.getMaxHealth()) * 0.3F) ? engine::math::ColorRGBA(255, 50, 50, 255) : engine::math::DEFAULT_WHITE;

                this->_graphics->drawText(std::to_string(life.getHealth()), static_cast<int>(textX), static_cast<int>(usernameY), 20.0F, color, engine::math::DEFAULT_TRANSPARENT);

                float heartX = textX + this->_graphics->getTextSize(std::to_string(life.getHealth()), 20).getX() + 10.0F;
                this->_graphics->drawTexture("HEART", static_cast<int>(heartX), static_cast<int>(y + 8), 24, 24);

                engine::math::ColorRGBA colorPing = {0, 255, 0, 255};
                uint16_t pingValue = latency.getLatency();

                if (pingValue > 50 && pingValue < 100) {
                    colorPing = {255, 165, 0, 255};
                } else if (pingValue >= 100) {
                    colorPing = {255, 0, 0, 255};
                }

                float pingX = heartX + 40.0F;
                std::string pingStr = std::to_string(latency.getLatency()) + "ms";

                this->_graphics->drawText(pingStr, static_cast<int>(pingX), static_cast<int>(usernameY), 20.0F, colorPing, engine::math::DEFAULT_TRANSPARENT);
                this->_graphics->drawTexture("PING", static_cast<int>(pingX + this->_graphics->getTextSize(pingStr, 20).getX() + 8.0F), static_cast<int>(y + 8.0F), 24, 24);
            }

            count++;
        }
    }
}
