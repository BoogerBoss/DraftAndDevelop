#include "footballcall/json.h"

#include <cstdlib>

namespace fcall {

namespace {
const JsonValue& null_value()
{
    static const JsonValue v;
    return v;
}
} // namespace

class JsonParser {
public:
    explicit JsonParser(const std::string& t) : t_(t) {}

    JsonValue document()
    {
        JsonValue v = value();
        space();
        if (i_ != t_.size()) fail("extra text after the document");
        return v;
    }

private:
    [[noreturn]] void fail(const std::string& what) const
    {
        int line = 1;
        for (std::size_t k = 0; k < i_ && k < t_.size(); ++k) line += t_[k] == '\n';
        throw std::runtime_error("line " + std::to_string(line) + ": " + what);
    }
    void space()
    {
        while (i_ < t_.size() && (t_[i_] == ' ' || t_[i_] == '\t' || t_[i_] == '\n' || t_[i_] == '\r')) ++i_;
    }
    bool take(char c)
    {
        space();
        if (i_ < t_.size() && t_[i_] == c) {
            ++i_;
            return true;
        }
        return false;
    }
    void expect(char c)
    {
        if (!take(c)) fail(std::string("expected '") + c + "'");
    }
    bool word(const char* w)
    {
        const std::string s(w);
        if (t_.compare(i_, s.size(), s) == 0) {
            i_ += s.size();
            return true;
        }
        return false;
    }
    static void utf8(std::string& out, unsigned cp)
    {
        if (cp < 0x80) out += static_cast<char>(cp);
        else if (cp < 0x800) {
            out += static_cast<char>(0xC0 | (cp >> 6));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        } else {
            out += static_cast<char>(0xE0 | (cp >> 12));
            out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
            out += static_cast<char>(0x80 | (cp & 0x3F));
        }
    }
    std::string string()
    {
        expect('"');
        std::string out;
        while (true) {
            if (i_ >= t_.size()) fail("unfinished string");
            const char c = t_[i_++];
            if (c == '"') break;
            if (c != '\\') {
                out += c;
                continue;
            }
            if (i_ >= t_.size()) fail("unfinished escape");
            const char e = t_[i_++];
            switch (e) {
            case '"': out += '"'; break;
            case '\\': out += '\\'; break;
            case '/': out += '/'; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'n': out += '\n'; break;
            case 'r': out += '\r'; break;
            case 't': out += '\t'; break;
            case 'u': {
                if (i_ + 4 > t_.size()) fail("bad \\u escape");
                utf8(out, static_cast<unsigned>(std::strtoul(t_.substr(i_, 4).c_str(), nullptr, 16)));
                i_ += 4;
                break;
            }
            default: fail("bad escape");
            }
        }
        return out;
    }
    JsonValue value()
    {
        space();
        if (i_ >= t_.size()) fail("expected a value");
        JsonValue v;
        const char c = t_[i_];
        if (c == '{') {
            ++i_;
            v.type_ = JsonValue::Type::Object;
            if (take('}')) return v;
            do {
                space();
                std::string k = string();
                expect(':');
                v.o_.emplace_back(std::move(k), value());
            } while (take(','));
            expect('}');
        } else if (c == '[') {
            ++i_;
            v.type_ = JsonValue::Type::Array;
            if (take(']')) return v;
            do v.a_.push_back(value());
            while (take(','));
            expect(']');
        } else if (c == '"') {
            v.type_ = JsonValue::Type::String;
            v.s_ = string();
        } else if (word("true")) {
            v.type_ = JsonValue::Type::Bool;
            v.b_ = true;
        } else if (word("false")) {
            v.type_ = JsonValue::Type::Bool;
        } else if (word("null")) {
        } else if (c == '-' || (c >= '0' && c <= '9')) {
            const char* start = t_.c_str() + i_;
            char* end = nullptr;
            v.type_ = JsonValue::Type::Number;
            v.n_ = std::strtod(start, &end);
            if (end == start) fail("bad number");
            i_ += static_cast<std::size_t>(end - start);
        } else {
            fail(std::string("unexpected '") + c + "'");
        }
        return v;
    }

    const std::string& t_;
    std::size_t i_ = 0;
};

JsonValue JsonValue::parse(const std::string& text) { return JsonParser(text).document(); }

bool JsonValue::as_bool() const
{
    if (type_ != Type::Bool) throw std::runtime_error("expected true or false");
    return b_;
}
double JsonValue::as_number() const
{
    if (type_ != Type::Number) throw std::runtime_error("expected a number");
    return n_;
}
const std::string& JsonValue::as_string() const
{
    if (type_ != Type::String) throw std::runtime_error("expected a string");
    return s_;
}
std::size_t JsonValue::size() const { return type_ == Type::Array ? a_.size() : type_ == Type::Object ? o_.size() : 0; }
const JsonValue& JsonValue::at(std::size_t i) const { return i < a_.size() ? a_[i] : null_value(); }
const std::vector<std::pair<std::string, JsonValue>>& JsonValue::items() const { return o_; }
bool JsonValue::contains(const std::string& key) const
{
    for (const auto& [k, v] : o_)
        if (k == key) return true;
    return false;
}
const JsonValue& JsonValue::operator[](const std::string& key) const
{
    for (const auto& [k, v] : o_)
        if (k == key) return v;
    return null_value();
}
std::string JsonValue::value(const std::string& key, const std::string& def) const
{
    const JsonValue& v = (*this)[key];
    return v.is_string() ? v.s_ : def;
}
double JsonValue::value(const std::string& key, double def) const
{
    const JsonValue& v = (*this)[key];
    return v.is_number() ? v.n_ : def;
}
bool JsonValue::value(const std::string& key, bool def) const
{
    const JsonValue& v = (*this)[key];
    return v.is_boolean() ? v.b_ : def;
}

} // namespace fcall
