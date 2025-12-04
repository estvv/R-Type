/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MapParser
*/

#pragma once
#include <vector>
#include "config/JsonObject.hpp"
#include "game/MapEntities.hpp"

namespace client::game
{
    class MapParser
    {
        public:
            /**
             * @brief Construct a new Map Parser object
             *
             * @param filepath Path to the map JSON file
             */
            MapParser(const std::string &filepath);

            /**
             * @brief Parse the screen size from the map JSON
             *
             * @return auto ScreenSize object
             */
            [[nodiscard]] auto parseScreenSize() const -> ScreenSize;

            /**
             * @brief Parse the background from the map JSON
             *
             * @return Background object
             */
            [[nodiscard]] auto parseBackground() const -> Background;

            /**
             * @brief Parse the map entities from the map JSON
             *
             * @return std::vector<MapEntities>
             */
            [[nodiscard]] auto parseMapEntities() const -> std::vector<MapEntities>;

        private:
            std::string                _filepath;
            ::game::config::JsonObject _mapJson;
    };

}
