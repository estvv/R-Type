/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerDatabase
*/

#include "managers/ServerDatabase.hpp"

namespace server::managers
{
    auto ServerDatabase::init(const std::string &path) -> void
    {
        ADatabase::init(path);
        this->_createTables();
    }

    auto ServerDatabase::_createTables(void) -> void
    {
        // Placeholder SQL for creating necessary tables
    }
}
