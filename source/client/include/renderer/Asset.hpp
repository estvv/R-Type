/*
** EPITECH PROJECT, 2025
** r-type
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
            // Constructors
            Asset(const std::string &key, const std::string &filepath);

            // Destructors
            ~Asset() = default;

            // Getters
            const std::string &getKey(void) const;
            const std::string &getFilepath(void) const;

            // Setters
            void setKey(const std::string &key);
            void setFilepath(const std::string &filepath);

        private:
            std::string _key;
            std::string _filepath;
    };
};
