/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** JsonObject
*/

#pragma once

#include <cstdint>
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
            friend auto operator<<(std::ostream &os, const JsonObject &obj) -> std::ostream &;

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
            JsonObject(const JsonObject &other) = default;

            /**
             * @brief Construct a new Json Object object
             *
             * @param other Other JsonObject to move
             */
            JsonObject(JsonObject &&other) noexcept;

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

            /**
             * @brief Move assignment operator
             *
             * @param other Other JsonObject to move
             * @return Instance of JsonObject
             */
            auto operator=(JsonObject &&other) noexcept -> JsonObject &;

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
             * @brief Construct a new operator uint8_t object
             */
            explicit operator uint8_t(void) const;

            /**
             * @brief Construct a new operator int8_t object
             */
            explicit operator int8_t(void) const;

            /**
             * @brief Construct a new operator uint16_t object
             */
            explicit operator uint16_t(void) const;

            /**
             * @brief Construct a new operator int16_t object
             */
            explicit operator int16_t(void) const;

            /**
             * @brief Construct a new operator uint32_t object
             */
            explicit operator uint32_t(void) const;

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

            /**
             * @brief Get iterator to the beginning
             *
             * @return The first iterator
             */
            auto begin(void) const -> JsonObjectIterator;

            /**
             * @brief Get iterator to the end
             *
             * @return The end iterator
             */
            auto end(void) const -> JsonObjectIterator;

            /**
             * @brief Get all keys in the JSON object
             *
             * @return Vector of keys
             */
            auto getKeys(void) const -> std::vector<std::string>;

            /**
             * @brief Get the array of JsonObjects
             *
             * @return Vector of JsonObjects
             */
            auto getArray(void) const -> std::vector<JsonObject>;

            /**
             * @brief Check if the JSON object has a specific key
             *
             * @param key Key to check
             * @return true if key exists
             * @return false otherwise
             */
            auto hasKey(const std::string &key) const -> bool;

        private:
            /**
             * @brief Instance of nlohmann::json that holds the JSON data
             */
            nlohmann::json _json;

            /**
             * @brief Context string for error reporting
             */
            std::string _context;
    };
}
