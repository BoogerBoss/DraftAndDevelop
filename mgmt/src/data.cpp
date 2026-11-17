#include "footballmgmt/data.h"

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

} // namespace fmgmt
