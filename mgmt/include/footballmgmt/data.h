#pragma once

#include <map>
#include <memory>

#include <stdexcept>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

namespace fmgmt {

using Json = nlohmann::json;            // data files (input)
using OJson = nlohmann::ordered_json;   // exports: keys keep insertion order, so output is stable

// Thrown when a data file is missing, does not parse, or fails validation. The message names the
// file and every problem found, in plain English.
struct DataError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

// Collects validation problems so one run reports all of them, not just the first.
class Problems {
public:
    explicit Problems(std::string context) : context_(std::move(context)) {}
    void add(const std::string& msg) { list_.push_back(msg); }
    bool check(bool ok, const std::string& msg)
    {
        if (!ok) add(msg);
        return ok;
    }
    bool empty() const { return list_.empty(); }
    const std::vector<std::string>& list() const { return list_; }
    // Throws DataError listing every problem, if there are any.
    void throw_if_any() const;

private:
    std::string context_;
    std::vector<std::string> list_;
};

// The data folder (default: the repo's data/ directory, compiled in as FMGMT_DATA_DIR).
class DataDir {
public:
    explicit DataDir(std::string root = default_root()) : root_(std::move(root)) {}
    static std::string default_root();

    const std::string& root() const { return root_; }
    std::string path(const std::string& rel) const { return root_ + "/" + rel; }
    bool exists(const std::string& rel) const;

    // Loads and parses a JSON file (comments allowed). Throws DataError with the file name on failure.
    Json load(const std::string& rel) const;

    // Loads a file that may say "extends": "<other file stem>" (same folder): the other file is loaded
    // first and this one is deep-merged on top. Used by rules presets.
    Json load_with_extends(const std::string& rel) const;

    // load() once and keep it (settings read often; copies of this DataDir share the cache).
    const Json& cached(const std::string& rel) const
    {
        auto it = cache_->find(rel);
        if (it == cache_->end()) it = cache_->emplace(rel, load(rel)).first;
        return it->second;
    }

private:
    std::string root_;
    std::shared_ptr<std::map<std::string, Json>> cache_ = std::make_shared<std::map<std::string, Json>>();
};

// Deep merge: objects merge key by key; anything else in `patch` replaces `base`.
void deep_merge(Json& base, const Json& patch);

// Small typed getters that report missing / wrongly typed keys through Problems.
int get_int(const Json& j, const char* key, Problems& p, int fallback = 0);
double get_num(const Json& j, const char* key, Problems& p, double fallback = 0.0);
bool get_bool(const Json& j, const char* key, Problems& p, bool fallback = false);
std::string get_str(const Json& j, const char* key, Problems& p, const std::string& fallback = {});

// Checks `value` against a compact data schema (see data/rules/schema/settings.json for the notation:
// "bool", "int lo..hi", "num lo..hi", "str", "enum a|b|c", {"_list": spec, "_min": n}, or an object of
// named settings, all required, no unknown keys). Every problem goes to `p`, prefixed with `path`.
void check_schema(const Json& value, const Json& spec, const std::string& path, Problems& p);

} // namespace fmgmt
