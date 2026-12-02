// #13 staff loop (group 8 M2), section 1 read through S1, S2, S11, S12: staff morale. Dated reasons (results,
// control, career, respect, pride) plus standing ones read live (pay, security, scheme freedom, workload,
// colleagues), each scaled by the matching coach preference; the sum is a level word (the players' ladder) and a step
// in the effective-rating chain (group slider -> workload stretch -> morale), halved at professionalism 16+. Control,
// respect and career reasons also land on his tie with you (S2, sized together). Events change morale and ties,
// never personality (S12). Data: data/staff/career.json "morale".
#include "footballmgmt/staff_career.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/duties.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/owner.h"
#include "footballmgmt/relations.h"

namespace fmgmt {

namespace {

const Json& MO(const World& w) { return w.dir.cached("staff/career.json").at("morale"); }

double pref(const Staff& s, const char* key)
{
    for (const auto& p : s.preferences)
        if (p.key == key) return std::clamp(p.raw / 10.0, 0.3, 2.0);
    return 1.0;
}

int trait_of(const World& w, const Staff& s, const char* key)
{
    const int i = w.pd.trait(key);
    return i >= 0 && static_cast<std::size_t>(i) < s.personality.size() ? s.personality[static_cast<std::size_t>(i)] : 10;
}

// The standing reasons, read live: {cause, size}.
std::vector<std::pair<std::string, double>> standing(const World& w, const Staff& s)
{
    std::vector<std::pair<std::string, double>> out;
    if (s.teamId.empty()) return out;
    const Json& M = MO(w);
    // pay against his market value
    const double value = static_cast<double>(market_value(w, s, s.role));
    if (value > 0 && s.salary > 0) {
        const double r = static_cast<double>(s.salary) / value;
        const Json& P = M.at("pay");
        if (r < P.value("under", 0.85)) out.push_back({"Paid under his market value", -P.value("size", 3.0) * pref(s, "money")});
        else if (r > P.value("over", 1.15)) out.push_back({"Paid well", 0.5 * P.value("size", 3.0) * pref(s, "money")});
    }
    // security: the last year of his deal; a head coach on the hot seat
    const Json& S = M.at("security");
    if (s.contractEnd <= w.year.season && !s.leaving) out.push_back({"The last year of his deal", S.value("lastYear", -2.0) * pref(s, "job_security")});
    if (s.role == "Head coach") {
        const std::string lvl = standing_label(w, w.teams.at(s.teamId).owner.standing);
        if (lvl == "Low" || lvl == "Very low") out.push_back({"On the hot seat", S.value("hotSeat", -3.0) * pref(s, "job_security")});
    }
    // scheme freedom: a play-caller whose best-known scheme isn't the one his side runs
    if (s.role == "Offensive coordinator" || s.role == "Defensive coordinator" || s.role == "Head coach") {
        const auto& tf = w.teams.at(s.teamId);
        const bool off = s.role == "Offensive coordinator" || (s.role == "Head coach" && s.side == "offence");
        const std::string runs = off ? tf.offScheme : tf.defFamily;
        std::string best;
        double bestV = -1;
        for (const auto& [fam, sp] : s.schemes)
            if (sp.value > bestV && !runs.empty() && fam.rfind(off ? "off" : "def", 0) != std::string::npos) { bestV = sp.value; best = fam; }
        if (!runs.empty() && s.schemes.count(runs) && s.schemes.at(runs).value + 3.0 < bestV)
            out.push_back({"Not running his scheme", M.at("scheme").value("size", -2.0) * pref(s, "scheme_freedom")});
    }
    // workload: overloaded; or an ambitious coach given too little
    const Json& L = M.at("workload");
    const double cap = coach_capacity(w, s);
    if (cap > 0 && is_coach_role(w, s.role)) {
        const double load = coach_load(w, s) / cap;
        if (load > 1.5) out.push_back({"Overloaded", L.value("over", -3.0)});
        else if (load < L.value("lightFrom", 0.8) && (trait_of(w, s, "ego") + trait_of(w, s, "competitiveness")) / 2.0 >= L.value("ambitionFrom", 14.0))
            out.push_back({"Not given enough", L.value("light", -1.0)});
    }
    // colleagues: a Hostile tie with someone on the staff
    const Json& C = M.at("colleagues");
    for (const auto& o : w.st.staff)
        if (&o != &s && o.teamId == s.teamId && tie_score(w, s.id, o.id) <= C.value("hostileBelow", -40.0)) {
            out.push_back({"Can't work with " + o.name(), C.value("size", -2.0)});
            break;
        }
    return out;
}

} // namespace

bool is_coach_role(const World& w, const std::string& role)
{
    for (const auto& r : w.sd.duties.at("coachRoles"))
        if (r.get<std::string>() == role) return true;
    return false;
}

void staff_morale_event(World& w, Staff& s, const std::string& kind, const std::string& cause, double scale)
{
    const Json& E = MO(w).at("events");
    if (!E.contains(kind)) return;
    double size = E.at(kind)[0].get<double>() * scale;
    // preferences: career events by ego and competitiveness, respect by financial ambition, control by control
    if (kind == "passedOver" || kind == "promoted" || kind == "blocked") size *= std::clamp((trait_of(w, s, "ego") + trait_of(w, s, "competitiveness")) / 21.0, 0.5, 1.5);
    if (kind == "raiseGiven" || kind == "raiseRefused" || kind == "extension") size *= std::clamp(trait_of(w, s, "financial_ambition") / 10.5, 0.5, 1.5);
    if (kind == "playCallingGiven" || kind == "playCallingTaken") size *= pref(s, "control");
    MoodReason r;
    r.day = w.today;
    r.fadeDays = E.at(kind)[1].get<int>();
    r.kind = kind;
    r.cause = cause;
    r.team = s.teamId;
    r.size = size;
    s.morale.push_back(r);
    // control, respect and career also land on his tie with you (S2): a lasting reason sized with it
    if (!s.teamId.empty() && MO(w).at("onTie").contains(kind))
        tie_reason(w, s.id, decision_maker(w, s.teamId), "staff_" + kind, size * MO(w).value("tieScale", 3.0), cause, {}, MO(w).at("onTie").at(kind).get<double>());
}

std::vector<std::pair<std::string, double>> staff_morale_why(const World& w, const Staff& s)
{
    auto out = standing(w, s);
    std::map<std::string, double> by;
    for (const auto& r : s.morale)
        if (const double now = reason_now(w, r); std::abs(now) >= 0.05) by[r.cause] += now;
    for (const auto& [c, v] : by) out.push_back({c, v});
    std::stable_sort(out.begin(), out.end(), [](const auto& a, const auto& b) { return std::abs(a.second) > std::abs(b.second); });
    return out;
}

double staff_morale_score(const World& w, const Staff& s)
{
    double v = 0;
    for (const auto& [c, x] : standing(w, s)) v += x;
    for (const auto& r : s.morale) v += reason_now(w, r);
    return v;
}

std::string staff_morale_word(const World& w, const Staff& s)
{
    const Json& L = MO(w).at("levels");
    const double v = staff_morale_score(w, s);
    std::string word = L.at("words")[0].get<std::string>();
    for (std::size_t i = 0; i < L.at("cuts").size(); ++i)
        if (v >= L.at("cuts")[i].get<double>()) word = L.at("words")[i].get<std::string>();
    return word;
}

double staff_morale_mult(const World& w, const Staff& s)
{
    if (s.teamId.empty() || (s.morale.empty() && s.salary == 0)) return 1.0;
    const Json& L = MO(w).at("levels");
    const double v = staff_morale_score(w, s);
    double m = L.at("mult")[0].get<double>();
    for (std::size_t i = 0; i < L.at("cuts").size(); ++i)
        if (v >= L.at("cuts")[i].get<double>()) m = L.at("mult")[i].get<double>();
    if (trait_of(w, s, "professionalism") >= MO(w).value("professionalismFrom", 16)) m = 1.0 + 0.5 * (m - 1.0); // a professional keeps it out of his work
    return m;
}

double staff_morale_reading(const World& w, const std::string& team)
{
    // the staff's morale, head coach x3, coordinators x2, everyone else x1, on 0-100 (50 = Content's middle)
    double s = 0, n = 0;
    for (const auto& st : w.st.staff) {
        if (st.teamId != team || st.role == "General manager" || st.role == "Assistant GM" || business_role(w, st.role)) continue;
        const double wt = st.role == "Head coach" ? 3.0 : st.role.find("coordinator") != std::string::npos ? 2.0 : 1.0;
        s += wt * staff_morale_score(w, st);
        n += wt;
    }
    return std::clamp(50.0 + MO(w).value("approvalScale", 2.5) * (n > 0 ? s / n : 0.0), 0.0, 100.0);
}

void staff_morale_week(World& w, const std::string& team)
{
    bool won = false, played = false;
    for (auto it = w.season.results.rbegin(); it != w.season.results.rend() && !played; ++it)
        if (it->home == team || it->away == team) { played = true; won = (it->home == team ? it->homeScore > it->awayScore : it->awayScore > it->homeScore); }
    if (!played) return;
    const Json& R = MO(w).at("results");
    for (auto& s : w.st.staff) {
        if (s.teamId != team || business_role(w, s.role)) continue;
        const double comp = std::clamp(trait_of(w, s, "competitiveness") / 10.5, 0.5, 1.5);
        MoodReason r;
        r.day = w.today;
        r.fadeDays = R.value("fade", 42);
        r.kind = "results";
        r.cause = won ? "Winning" : "Losing";
        r.team = team;
        r.size = (won ? R.value("win", 1.0) : R.value("loss", -1.0)) * comp * pref(s, "winning");
        s.morale.push_back(r);
        // old reasons go
        s.morale.erase(std::remove_if(s.morale.begin(), s.morale.end(), [&](const MoodReason& m) { return reason_now(w, m) == 0.0 && w.today > m.day; }), s.morale.end());
    }
}

} // namespace fmgmt
