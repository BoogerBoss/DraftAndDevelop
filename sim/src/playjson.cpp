#include "playjson.h"

#include <charconv>
#include <stdexcept>

namespace fsim::pj {

const Value* Value::find(const std::string& key) const
{
    if (kind != Kind::Object) return nullptr;
    for (std::size_t i = 0; i < keys.size(); ++i)
        if (keys[i] == key) return &items[i];
    return nullptr;
}

namespace {

class Parser {
public:
    explicit Parser(const std::string& t) : t_(t) {}

    Value document()
    {
        Value v = value(0);
        space();
        if (i_ != t_.size()) fail("extra text after the document");
        return v;
    }

private:
    const std::string& t_;
    std::size_t i_ = 0;
    int line_ = 1;

    [[noreturn]] void fail(const std::string& what) const { throw std::runtime_error("line " + std::to_string(line_) + ": " + what); }

    void space()
    {
        while (i_ < t_.size()) {
            const char c = t_[i_];
            if (c == '\n') {
                ++line_;
                ++i_;
            } else if (c == ' ' || c == '\t' || c == '\r') {
                ++i_;
            } else if (c == '/' && i_ + 1 < t_.size() && t_[i_ + 1] == '/') {
                while (i_ < t_.size() && t_[i_] != '\n') ++i_;
            } else if (c == '/' && i_ + 1 < t_.size() && t_[i_ + 1] == '*') {
                i_ += 2;
                while (i_ + 1 < t_.size() && !(t_[i_] == '*' && t_[i_ + 1] == '/')) {
                    if (t_[i_] == '\n') ++line_;
                    ++i_;
                }
                if (i_ + 1 >= t_.size()) fail("unclosed comment");
                i_ += 2;
            } else {
                break;
            }
        }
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
        std::size_t n = 0;
        while (w[n]) ++n;
        if (t_.compare(i_, n, w) != 0) return false;
        i_ += n;
        return true;
    }

    Value value(int depth)
    {
        if (depth > 64) fail("nested too deep");
        space();
        if (i_ >= t_.size()) fail("unexpected end of file");
        Value v;
        v.line = line_;
        const char c = t_[i_];
        if (c == '{') {
            ++i_;
            v.kind = Value::Kind::Object;
            if (take('}')) return v;
            do {
                space();
                if (i_ >= t_.size() || t_[i_] != '"') fail("expected a key in quotes");
                std::string k = string();
                for (const std::string& seen : v.keys)
                    if (seen == k) fail("key \"" + k + "\" given twice");
                expect(':');
                v.keys.push_back(std::move(k));
                v.items.push_back(value(depth + 1));
            } while (take(','));
            expect('}');
        } else if (c == '[') {
            ++i_;
            v.kind = Value::Kind::Array;
            if (take(']')) return v;
            do {
                v.items.push_back(value(depth + 1));
            } while (take(','));
            expect(']');
        } else if (c == '"') {
            v.kind = Value::Kind::String;
            v.s = string();
        } else if (word("true")) {
            v.kind = Value::Kind::Bool;
            v.b = true;
        } else if (word("false")) {
            v.kind = Value::Kind::Bool;
        } else if (word("null")) {
            v.kind = Value::Kind::Null;
        } else if (c == '-' || (c >= '0' && c <= '9')) {
            v.kind = Value::Kind::Number;
            v.n = number();
        } else {
            fail(std::string("unexpected '") + c + "'");
        }
        return v;
    }

    std::string string()
    {
        ++i_; // the opening quote
        std::string out;
        while (true) {
            if (i_ >= t_.size()) fail("unclosed string");
            const char c = t_[i_++];
            if (c == '"') break;
            if (c == '\n') fail("line break inside a string");
            if (c != '\\') {
                out += c;
                continue;
            }
            if (i_ >= t_.size()) fail("unclosed string");
            const char e = t_[i_++];
            switch (e) {
            case '"': out += '"'; break;
            case '\\': out += '\\'; break;
            case '/': out += '/'; break;
            case 'n': out += '\n'; break;
            case 't': out += '\t'; break;
            case 'r': out += '\r'; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'u': {
                if (i_ + 4 > t_.size()) fail("bad \\u escape");
                unsigned cp = 0;
                const auto r = std::from_chars(t_.data() + i_, t_.data() + i_ + 4, cp, 16);
                if (r.ptr != t_.data() + i_ + 4) fail("bad \\u escape");
                i_ += 4;
                // UTF-8 (the basic plane; the data is plain text)
                if (cp < 0x80) {
                    out += static_cast<char>(cp);
                } else if (cp < 0x800) {
                    out += static_cast<char>(0xC0 | (cp >> 6));
                    out += static_cast<char>(0x80 | (cp & 0x3F));
                } else {
                    out += static_cast<char>(0xE0 | (cp >> 12));
                    out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
                    out += static_cast<char>(0x80 | (cp & 0x3F));
                }
                break;
            }
            default: fail(std::string("bad escape \\") + e);
            }
        }
        return out;
    }

    double number()
    {
        const std::size_t start = i_;
        if (t_[i_] == '-') ++i_;
        auto digits = [&] {
            const std::size_t d = i_;
            while (i_ < t_.size() && t_[i_] >= '0' && t_[i_] <= '9') ++i_;
            if (i_ == d) fail("bad number");
        };
        digits();
        if (i_ < t_.size() && t_[i_] == '.') {
            ++i_;
            digits();
        }
        if (i_ < t_.size() && (t_[i_] == 'e' || t_[i_] == 'E')) {
            ++i_;
            if (i_ < t_.size() && (t_[i_] == '+' || t_[i_] == '-')) ++i_;
            digits();
        }
        double d = 0;
        const auto r = std::from_chars(t_.data() + start, t_.data() + i_, d);
        if (r.ec != std::errc() || r.ptr != t_.data() + i_) fail("bad number");
        return d;
    }
};

} // namespace

Value parse(const std::string& text) { return Parser(text).document(); }

} // namespace fsim::pj
