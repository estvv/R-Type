/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** JsonObjectIterator
*/

#pragma once

#include <memory>
#include <nlohmann/json.hpp>

namespace engine::config
{
    class JsonObject;

    /**
     * @brief Iterator for JsonObject
     */
    class JsonObjectIterator
    {
        public:
            /**
             * @brief Construct a new Json Object Iterator object
             *
             * @param it nlohmann::json::const_iterator
             */
            JsonObjectIterator(const nlohmann::json::const_iterator &it, const std::string &parentContext);

            /**
             * @brief Compare two JsonObjectIterators for equality
             *
             * @param other Other instance to compare
             * @return true if equal
             * @return false otherwise
             */
            auto operator==(const JsonObjectIterator &other) const -> bool;

            /**
             * @brief Compare two JsonObjectIterators for inequality
             *
             * @param other Other instance to compare
             * @return true if not equal
             * @return false otherwise
             */
            auto operator!=(const JsonObjectIterator &other) const -> bool;

            /**
             * @brief Increment the iterator
             */
            auto operator++(void) -> void;

            /**
             * @brief Dereference the iterator
             *
             * @return std::pair<std::string, engine::config::JsonObject>
             */
            auto operator*(void) const -> std::pair<std::string, engine::config::JsonObject>;

        private:
            /**
             * @brief Instance nlohmann::json iterator
             */
            nlohmann::json::const_iterator _it;

            /**
             * @brief Parent context for error reporting
             */
            std::string _parentContext;
    };
}
