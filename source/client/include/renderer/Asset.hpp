/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Asset
*/

#pragma once

#include <string>

namespace renderer
{
    class Asset
    {
        public:
            /**
             * @brief Construct a new Asset object
             *
             * @param key asset key
             * @param filepath asset filepath
             */
            Asset(const std::string &key, const std::string &filepath);

            /**
             * @brief Destroy the Asset object
             */
            ~Asset() = default;

            /**
             * @brief Get the Key object
             *
             * @return the asset key
             */
            [[nodiscard]] auto getKey(void) const -> const std::string &;

            /**
             * @brief Get the Filepath object
             *
             * @return the asset filepath
             */
            [[nodiscard]] auto getFilepath(void) const -> const std::string &;

            /**
             * @brief Set the Key object
             *
             * @param key asset key
             */
            auto setKey(const std::string &key) -> void;

            /**
             * @brief Set the Filepath object
             *
             * @param filepath asset filepath
             */
            auto setFilepath(const std::string &filepath) -> void;

        private:
            /**
             * @brief The asset key
             */
            std::string _key;

            /**
             * @brief The asset filepath
             */
            std::string _filepath;
    };
}
