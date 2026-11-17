#include "footballmgmt/rules.h"

#include <algorithm>
#include <filesystem>
#include <set>

namespace fmgmt {

namespace {

// Reads one group ("timing", "kicking", ...) of the rules file, checking presence, type and range,
// and flags keys it does not know (typos would otherwise be silently ignored).
class GroupReader {
public:
    GroupReader(const Json& root, const char* group, Problems& p) : group_(group), p_(p)
    {
        if (!root.contains(group) || !root[group].is_object()) {
            p.add(std::string("missing group '") + group + "'");
            j_ = Json::object();
        } else {
            j_ = root[group];
        }
    }
    ~GroupReader()
    {
        for (auto it = j_.begin(); it != j_.end(); ++it)
            if (!seen_.count(it.key())) p_.add(group_ + "." + it.key() + ": unknown setting");
    }

    int i(const char* key, int lo, int hi)
    {
        seen_.insert(key);
        Problems local(group_);
        const int v = get_int(j_, key, local, lo);
        forward(local);
        if (local.empty() && (v < lo || v > hi)) p_.add(group_ + "." + key + " = " + std::to_string(v) + ", must be " + std::to_string(lo) + "–" + std::to_string(hi));
        return v;
    }
    long long ll(const char* key, long long lo, long long hi)
    {
        seen_.insert(key);
        if (!j_.contains(key) || !j_[key].is_number_integer()) { p_.add(group_ + "." + key + ": missing or not a whole number"); return lo; }
        const long long v = j_[key].get<long long>();
        if (v < lo || v > hi) p_.add(group_ + "." + key + " out of range");
        return v;
    }
    double d(const char* key, double lo, double hi)
    {
        seen_.insert(key);
        Problems local(group_);
        const double v = get_num(j_, key, local, lo);
        forward(local);
        if (local.empty() && (v < lo || v > hi)) p_.add(group_ + "." + key + " = " + std::to_string(v) + ", out of range");
        return v;
    }
    bool b(const char* key)
    {
        seen_.insert(key);
        Problems local(group_);
        const bool v = get_bool(j_, key, local);
        forward(local);
        return v;
    }
    std::string s(const char* key, std::initializer_list<const char*> allowed)
    {
        seen_.insert(key);
        Problems local(group_);
        const std::string v = get_str(j_, key, local);
        forward(local);
        if (local.empty() && allowed.size()) {
            bool ok = false;
            for (const char* a : allowed) ok = ok || v == a;
            if (!ok) {
                std::string list;
                for (const char* a : allowed) list += std::string(list.empty() ? "" : ", ") + a;
                p_.add(group_ + "." + key + " = '" + v + "', must be one of: " + list);
            }
        }
        return v;
    }
    const Json& json() const { return j_; }
    void mark_all_seen()
    {
        for (auto it = j_.begin(); it != j_.end(); ++it) seen_.insert(it.key());
    }

private:
    void forward(const Problems& local)
    {
        for (const auto& m : local.list()) p_.add(group_ + ": " + m);
    }
    std::string group_;
    Problems& p_;
    Json j_;
    std::set<std::string> seen_;
};

OvertimeFormat ot_format(const std::string& s)
{
    if (s == "sudden_death") return OvertimeFormat::SuddenDeath;
    if (s == "both_possess") return OvertimeFormat::BothPossess;
    if (s == "alternating") return OvertimeFormat::Alternating;
    return OvertimeFormat::ModifiedFirstPossession;
}

void flatten(const Json& j, const std::string& prefix, std::map<std::string, std::string>& out)
{
    if (j.is_object()) {
        for (auto it = j.begin(); it != j.end(); ++it) flatten(it.value(), prefix.empty() ? it.key() : prefix + "." + it.key(), out);
    } else {
        out[prefix] = j.dump();
    }
}

} // namespace

const char* to_string(OvertimeFormat f)
{
    switch (f) {
    case OvertimeFormat::SuddenDeath: return "sudden_death";
    case OvertimeFormat::ModifiedFirstPossession: return "modified_first_possession";
    case OvertimeFormat::BothPossess: return "both_possess";
    case OvertimeFormat::Alternating: return "alternating";
    }
    return "?";
}

const PenaltyRule* Rules::penalty(const std::string& key) const
{
    for (const auto& p : penalties)
        if (p.key == key) return &p;
    return nullptr;
}

Rules parse_rules(const Json& j, const std::string& context)
{
    Problems p(context);
    Rules r;
    r.raw = j;
    r.id = get_str(j, "id", p);
    r.name = get_str(j, "name", p);
    r.description = j.value("description", "");
    for (auto it = j.begin(); it != j.end(); ++it) {
        static const std::set<std::string> known = {"id", "name", "description", "timing", "overtime", "kicking", "scoring",
                                                     "downsAndField", "catchAndPassing", "penalties", "playerSafety", "replay",
                                                     "roster", "leagueAndCap", "sliders"};
        if (!known.count(it.key())) p.add("unknown top-level key '" + it.key() + "'");
    }

    {
        GroupReader g(j, "timing", p);
        auto& t = r.timing;
        t.quarterMinutes = g.i("quarterMinutes", 1, 20);
        t.acceleratedClockSeconds = g.i("acceleratedClockSeconds", 0, 40);
        t.playClockSeconds = g.i("playClockSeconds", 10, 60);
        t.playClockAfterStoppageSeconds = g.i("playClockAfterStoppageSeconds", 10, 60);
        t.twoMinuteWarning = g.b("twoMinuteWarning");
        t.timeoutsPerHalf = g.i("timeoutsPerHalf", 0, 10);
        t.clockStopsOnFirstDown = g.b("clockStopsOnFirstDown");
        t.firstDownStopLastMinutesOfHalf = g.i("firstDownStopLastMinutesOfHalf", 0, 30);
        t.tenSecondRunoff = g.b("tenSecondRunoff");
    }
    {
        GroupReader g(j, "overtime", p);
        auto& o = r.overtime;
        const auto formats = {"sudden_death", "modified_first_possession", "both_possess", "alternating"};
        o.regularSeasonFormat = ot_format(g.s("regularSeasonFormat", formats));
        o.playoffFormat = ot_format(g.s("playoffFormat", formats));
        o.lengthMinutes = g.i("lengthMinutes", 1, 30);
        o.playoffLengthMinutes = g.i("playoffLengthMinutes", 1, 30);
        o.tiesAllowedRegularSeason = g.b("tiesAllowedRegularSeason");
        o.alternatingStartYardLine = g.i("alternatingStartYardLine", 1, 50);
        o.alternatingTwoPointFromPeriod = g.i("alternatingTwoPointFromPeriod", 1, 20);
        o.alternatingTwoPointPlaysOnlyFromPeriod = g.i("alternatingTwoPointPlaysOnlyFromPeriod", 1, 20);
    }
    {
        GroupReader g(j, "kicking", p);
        auto& k = r.kicking;
        k.kickoffYardLine = g.i("kickoffYardLine", 1, 50);
        k.kickoffTouchbackYardLine = g.i("kickoffTouchbackYardLine", 1, 50);
        k.kickoffStyle = g.s("kickoffStyle", {"classic", "modern"}) == "modern" ? KickoffStyle::Modern : KickoffStyle::Classic;
        k.kickoffFairCatchIsTouchback = g.b("kickoffFairCatchIsTouchback");
        k.onsideKick = g.b("onsideKick");
        k.onsideOnlyWhenTrailingInFourthQuarter = g.b("onsideOnlyWhenTrailingInFourthQuarter");
        k.alternativeFourthDownPlay = g.b("alternativeFourthDownPlay");
        k.alternativeFourthDownYards = g.i("alternativeFourthDownYards", 1, 40);
        k.patSnapYardLine = g.i("patSnapYardLine", 1, 40);
        k.missedFieldGoalSpot = g.s("missedFieldGoalSpot", {"spot_of_kick", "line_of_scrimmage", "twenty_yard_line"});
    }
    {
        GroupReader g(j, "scoring", p);
        auto& s = r.scoring;
        s.touchdown = g.i("touchdown", 0, 20);
        s.fieldGoal = g.i("fieldGoal", 0, 20);
        s.safety = g.i("safety", 0, 20);
        s.pointAfter = g.i("pointAfter", 0, 20);
        s.twoPoint = g.i("twoPoint", 0, 20);
        s.twoPointYardLine = g.i("twoPointYardLine", 1, 20);
        s.defensiveReturnOfTry = g.b("defensiveReturnOfTry");
        s.defensiveReturnPoints = g.i("defensiveReturnPoints", 0, 20);
    }
    {
        GroupReader g(j, "downsAndField", p);
        auto& f = r.downsAndField;
        f.downs = g.i("downs", 1, 6);
        f.yardsToGain = g.i("yardsToGain", 1, 30);
        f.puntTouchbackYardLine = g.i("puntTouchbackYardLine", 1, 50);
        f.turnoverTouchbackYardLine = g.i("turnoverTouchbackYardLine", 1, 50);
        f.spotOfFoul = g.s("spotOfFoul", {"pro", "college"});
        f.hashMarkWidthFeet = g.d("hashMarkWidthFeet", 6.0, 80.0);
        f.fieldLengthYards = g.i("fieldLengthYards", 50, 120);
        f.endZoneYards = g.i("endZoneYards", 5, 20);
        f.fieldWidthYards = g.d("fieldWidthYards", 30.0, 80.0);
        if (f.hashMarkWidthFeet / 3.0 >= f.fieldWidthYards) p.add("downsAndField.hashMarkWidthFeet is wider than the field");
    }
    {
        GroupReader g(j, "catchAndPassing", p);
        auto& c = r.catchAndPassing;
        c.feetInBounds = g.i("feetInBounds", 1, 2);
        c.downByContactRequired = g.b("downByContactRequired");
        c.intentionalGroundingStrictness = g.i("intentionalGroundingStrictness", 0, 100);
        c.passInterferenceSpotFoul = g.b("passInterferenceSpotFoul");
        c.passInterferenceMaxYards = g.i("passInterferenceMaxYards", 0, 99);
        c.illegalContactYards = g.i("illegalContactYards", 0, 99);
    }
    {
        GroupReader g(j, "penalties", p);
        g.mark_all_seen();
        for (auto it = g.json().begin(); it != g.json().end(); ++it) { // nlohmann::json objects iterate sorted by key
            Problems local("penalties." + it.key());
            PenaltyRule pr;
            pr.key = it.key();
            pr.enabled = get_bool(it.value(), "enabled", local);
            pr.frequency = get_num(it.value(), "frequency", local, 1.0);
            pr.yards = get_int(it.value(), "yards", local, 0);
            pr.autoFirstDown = get_bool(it.value(), "autoFirstDown", local);
            pr.lossOfDown = get_bool(it.value(), "lossOfDown", local);
            if (pr.frequency < 0 || pr.frequency > 5) local.add("frequency must be 0–5");
            if (pr.yards < 0 || pr.yards > 99) local.add("yards must be 0–99");
            for (const auto& m : local.list()) p.add("penalties." + it.key() + ": " + m);
            r.penalties.push_back(pr);
        }
        if (r.penalties.empty()) p.add("penalties: none defined");
    }
    {
        GroupReader g(j, "playerSafety", p);
        r.playerSafety.roughingThePasserStrictness = g.i("roughingThePasserStrictness", 0, 100);
        r.playerSafety.helmetContactRule = g.b("helmetContactRule");
        r.playerSafety.targetingEjections = g.b("targetingEjections");
    }
    {
        GroupReader g(j, "replay", p);
        r.replay.coachChallengesPerGame = g.i("coachChallengesPerGame", 0, 10);
        r.replay.extraChallengeOnTwoSuccesses = g.b("extraChallengeOnTwoSuccesses");
        r.replay.boothReviewLastTwoMinutes = g.b("boothReviewLastTwoMinutes");
        r.replay.boothReviewScoringPlays = g.b("boothReviewScoringPlays");
        r.replay.boothReviewTurnovers = g.b("boothReviewTurnovers");
    }
    {
        GroupReader g(j, "roster", p);
        auto& ro = r.roster;
        ro.rosterSize = g.i("rosterSize", 11, 120);
        ro.gameDayActives = g.i("gameDayActives", 11, 120);
        ro.practiceSquadSize = g.i("practiceSquadSize", 0, 40);
        ro.practiceSquadVeterans = g.i("practiceSquadVeterans", 0, 40);
        ro.injuredReserveMinGames = g.i("injuredReserveMinGames", 0, 20);
        ro.injuredReserveReturns = g.i("injuredReserveReturns", 0, 53);
        ro.emergencyThirdQuarterback = g.b("emergencyThirdQuarterback");
        if (ro.gameDayActives > ro.rosterSize) p.add("roster.gameDayActives is larger than roster.rosterSize");
        if (ro.practiceSquadVeterans > ro.practiceSquadSize) p.add("roster.practiceSquadVeterans is larger than the practice squad");
    }
    {
        GroupReader g(j, "leagueAndCap", p);
        auto& l = r.leagueAndCap;
        l.capEnabled = g.b("capEnabled");
        l.capModel = g.s("capModel", {"full", "simple"}) == "simple" ? CapModel::Simple : CapModel::Full;
        l.offseasonOverCapWindow = g.b("offseasonOverCapWindow");
        l.capComplianceDate = g.s("capComplianceDate", {});
        l.capAmount = g.ll("capAmount", 0, 10000000000LL);
        l.capGrowthPercent = g.d("capGrowthPercent", -50, 100);
        l.capFloorPercent = g.d("capFloorPercent", 0, 100);
        l.capRollover = g.b("capRollover");
        l.rookieScale = g.b("rookieScale");
        l.franchiseTag = g.b("franchiseTag");
        l.transitionTag = g.b("transitionTag");
        l.maxContractYears = g.i("maxContractYears", 1, 15);
        l.rookieExtensionAfterYears = g.i("rookieExtensionAfterYears", 0, 10);
        l.contractCooldownWeeks = g.i("contractCooldownWeeks", 0, 104);
        l.tradeDeadlineWeek = g.i("tradeDeadlineWeek", 0, 30);
        l.waivers = g.b("waivers");
        l.preseasonGames = g.i("preseasonGames", 0, 8);
        l.seasonGames = g.i("seasonGames", 1, 30);
        l.playoffTeams = g.i("playoffTeams", 2, 40);
        l.playoffByes = g.i("playoffByes", 0, 20);
        if (l.tradeDeadlineWeek > l.seasonGames + 4) p.add("leagueAndCap.tradeDeadlineWeek is after the season ends");
    }
    {
        GroupReader g(j, "sliders", p);
        auto& s = r.sliders;
        s.injuries = g.b("injuries");
        s.injuryFrequency = g.d("injuryFrequency", 0, 5);
        s.fatigue = g.b("fatigue");
        s.fatigueRate = g.d("fatigueRate", 0, 5);
        s.weather = g.b("weather");
        s.developmentRandomness = g.d("developmentRandomness", 0, 5);
        const Json& gp = g.json().value("gameplay", Json::object());
        if (!g.json().contains("gameplay")) p.add("sliders.gameplay missing");
        for (auto it = gp.begin(); it != gp.end(); ++it) {
            SliderPair sp;
            sp.user = it.value().value("user", -1);
            sp.cpu = it.value().value("cpu", -1);
            if (sp.user < 0 || sp.user > 100 || sp.cpu < 0 || sp.cpu > 100) p.add("sliders.gameplay." + it.key() + ": user and cpu must be 0–100");
            s.gameplay[it.key()] = sp;
        }
        g.mark_all_seen();
    }
    p.throw_if_any();
    return r;
}

Rules load_rules(const DataDir& dir, const std::string& presetId, const Json& overrides)
{
    Json j = dir.load_with_extends("rules/" + presetId + ".json");
    if (!overrides.is_null()) deep_merge(j, overrides);
    return parse_rules(j, "rules preset '" + presetId + "'");
}

std::vector<std::string> rule_presets(const DataDir& dir)
{
    std::vector<std::string> out;
    for (const auto& e : std::filesystem::directory_iterator(dir.path("rules")))
        if (e.path().extension() == ".json") out.push_back(e.path().stem().string());
    std::sort(out.begin(), out.end());
    return out;
}

std::vector<std::string> rules_diff(const Rules& a, const Rules& b)
{
    std::map<std::string, std::string> fa, fb;
    flatten(a.raw, "", fa);
    flatten(b.raw, "", fb);
    std::vector<std::string> out;
    for (const auto& [k, v] : fa) {
        if (k == "id" || k == "name" || k == "description") continue;
        auto it = fb.find(k);
        const std::string w = it == fb.end() ? "(none)" : it->second;
        if (w != v) out.push_back(k + ": " + v + " -> " + w);
    }
    for (const auto& [k, v] : fb)
        if (!fa.count(k)) out.push_back(k + ": (none) -> " + v);
    return out;
}

} // namespace fmgmt
