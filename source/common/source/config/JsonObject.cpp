/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** JsonObject
*/

#include "config/JsonObject.hpp"

namespace common::config
{
    JsonObject::JsonObject()
    {
        this->_json = nlohmann::json::object();
    }

    JsonObject::JsonObject(const std::string &filepath)
    {
        std::ifstream file(filepath);

        if (!file.is_open()) {
            throw std::runtime_error("Cannot open JSON file");
        }
        file >> _json;
    }

    JsonObject::JsonObject(const nlohmann::json &json)
    {
        this->_json = json;
    }

    JsonObject::JsonObject(const JsonObject &other)
    {
        this->_json = other._json;
    }

    auto JsonObject::operator[](const std::string &key) const -> JsonObject
    {
        return JsonObject(this->_json.at(key));
    }

    auto JsonObject::operator[](const char *key) const -> JsonObject
    {
        JsonObject obj = JsonObject(this->_json.at(key));
        return obj;
    }

    auto JsonObject::operator==(const JsonObject &other) const -> bool
    {
        return this->_json == other._json;
    }

    auto JsonObject::operator!=(const JsonObject &other) const -> bool
    {
        return this->_json != other._json;
    }

    JsonObject JsonObject::operator[](const std::string &key) const
    {
        return JsonObject(this->_json.at(key));
    }

    JsonObject JsonObject::operator[](const char *key) const
    {
        return JsonObject(this->_json.at(key));
    }

    JsonObject::operator std::string(void) const
    {
        return this->_json.get<std::string>();
    }

    JsonObject::operator int(void) const
    {
        return this->_json.get<int>();
    }

    JsonObject::operator float(void) const
    {
        return this->_json.get<float>();
    }

    JsonObject::operator double(void) const
    {
        return this->_json.get<double>();
    }

    JsonObject::operator bool(void) const
    {
        return this->_json.get<bool>();
    }
}
