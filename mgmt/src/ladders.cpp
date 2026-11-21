#include "footballmgmt/ladders.h"

namespace fmgmt {

namespace {

const Json* ladder_of(const World& w, const std::string& ladder)
{
    if (!w.ladders.contains("ladders") || !w.ladders.at("ladders").contains(ladder)) return nullptr;
    return &w.ladders.at("ladders").at(ladder);
}

const Json* cuts_of(const Json& L, const std::string& scale)
{
    if (!L.contains("cuts") || L.at("cuts").empty()) return nullptr;
    const Json& C = L.at("cuts");
    if (!scale.empty() && C.contains(scale)) return &C.at(scale);
    return &C.begin().value();
}

} // namespace

int step_for(const World& w, const std::string& ladder, double value, const std::string& scale)
{
    const Json* L = ladder_of(w, ladder);
    if (!L) return -1;
    const Json* cuts = cuts_of(*L, scale);
    if (!cuts) return -1;
    int step = 0;
    for (std::size_t i = 0; i < cuts->size(); ++i)
        if (value >= (*cuts)[i].get<double>()) step = static_cast<int>(i);
    return step;
}

std::string label_for(const World& w, const std::string& ladder, double value, const std::string& scale)
{
    const Json* L = ladder_of(w, ladder);
    const int s = step_for(w, ladder, value, scale);
    if (!L || s < 0 || s >= static_cast<int>(L->at("words").size())) return "";
    return L->at("words")[static_cast<std::size_t>(s)].get<std::string>();
}

std::string bipolar_label(const World& w, double value, const std::string& low, const std::string& high, bool behaviour)
{
    const Json* L = ladder_of(w, "bipolar");
    const int s = step_for(w, "bipolar", value, "1-20");
    if (!L || s < 0) return "";
    std::string t = L->at(behaviour ? "behaviour" : "words")[static_cast<std::size_t>(s)].get<std::string>();
    auto lower = [](std::string x) { if (!x.empty() && x[0] >= 'A' && x[0] <= 'Z') x[0] = static_cast<char>(x[0] - 'A' + 'a'); return x; };
    auto sub = [&](const std::string& key, const std::string& val) {
        for (std::size_t at; (at = t.find(key)) != std::string::npos;) t.replace(at, key.size(), val);
    };
    const bool lead = t.rfind("{", 0) == 0;
    sub("{a}", lead ? low : lower(low));
    sub("{b}", lead ? high : lower(high));
    return t;
}

std::string letter_range(const FogSettings& fs, int lo, int hi)
{
    const std::string a = fs.letter(lo), b = fs.letter(hi);
    return a == b ? a : a + " to " + b;
}

std::string display_name(const World& w, const std::string& key)
{
    if (w.ladders.contains("names") && w.ladders.at("names").contains(key)) return w.ladders.at("names").at(key).get<std::string>();
    return key;
}

} // namespace fmgmt
