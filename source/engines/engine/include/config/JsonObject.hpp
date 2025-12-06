/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** JsonObject
*/

#pragma once

#include <fstream>
#include <nlohmann/json.hpp>
#include <unordered_map>
#include "errors/Errors.hpp"

namespace engine::config
{
    class JsonObjectIterator;

    /**
     * @brief Represents a JSON object
     */
    class JsonObject
    {
        public:
            /**
             * @brief Construct a new Json Object object
             */
            JsonObject(void);

            /**
             * @brief Construct a new Json Object object
             *
             * @param filepath Path to the JSON file
             */
            JsonObject(const std::string &filepath);

            /**
             * @brief Construct a new Json Object object
             *
             * @param json Instance of nlohmann::json object
             */
            JsonObject(const nlohmann::json &json, const std::string &context = "root");

            /**
             * @brief Construct a new Json Object object
             *
             * @param other Other JsonObject to copy
             */
            JsonObject(const JsonObject &other);

            JsonObject(JsonObject &&other);

            /**
             * @brief Destroy the Json Object object
             */
            ~JsonObject() = default;

            /**
             * @brief Assignment operator
             *
             * @param other Other JsonObject to assign
             * @return Instance of JsonObject
             */
            auto operator=(const JsonObject &other) -> JsonObject &;

            auto operator=(JsonObject &&other) -> JsonObject &;

            /**
             * @brief Equality operator
             *
             * @param other Other JsonObject to compare
             * @return true if equal
             * @return false otherwise
             */
            auto operator==(const JsonObject &other) const -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other Other JsonObject to compare
             * @return true if not equal
             * @return false otherwise
             */
            auto operator!=(const JsonObject &other) const -> bool;

            /**
             * @brief Index operator
             *
             * @param key Key to access
             * @return The JsonObject at the given key
             */
            auto operator[](const std::string &key) const -> JsonObject;

            /**
             * @brief Index operator
             *
             * @param key Key to access
             * @return The JsonObject at the given key
             */
            auto operator[](const char *key) const -> JsonObject;

            /**
             * @brief Construct a new operator std::string object
             */
            explicit operator std::string(void) const;

            /**
             * @brief Construct a new operator int object
             */
            explicit operator int(void) const;

            /**
             * @brief Construct a new operator float object
             */
            explicit operator float(void) const;

            /**
             * @brief Construct a new operator double object
             */
            explicit operator double(void) const;

            /**
             * @brief Construct a new operator bool object
             */
            explicit operator bool(void) const;

            [[nodiscard]] auto begin(void) const -> JsonObjectIterator;
            [[nodiscard]] auto end(void) const -> JsonObjectIterator;

            [[nodiscard]] auto getKeys(void) const -> std::vector<std::string>;

        private:
            /**
             * @brief Instance of nlohmann::json that holds the JSON data
             */
            nlohmann::json _json;

            std::string _context;
    };
}
