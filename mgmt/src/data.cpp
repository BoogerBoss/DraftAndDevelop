#include "footballmgmt/data.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fmgmt {

void Problems::throw_if_any() const
{
    if (list_.empty()) return;
    std::ostringstream os;
    os << context_ << ": " << list_.size() << " problem(s)";
    for (const auto& m : list_) os << "\n  - " << m;
    throw DataError(os.str());
}

std::string DataDir::default_root()
{
    // FMGMT_DATA_OVERRIDE: run against another copy of the data (a frozen snapshot while the data is being edited)
#ifdef _MSC_VER
    char* env = nullptr;
    std::size_t len = 0;
    if (_dupenv_s(&env, &len, "FMGMT_DATA_OVERRIDE") == 0 && env) {
        std::string s(env);
        std::free(env);
        if (!s.empty()) return s;
    }
#else
    if (const char* env = std::getenv("FMGMT_DATA_OVERRIDE"); env && *env) return env;
#endif
#ifdef FMGMT_DATA_DIR
    return FMGMT_DATA_DIR;
#else
    return "data";
#endif
}

bool DataDir::exists(const std::string& rel) const { return std::filesystem::exists(path(rel)); }

Json DataDir::load(const std::string& rel) const
{
    const std::string full = path(rel);
    std::ifstream in(full, std::ios::binary);
    if (!in) throw DataError("data file not found: " + full);
    std::ostringstream ss;
    ss << in.rdbuf();
    try {
        return Json::parse(ss.str(), nullptr, true, /*ignore_comments=*/true);
    } catch (const std::exception& e) {
        throw DataError("data file does not parse: " + full + "\n  " + e.what());
    }
}

Json DataDir::load_with_extends(const std::string& rel) const
{
    Json j = load(rel);
    if (j.is_object() && j.contains("extends")) {
        const std::string parent = j["extends"].get<std::string>();
        const auto slash = rel.find_last_of('/');
        const std::string folder = slash == std::string::npos ? "" : rel.substr(0, slash + 1);
        if (folder + parent + ".json" == rel) throw DataError("data file extends itself: " + rel);
        Json base = load_with_extends(folder + parent + ".json");
        j.erase("extends");
        deep_merge(base, j);
        return base;
    }
    return j;
}

void deep_merge(Json& base, const Json& patch)
{
    if (base.is_object() && patch.is_object()) {
        for (auto it = patch.begin(); it != patch.end(); ++it) {
            if (base.contains(it.key())) deep_merge(base[it.key()], it.value());
            else base[it.key()] = it.value();
        }
    } else {
        base = patch;
    }
}

int get_int(const Json& j, const char* key, Problems& p, int fallback)
{
    if (!j.contains(key)) { p.add(std::string("missing '") + key + "'"); return fallback; }
    if (!j[key].is_number_integer()) { p.add(std::string("'") + key + "' must be a whole number"); return fallback; }
    return j[key].get<int>();
}

double get_num(const Json& j, const char* key, Problems& p, double fallback)
{
    if (!j.contains(key)) { p.add(std::string("missing '") + key + "'"); return fallback; }
    if (!j[key].is_number()) { p.add(std::string("'") + key + "' must be a number"); return fallback; }
    return j[key].get<double>();
}

bool get_bool(const Json& j, const char* key, Problems& p, bool fallback)
{
    if (!j.contains(key)) { p.add(std::string("missing '") + key + "'"); return fallback; }
    if (!j[key].is_boolean()) { p.add(std::string("'") + key + "' must be true or false"); return fallback; }
    return j[key].get<bool>();
}

std::string get_str(const Json& j, const char* key, Problems& p, const std::string& fallback)
{
    if (!j.contains(key)) { p.add(std::string("missing '") + key + "'"); return fallback; }
    if (!j[key].is_string()) { p.add(std::string("'") + key + "' must be text"); return fallback; }
    return j[key].get<std::string>();
}

void check_schema(const Json& v, const Json& spec, const std::string& path, Problems& p)
{
    if (spec.is_string()) {
        const std::string s = spec.get<std::string>();
        const auto sp = s.find(' ');
        const std::string type = s.substr(0, sp);
        const std::string arg = sp == std::string::npos ? "" : s.substr(sp + 1);
        auto range = [&](double& lo, double& hi) {
            const auto dots = arg.find("..");
            lo = std::stod(arg.substr(0, dots));
            hi = std::stod(arg.substr(dots + 2));
        };
        if (type == "bool") {
            if (!v.is_boolean()) p.add(path + ": must be true or false");
        } else if (type == "int") {
            double lo, hi;
            range(lo, hi);
            if (!v.is_number_integer()) p.add(path + ": must be a whole number");
            else if (v.get<double>() < lo || v.get<double>() > hi) p.add(path + " = " + v.dump() + ", must be " + arg);
        } else if (type == "num") {
            double lo, hi;
            range(lo, hi);
            if (!v.is_number()) p.add(path + ": must be a number");
            else if (v.get<double>() < lo || v.get<double>() > hi) p.add(path + " = " + v.dump() + ", must be " + arg);
        } else if (type == "str") {
            if (!v.is_string()) p.add(path + ": must be text");
        } else if (type == "enum") {
            if (!v.is_string()) { p.add(path + ": must be one of " + arg); return; }
            const std::string x = "|" + arg + "|";
            if (x.find("|" + v.get<std::string>() + "|") == std::string::npos) p.add(path + " = '" + v.get<std::string>() + "', must be one of " + arg);
        } else {
            p.add(path + ": schema has unknown type '" + type + "'");
        }
        return;
    }
    if (spec.is_object() && spec.contains("_list")) {
        if (!v.is_array()) { p.add(path + ": must be a list"); return; }
        if (spec.contains("_min") && v.size() < spec["_min"].get<std::size_t>()) p.add(path + ": needs at least " + spec["_min"].dump() + " item(s)");
        for (std::size_t i = 0; i < v.size(); ++i) check_schema(v[i], spec["_list"], path + "[" + std::to_string(i) + "]", p);
        return;
    }
    if (spec.is_object()) {
        if (!v.is_object()) { p.add(path + ": must be a group of settings"); return; }
        for (auto it = spec.begin(); it != spec.end(); ++it) {
            if (!v.contains(it.key())) p.add(path + "." + it.key() + ": missing");
            else check_schema(v[it.key()], it.value(), path + "." + it.key(), p);
        }
        for (auto it = v.begin(); it != v.end(); ++it)
            if (!spec.contains(it.key())) p.add(path + "." + it.key() + ": unknown setting");
        return;
    }
    p.add(path + ": bad schema entry");
}

} // namespace fmgmt
