#include "footballmgmt/development.h"

#include <algorithm>
#include <cmath>

namespace fmgmt {

DevSettings load_dev_settings(const DataDir& dir, const PlayerDefs& d)
{
    const Json j = dir.load("players/development.json");
    Problems p("players/development.json");
    DevSettings s;
    const Json& pr = j.at("proficiency");
    s.profGamePerWeek = pr.value("gamePerWeek", 1.0);
    s.profPracticePerWeek = pr.value("practicePerWeek", 0.3);
    s.profPracticeCap = pr.value("practiceCap", 90.0);
    s.profSlowAbove = pr.value("slowAbove", 90.0);
    s.profSlowFactor = pr.value("slowFactor", 0.5);
    s.profUnusedPerSeason = pr.value("unusedPerSeason", 2.0);
    const Json ret = j.at("retirement");
    for (const auto& x : ret.at("byYearsPastRegression")) s.retirementByYears.push_back({x[0].get<int>(), x[1].get<double>()});
    s.retireLowOverall = ret.value("lowOverall", 58.0);
    s.retireLowMult = ret.value("lowOverallMultiplier", 2.2);
    s.retireHighOverall = ret.value("highOverall", 80.0);
    s.retireHighMult = ret.value("highOverallMultiplier", 0.5);
    s.retireYoungHighAge = ret.value("youngHighAge", 27.0);
    s.retireYoungHighMult = ret.value("youngHighMultiplier", 1.0);
    s.retireUnsignedMult = ret.value("unsignedMultiplier", 2.5);
    s.retireMaxAge = ret.value("maxAge", 44);
    s.retireOutOfLeague = ret.value("outOfLeagueSeason", 0.0);
    const Json g = j.at("guardrail");
    s.guardrailRating = g.value("rating", "acceleration");
    s.guardrailStart = g.value("start", 99);
    s.guardrailStartAge = g.value("startAge", 21);
    s.guardrailCheckAge = g.value("checkAge", 26);
    s.guardrailMin = g.value("minAtCheck", 97);
    try { d.rating(s.guardrailRating); } catch (const DataError& e) { p.add(std::string("guardrail: ") + e.what()); }
    p.throw_if_any();
    return s;
}

void proficiency_week(const PlayerDefs& d, const DevSettings& s, Player& p, const std::string& gameRole, double gameShare, double practiceValue, double weeks)
{
    const double learning = p.hidden.empty() ? 10.5 : p.trait_h(d, "learning");
    const double learn = 0.8 + 0.4 * (learning - 1.0) / 19.0;
    const std::string& listed = p.position;
    const auto& own = d.group(p.group).roles;
    for (auto& [role, v] : p.proficiency) {
        if (std::find(own.begin(), own.end(), role) == own.end()) continue; // special-teams jobs: no proficiency
        double& carry = p.profCarry[role];
        double gain = 0;
        const bool played = role == gameRole && gameShare > 0;
        if (played) gain += s.profGamePerWeek * gameShare;
        double prac = role == listed ? s.profPracticePerWeek * practiceValue : 0.0;
        if (v >= s.profPracticeCap) prac = 0; // practice alone tops out at the cap: he has to play it
        gain = (gain + prac) * learn * weeks;
        if (v >= s.profSlowAbove) gain *= s.profSlowFactor;
        if (gain > 0) {
            const double cap = played ? 100.0 : std::max<double>(v, s.profPracticeCap);
            carry += gain;
            const int whole = static_cast<int>(std::floor(carry));
            if (whole > 0) {
                carry -= whole;
                v = clampi(std::min(static_cast<int>(cap), v + whole), 1, 100);
            }
        } else if (role != listed) {
            const int fl = d.floor(listed, role);
            if (v > fl) {
                carry -= s.profUnusedPerSeason * weeks / 52.0;
                if (carry <= -1.0) {
                    const int whole = static_cast<int>(std::floor(-carry));
                    carry += whole;
                    v = std::max(fl, v - whole);
                }
            }
        }
    }
}

double retirement_chance(const PlayerDefs& d, const DevSettings& s, const Player& p, bool unsigned_)
{
    if (p.age >= s.retireMaxAge) return 1.0;
    const int past = p.age - d.group(p.group).defaultRegression;
    double c = 0;
    for (const auto& [y, chance] : s.retirementByYears)
        if (past >= y) c = chance;
    if (p.overall < s.retireLowOverall) c *= s.retireLowMult;
    if (p.overall > s.retireHighOverall) c *= s.retireHighMult;
    if (p.overall > s.retireHighOverall && p.age <= s.retireYoungHighAge) c *= s.retireYoungHighMult; // young starters keep playing
    if (unsigned_) c *= s.retireUnsignedMult;
    return clampd(c, 0, 1);
}

std::vector<double> guardrail_curve(const PlayerDefs& d, const DevSettings& s, const ProgSettings& ps, int years, Player* out)
{
    Player p;
    p.id = "GUARDRAIL";
    p.first = "Guardrail";
    p.last = "Test";
    p.group = "WR";
    p.position = "Boundary";
    p.age = s.guardrailStartAge;
    p.bg.draftAge = p.age;
    p.ratings.assign(d.ratings.size(), 40);
    const GroupDef& g = d.group(p.group);
    for (const auto& [i, v] : g.physical) p.ratings[static_cast<std::size_t>(i)] = v;
    for (const auto& [i, w] : d.role(p.position).weights)
        if (d.ratings[static_cast<std::size_t>(i)].area != Area::Physical) p.ratings[static_cast<std::size_t>(i)] = 62;
    const int acc = d.rating(s.guardrailRating);
    p.ratings[static_cast<std::size_t>(acc)] = s.guardrailStart;
    p.hidden.assign(d.hidden.size(), 10);
    p.tendencies.assign(d.tendencies.size(), 10); // #74: 1-20, neither end
    p.personality.assign(d.traits.size(), 11);
    for (const auto& r : d.graded_roles(p.group)) p.proficiency[r] = r == p.position ? 100 : d.floor(p.position, r);
    p.room = 15;
    p.pot = p.ratings;
    for (std::size_t i = 0; i < d.ratings.size(); ++i) {
        const int c = d.ratings[i].column;
        if (c != ColOutside) p.pot[i] = std::min(99.0, p.ratings[i] + p.room * ps.columnRoom[static_cast<std::size_t>(c)]);
    }
    p.mark.assign(d.ratings.size(), -1.0);
    set_column_ages(d, ps, p, nullptr);
    refresh(d, p);
    std::vector<double> curve{p.ratings[static_cast<std::size_t>(acc)]};
    for (int y = 0; y < years; ++y) {
        age_forward(d, ps, p, p.age + 1, 0.85);
        curve.push_back(p.ratings[static_cast<std::size_t>(acc)]);
    }
    if (out) *out = p;
    return curve;
}

} // namespace fmgmt
