/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IDatabase
*/

#pragma once

#include <string>

namespace server::managers
{
    class IDatabase
    {
        public:
            virtual ~IDatabase() = default;

            /**
             * @brief Initialize the database connection
             * @param source The path or connection string to the database
             */
            virtual auto init(const std::string &source) -> void = 0;

            /**
             * @brief Close the database connection
             */
            virtual auto close(void) -> void = 0;
    };
}
