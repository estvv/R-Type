/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** JsonObject
*/

#include "config/JsonObject.hpp"
#include "config/JsonObjectIterator.hpp"

namespace engine::config
{
    auto operator<<(std::ostream &os, const JsonObject &obj) -> std::ostream &
    {
        os << obj._json.dump(4);
        return os;
    }

    JsonObject::JsonObject(void) :
        _json(nlohmann::json::object()), _context("root")
    {
    }

    JsonObject::JsonObject(const std::string &filepath) :
        _context(filepath)
    {
        std::ifstream file(filepath);

        if (!file.is_open()) {
            throw errors::FileNotFound(filepath);
        }
        try {
            file >> _json;
        } catch (const std::exception &e) {
            throw errors::ParsingError(e.what());
        }
    }

    JsonObject::JsonObject(const nlohmann::json &json, const std::string &context) :
        _json(json), _context(context)
    {
    }

    JsonObject::JsonObject(JsonObject &&other) noexcept :
        _json(std::move(other._json)), _context(std::move(other._context))
    {
    }

    auto JsonObject::operator=(const JsonObject &other) -> JsonObject &
    {
        if (this != &other) {
            this->_json = other._json;
            this->_context = other._context;
        }
        return *this;
    }

    auto JsonObject::operator=(JsonObject &&other) noexcept -> JsonObject &
    {
        if (this != &other) {
            this->_json = std::move(other._json);
            this->_context = std::move(other._context);
        }
        return *this;
    }

    auto JsonObject::operator[](const std::string &key) const -> JsonObject
    {
        if (!this->_json.contains(key)) {
            throw errors::MissingAttributeError(this->_context + "." + key);
        }

        std::string child = this->_context + "." + key;

        return {this->_json.at(key), child};
    }

    auto JsonObject::operator[](const char *key) const -> JsonObject
    {
        return (*this)[std::string(key)];
    }

    auto JsonObject::operator==(const JsonObject &other) const -> bool
    {
        return this->_json == other._json;
    }

    auto JsonObject::operator!=(const JsonObject &other) const -> bool
    {
        return this->_json != other._json;
    }

    JsonObject::operator std::string(void) const
    {
        try {
            return this->_json.get<std::string>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "string");
        }
    }

    JsonObject::operator int(void) const
    {
        try {
            return this->_json.get<int>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "int");
        }
    }

    JsonObject::operator uint8_t(void) const
    {
        try {
            return this->_json.get<uint8_t>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "uint8_t");
        }
    }

    JsonObject::operator int8_t(void) const
    {
        try {
            return this->_json.get<int8_t>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "int8_t");
        }
    }

    JsonObject::operator uint16_t(void) const
    {
        try {
            return this->_json.get<uint16_t>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "uint16_t");
        }
    }

    JsonObject::operator int16_t(void) const
    {
        try {
            return this->_json.get<int16_t>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "int16_t");
        }
    }

    JsonObject::operator uint32_t(void) const
    {
        try {
            return this->_json.get<uint32_t>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "uint32_t");
        }
    }

    JsonObject::operator float(void) const
    {
        try {
            return this->_json.get<float>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "float");
        }
    }

    JsonObject::operator double(void) const
    {
        try {
            return this->_json.get<double>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "double");
        }
    }

    JsonObject::operator bool(void) const
    {
        try {
            return this->_json.get<bool>();
        } catch (const std::exception &) {
            throw errors::BadTypeError(this->_context, "bool");
        }
    }

    auto JsonObject::begin(void) const -> JsonObjectIterator
    {
        return {this->_json.begin(), this->_context};
    }

    auto JsonObject::end(void) const -> JsonObjectIterator
    {
        return {this->_json.end(), this->_context};
    }

    auto JsonObject::getKeys(void) const -> std::vector<std::string>
    {
        std::vector<std::string> keys;

        if (this->_json.is_object()) {
            for (const auto &element : this->_json.items()) {
                keys.push_back(element.key());
            }
        }
        return keys;
    }

    auto JsonObject::getArray(void) const -> std::vector<JsonObject>
    {
        std::vector<JsonObject> result;

        if (this->_json.is_array()) {
            size_t index = 0;
            for (const auto &element : this->_json) {
                std::string childContext = this->_context + "." + std::to_string(index);

                result.emplace_back(element, childContext);

                index++;
            }
        }
        return result;
    }

    auto JsonObject::hasKey(const std::string &key) const -> bool
    {
        return this->_json.contains(key);
    }
}
