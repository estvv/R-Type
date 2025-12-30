/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerDatabase
*/

#pragma once

#include "ADatabase.hpp"

namespace server::managers
{
    class ServerDatabase : public ADatabase
    {
        public:
            /**
             * @brief Initialize the server database
             * @param path The path to the SQLite database file
             */
            auto init(const std::string &path) -> void override;

            // TODO: Add server-specific database methods here (e.g., player management, score tracking)

        private:
            /**
             * @brief Create necessary tables in the database
             */
            auto _createTables(void) -> void;
    };
}
