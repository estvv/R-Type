/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ADatabase
*/

#pragma once

#include <functional>
#include <iostream>
#include <sqlite3.h>
#include <stdexcept>
#include "IDatabase.hpp"
#include "logger/Logger.hpp"

namespace server::managers
{
    class ADatabase : public IDatabase
    {
        public:
            /**
             * @brief Construct a new ADatabase object
             */
            ADatabase();

            /**
             * @brief Destroy the ADatabase object
             */
            ~ADatabase() override;

            /**
             * @brief Initialize the database connection
             * @param path The path to the SQLite database file
             */
            void init(const std::string &path) override;

            /**
             * @brief Close the database connection
             */
            void close(void) override;

        protected:
            /**
             * @brief SQLite3 database handle
             */
            sqlite3 *_db;

            /**
             * @brief Non-virtual internal close helper to be safe in destructors
             */
            void _closeInternal();

            /**
             * @brief Execute a raw SQL query that does not return data (INSERT, UPDATE, CREATE)
             */
            void _execute(const std::string &sql);

            /**
             * @brief Execute a SQL query and handle results via a callback
             * @param sql The SQL query
             * @param callback Function to call for each row
             */
            void _query(const std::string &sql, const std::function<void(sqlite3_stmt *)> &callback);
    };
}
