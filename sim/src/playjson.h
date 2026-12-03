#pragma once
// A small JSON reader for the sim's data files (the play library, #138). Internal to the sim: no third-party code, no
// Unreal. Objects keep their keys in file order; numbers are read with std::from_chars (locale-free, correctly rounded:
// "0.95" is the same double as the C++ literal 0.95). `//` and `/* */` comments are allowed, as in management's data.

#include <cstddef>
#include <string>
#include <vector>

namespace fsim::pj {

struct Value {
    enum class Kind { Null, Bool, Number, String, Array, Object };
    Kind kind = Kind::Null;
    bool b = false;
    double n = 0;
    std::string s;
    std::vector<Value> items;     // an array's values, an object's values
    std::vector<std::string> keys; // an object's keys (same order as items)
    int line = 0;                 // where it starts in the file

    bool is_null() const { return kind == Kind::Null; }
    bool is_object() const { return kind == Kind::Object; }
    bool is_array() const { return kind == Kind::Array; }
    bool is_string() const { return kind == Kind::String; }
    bool is_number() const { return kind == Kind::Number; }
    bool is_bool() const { return kind == Kind::Bool; }
    // An object's value for key, or nullptr.
    const Value* find(const std::string& key) const;
};

// Parses a whole document; throws std::runtime_error("line N: ...") on bad JSON.
Value parse(const std::string& text);

} // namespace fsim::pj
