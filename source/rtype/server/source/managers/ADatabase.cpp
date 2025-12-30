/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ADatabase
*/

#include "managers/ADatabase.hpp"

namespace server::managers
{
    ADatabase::ADatabase() :
        _db(nullptr)
    {
    }

    ADatabase::~ADatabase()
    {
        this->_closeInternal();
    }

    auto ADatabase::init(const std::string &path) -> void
    {
        if (sqlite3_open(path.c_str(), &(this->_db)) != SQLITE_OK) {
            this->_closeInternal();
            throw std::runtime_error("Can't open database: " + std::string(sqlite3_errmsg(this->_db)));
        }
    }

    auto ADatabase::close(void) -> void
    {
        this->_closeInternal();
    }

    void ADatabase::_closeInternal(void)
    {
        if (this->_db) {
            sqlite3_close(this->_db);
            this->_db = nullptr;
        }
    }

    auto ADatabase::_execute(const std::string &sql) -> void
    {
        char *errMsg = nullptr;

        if (sqlite3_exec(this->_db, sql.c_str(), nullptr, nullptr, &errMsg) != SQLITE_OK) {
            std::string error = "SQL Error: " + std::string(errMsg);
            sqlite3_free(errMsg);
            throw std::runtime_error(error);
        }
    }

    auto ADatabase::_query(const std::string &sql, const std::function<void(sqlite3_stmt *)> &callback) -> void
    {
        sqlite3_stmt *stmt = nullptr;

        if (sqlite3_prepare_v2(this->_db, sql.c_str(), -1, &stmt, nullptr) != SQLITE_OK) {
            throw std::runtime_error("SQL Prepare Error: " + std::string(sqlite3_errmsg(this->_db)));
        }

        while (sqlite3_step(stmt) == SQLITE_ROW) {
            callback(stmt);
        }
        sqlite3_finalize(stmt);
    }
}
