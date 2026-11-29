#pragma once

// A small JSON reader for the line files (#110): objects (keys kept in file order), arrays, strings, numbers,
// true / false / null. Enough for data/commentary and free of third-party code, so the booth compiles anywhere the
// sim does (the Unreal game module included).

#include <map>
#include <memory>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

namespace fcall {

class JsonValue {
public:
    enum class Type { Null, Bool, Number, String, Array, Object };

    Type type() const { return type_; }
    bool is_null() const { return type_ == Type::Null; }
    bool is_boolean() const { return type_ == Type::Bool; }
    bool is_number() const { return type_ == Type::Number; }
    bool is_string() const { return type_ == Type::String; }
    bool is_array() const { return type_ == Type::Array; }
    bool is_object() const { return type_ == Type::Object; }

    bool as_bool() const;
    double as_number() const;
    const std::string& as_string() const;
    std::size_t size() const;                                   // array elements or object members
    const JsonValue& at(std::size_t i) const;                   // an array element
    const std::vector<std::pair<std::string, JsonValue>>& items() const; // an object's members, in file order
    bool contains(const std::string& key) const;
    const JsonValue& operator[](const std::string& key) const;  // an object member (a null value if missing)
    // A member with a default when it's missing or the wrong kind.
    std::string value(const std::string& key, const std::string& def) const;
    std::string value(const std::string& key, const char* def) const { return value(key, std::string(def)); }
    double value(const std::string& key, double def) const;
    int value(const std::string& key, int def) const { return static_cast<int>(value(key, static_cast<double>(def))); }
    bool value(const std::string& key, bool def) const;

    // Parses a whole document; throws std::runtime_error("line L: ...") on bad JSON.
    static JsonValue parse(const std::string& text);

private:
    friend class JsonParser;
    Type type_ = Type::Null;
    bool b_ = false;
    double n_ = 0;
    std::string s_;
    std::vector<JsonValue> a_;
    std::vector<std::pair<std::string, JsonValue>> o_;
};

} // namespace fcall
