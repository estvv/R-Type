/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ScoreboardRenderingSystem.cpp
*/

#include "systems/game/ScoreboardRenderingSystem.hpp"

namespace client::systems
{
    ScoreboardRenderingSystem::ScoreboardRenderingSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    void ScoreboardRenderingSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<rtype::components::PlayerStats> &stats, engine::ecs::SparseArray<rtype::components::Type> &types)
    {
        float x = 1680.0F;
        float y = 400.0F;

        int playerCount = 0;
        for (auto &&[_, playerStat, type] : engine::ecs::Zipper(stats, types)) {
            if (type.getType() == static_cast<uint8_t>(rtype::enums::EntityType::PLAYER)) {
                playerCount++;
            }
        }

        if (playerCount == 0) {
            return;
        }

        this->_graphics->drawRectangle(x, y, 220.0F, 45.0F + (static_cast<float>(playerCount) * 25.0F), engine::math::ColorRGBA(0, 0, 0, 160));
        this->_graphics->drawText("Scoreboard", static_cast<int>(x + 10), static_cast<int>(y + 8), 20.0F, engine::math::ColorRGBA(255, 255, 0, 255), engine::math::DEFAULT_TRANSPARENT);

        int rowIdx = 0;
        for (auto &&[i, playerStat, type] : engine::ecs::Zipper(stats, types)) {
            if (type.getType() != static_cast<uint8_t>(rtype::enums::EntityType::PLAYER)) {
                continue;
            }

            float rowY = y + 35.0F + (static_cast<float>(rowIdx) * 25.0F);

            std::string name = playerStat.username.empty() ? "Player " + std::to_string(i) : playerStat.username;

            this->_graphics->drawText(name + ": " + std::to_string(playerStat.bulletsHit), static_cast<int>(x + 10), static_cast<int>(rowY), 18.0F, engine::math::DEFAULT_WHITE,
                                      engine::math::DEFAULT_TRANSPARENT);

            rowIdx++;
        }
    }
}
