#include "footballmgmt/sponsors.h"
#include "footballmgmt/weekly.h"
#include "footballmgmt/mentoring.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/depth.h"
#include "footballmgmt/health.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/practice.h"
#include "footballmgmt/offseason_plan.h"
#include "footballmgmt/schemes.h"

namespace fmgmt {

namespace {

const Staff* staff_on(const World& w, const std::string& team, const std::string& role)
{
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == role) return &s;
    return nullptr;
}

double srat(const World& w, const Staff* s, const char* key) { return s ? s->ratings[static_cast<std::size_t>(w.sd.rating(key))] : 10.0; }

int facility_level(const World& w, const std::string& team, const char* type)
{
    const auto t = w.teams.find(team);
    if (t == w.teams.end()) return 3;
    // #78: the old types are parts now (camp runs at the training-camp site)
    const std::string ty = type;
    const bool camp = ty == "training" && w.today >= w.year.day_of("camp") && !w.year.weekGames.empty() && w.today < w.year.weekGames.front();
    const int lv = facility_part_level(w, team, ty == "strength" ? "weight_room" : ty == "film" ? "team_rooms" : camp ? "camp_site" : "practice_field");
    // #49 B7 C10: camp at the sponsor's site - the training facility counts lower during camp
    if (ty == "training" && sponsor_camp_away(w, team)) return std::max(1, lv - w.dir.cached("business/sponsors.json").value("campLevels", 2));
    return lv;
}

double lerp(double a, double b, double t) { return a + (b - a) * std::clamp(t, 0.0, 1.0); }

// Season wear's multiplier on the physical columns (#32: x1.0 to Some wear, x0.8 heavily worn, x0.6 beaten up).
double wear_mult(const World& w, double x)
{
    const Json& pts = w.healthData.at("wear").at("physicalGrowth");
    if (x <= pts[0][0].get<double>()) return pts[0][1].get<double>();
    for (std::size_t k = 1; k < pts.size(); ++k) {
        const double x0 = pts[k - 1][0].get<double>(), x1 = pts[k][0].get<double>();
        if (x <= x1 || k + 1 == pts.size()) return lerp(pts[k - 1][1].get<double>(), pts[k][1].get<double>(), (x - x0) / std::max(1e-9, x1 - x0));
    }
    return 1.0;
}

bool in_season(const World& w) { return w.today >= w.year.day_of("camp") && w.today < w.year.day_of("season_end"); }

bool in_programme(const World& w)
{
    const Json& O = w.practiceData.at("offseason");
    int weeks = 0;
    for (const auto& x : O.at("phaseWeeks")) weeks += x.get<int>();
    const int from = w.year.start + O.value("startDays", 35);
    return w.today >= from && w.today < from + 7 * weeks;
}

} // namespace

bool development_day(const World& w) { return w.today > w.year.start && (w.today - w.year.start) % 7 == 6; }

std::array<double, kColumns> development_multipliers(const World& w, const Player& p)
{
    std::array<double, kColumns> m{1, 1, 1, 1};
    const ProgSettings& s = w.gen.prog;
    if (p.teamId.empty()) return m;
    const Staff* sc = staff_on(w, p.teamId, "Strength and conditioning coach");
    const double snc = lerp(s.sAndCLo, s.sAndCHi, ((srat(w, sc, "co_physical") + srat(w, sc, "conditioning")) / 2.0 - 1.0) / 19.0);
    const double weight = lerp(0.9, 1.15, (facility_level(w, p.teamId, "strength") - 1) / 4.0);
    const double training = lerp(0.95, 1.08, (facility_level(w, p.teamId, "training") - 1) / 4.0);
    const double film = lerp(0.95, 1.08, (facility_level(w, p.teamId, "film") - 1) / 4.0);
    double stab = s.stability[static_cast<std::size_t>(std::clamp(p.yearsWithTeam, 0, 2))];
    if (p.yearsWithTeam == 0) stab += (1.0 - stab) * std::clamp(facility_value(w, p.teamId, "settle"), -1.0, 1.0); // #78: the team hotel
    double wear = 1.0;
    if (auto it = w.files.find(p.id); it != w.files.end()) wear = wear_mult(w, it->second.wear);
    m[ColSize] = snc * weight * training * wear;
    m[ColSpeed] = snc * (1.0 + (weight - 1.0) / 2.0) * training * wear;
    m[ColTechnical] = training * stab;
    m[ColMental] = training * stab * film * mentoring_mental_mult(w, p) * (1.0 + facility_value(w, p.teamId, "growMental")); // #8 mentor; #78 VR room
    return m;
}

void development_week(World& w)
{
    const ProgSettings& S = w.gen.prog;
    const Json& ref = w.practiceData.at("development").at("reference");
    const double refArea[3] = {ref.value("physical", 24.0), ref.value("technical", 39.0), ref.value("mental", 68.0)};
    const double seasonGames = std::max(1, w.rules.leagueAndCap.seasonGames);
    const bool season = in_season(w);
    const bool programme = in_programme(w);
    for (auto& p : w.st.players) {
        if (p.status == Status::DraftProspect || p.status == Status::Retired) continue;
        PlayerFile& f = w.file(p.id);
        const std::size_t n = w.pd.ratings.size();
        WeekInputs in;
        in.practice.assign(n, 0.0);
        in.game.assign(n, 0.0);
        // this week's practice: the units practice added since last week, as a share of a reference season
        double practised = 0;
        // #133: his option's ratings (role-used), and per rating the share of this week's units that came from training
        // #128: while his offseason plan runs, its option is his focus (the shift below on the offseason's units)
        const bool planWeek = plan_active(w, f);
        const std::string& focus = training_focus_now(w, f);
        const std::vector<bool> targets = focus.empty() ? std::vector<bool>() : training_targets(w, p, focus);
        int targetN = 0;
        for (const bool b : targets) targetN += b;
        std::vector<double> trainedShare;
        if (f.practiceRatingUnits.size() == n) {
            if (f.devUnits.size() != n) f.devUnits.assign(n, 0.0);
            std::vector<double> delta(n, 0.0);
            for (std::size_t i = 0; i < n; ++i) delta[i] = std::max(0.0, f.practiceRatingUnits[i] - f.devUnits[i]);
            // individual training: a share of his practice growth moves to his option, capped (no extra growth from the shift)
            if (targetN > 0) {
                const std::vector<double> pre = delta;
                training_shift(w, delta, targets, training_eligible(w, p));
                const double extraEach = f.trainExtraPending / targetN; // block 3 splits its units evenly
                trainedShare.assign(n, 0.0);
                for (std::size_t i = 0; i < n; ++i)
                    if (targets[i] && delta[i] > 0) trainedShare[i] = std::clamp((delta[i] - std::max(0.0, pre[i] - extraEach)) / delta[i], 0.0, 1.0);
            }
            for (std::size_t i = 0; i < n; ++i) {
                in.practice[i] = delta[i] / refArea[static_cast<int>(w.pd.ratings[i].area)];
                practised += in.practice[i];
            }
            f.devUnits = f.practiceRatingUnits;
        }
        f.trainExtraPending = 0;
        practised /= static_cast<double>(n);
        // the offseason (section 8): no practice sessions, so the programme (or his own summer work) trains size,
        // speed and a little technique and film; attendance from work ethic and professionalism
        if (practised <= 1e-9 && !p.teamId.empty() && !season) {
            const double we = p.personality[static_cast<std::size_t>(w.pd.trait("work_ethic"))];
            const double att = programme ? std::max(0.0, f.offseasonAdherence > 0 ? f.offseasonAdherence : 0.6) : S.summerShare * we / 10.5;
            const RoleDef& role = w.pd.role(p.bestRole.empty() ? p.position : p.bestRole);
            std::vector<bool> used(n, false);
            for (const auto& [i, wt] : role.weights) used[static_cast<std::size_t>(i)] = true;
            for (std::size_t i = 0; i < n; ++i) {
                const int c = w.pd.ratings[i].column;
                if (c == ColOutside) continue;
                in.practice[i] = S.offseasonWeek[static_cast<std::size_t>(c)] * att * (used[i] ? 1.0 : S.unusedShare);
            }
            // #128: his plan's option takes the #133 shift of these units (nothing extra in total)
            if (planWeek && targetN > 0) training_shift(w, in.practice, targets, training_eligible(w, p));
        }
        // this week's games: snaps train the ratings of the role he filled (#26 section 5)
        double gameShare = 0;
        std::string gameRole;
        double bestRoleShare = 0;
        for (const auto& [role, sh] : f.devGame) {
            gameShare += sh;
            if (sh > bestRoleShare) { bestRoleShare = sh; gameRole = role; }
            if (!w.pd.roles.count(role)) continue;
            const RoleDef& rd = w.pd.role(role);
            double maxW = 0;
            for (const auto& [i, wt] : rd.weights) maxW = std::max(maxW, wt);
            for (const auto& [i, wt] : rd.weights) in.game[static_cast<std::size_t>(i)] += sh / seasonGames * wt / std::max(1e-9, maxW);
        }
        f.devGame.clear();
        in.practiceGrade = practised > 0 ? f.lastGrade : -1;
        in.envGrade = f.lastGrade;
        in.colMult = development_multipliers(w, p);
        in.injured = w.injured(p) && !f.playingThrough;
        in.outOfLeague = p.status == Status::FreeAgent && season;
        in.activity = std::clamp(practised * 20.0 + gameShare, 0.0, 1.0);
        // #133 Maintenance (30+) and Rehab
        if (const TrainingOption* o = focus.empty() ? nullptr : training_option(w, focus)) {
            const Json& T = w.practiceData.at("training");
            if (o->kind == "maintenance" && p.age >= o->minAge) in.declineMult = T.at("maintenance").value("decline", 0.85);
            if (o->kind == "rehab") in.recoveryMult = T.at("rehab").value("recovery", 1.25);
        }
        WeekResult res;
        std::vector<double> r0;
        if (targetN > 0 && !planWeek) { r0 = p.ratings; res.ratingPractice.assign(n, 0.0); }
        develop_weeks(w.pd, S, p, in, 1.0, &res);
        // #133: the week on his option's ratings (mean points a rating) and the part from training
        if (targetN > 0 && !planWeek) {
            double gain = 0, fromTraining = 0;
            for (std::size_t i = 0; i < n; ++i) {
                if (!targets[i]) continue;
                gain += p.ratings[i] - r0[i];
                if (!trainedShare.empty()) fromTraining += res.ratingPractice[i] * trainedShare[i];
            }
            f.trainSeasonGain += gain / targetN;
            f.trainMonthGain += gain / targetN;
            f.trainFromTraining += fromTraining / targetN;
        }
        // sources of growth and decline this season (#30 shows them by sign only)
        auto& src = f.devSources;
        src["natural"] += res.natural;
        src["practice"] += res.practice;
        src["games"] += res.game;
        src["study"] += res.soft;
        src["recovery"] += res.recovered;
        src["age"] -= res.decline + res.cliff;
        if (!p.teamId.empty()) {
            auto& parts = w.devParts[p.id];
            parts[0] += res.natural + res.recovered; parts[1] += res.practice + res.game; parts[2] += res.soft; parts[3] += res.decline; parts[4] += res.cliff;
        }
        // position proficiency (#26 section 4)
        double practiceValue = 0;
        if (practised > 0 && !p.teamId.empty()) {
            static const double groupValue[3] = {1.0, 0.64, 0.57};
            double part = 0;
            for (const auto& x : f.lastParticipation) part += x == "Full" ? 1.0 : x == "Limited" ? 0.5 : 0.0;
            practiceValue = groupValue[std::clamp(practice_group(w, p.teamId, p.id), 0, 2)] * part / 3.0;
        }
        proficiency_week(w.pd, w.dev, p, gameRole, gameShare, practiceValue);
        refresh(w.pd, p);
    }
    const auto playbook = training_playbook_before(w); // #133 Learn the playbook
    scheme_knowledge_week(w); // #3: players and coaches learn the schemes their side runs
    training_playbook_after(w, playbook);
    training_month(w); // #133: the monthly progress line; the AI's rehab on and off
    offseason_plans_week(w); // #128: each running offseason plan's week of work
}

void clutch_season_end(World& w)
{
    const Json& C = w.gen.prog.classes.value("clutch", Json::object());
    const double need = C.value("bigGamesPerSeason", 3.0);
    for (auto& p : w.st.players) {
        auto it = w.files.find(p.id);
        if (it == w.files.end()) continue;
        PlayerFile& f = it->second;
        if (f.bigSnaps >= need) ++f.bigSeasons;
        f.bigSnaps = 0;
        if (f.bigSeasons >= 2 && f.clutchGained < C.value("careerMax", 3)) {
            f.bigSeasons -= 2;
            int& v = p.hidden[static_cast<std::size_t>(w.pd.hidden_index("clutch"))];
            if (v < 20) {
                ++v;
                ++f.clutchGained;
            }
        }
    }
}

void coach_personality_season(World& w)
{
    const Json& D = w.sd.personalityDrift;
    if (D.empty()) return;
    const std::size_t nt = w.pd.traits.size();
    // who each coach looks up to: the head coach; a position coach also to his side's coordinator
    auto above = [&](const Staff& s) -> const Staff* {
        auto find = [&](const char* role) -> const Staff* {
            for (const auto& x : w.st.staff)
                if (x.teamId == s.teamId && x.role == role && &x != &s) return &x;
            return nullptr;
        };
        if (s.role == "Head coach" || s.teamId.empty()) return nullptr;
        if (s.role == "Position coach") {
            int k = 0, mine = -1;
            for (const auto& x : w.st.staff)
                if (x.teamId == s.teamId && x.role == "Position coach") { if (&x == &s) mine = k; ++k; }
            if (const Staff* c = find(mine == 1 ? "Defensive coordinator" : "Offensive coordinator")) return c;
        }
        return find("Head coach");
    };
    const double toward = D.value("towardAbove", 0.25), cap = D.value("cap", 0.5);
    const int young = D.value("youngUntil", 40), fade = D.value("fadeTo", 60);
    const Json WA = D.value("withAge", Json::object());
    std::vector<std::vector<double>> delta(w.st.staff.size(), std::vector<double>(nt, 0.0));
    for (std::size_t k = 0; k < w.st.staff.size(); ++k) {
        const Staff& s = w.st.staff[k];
        if (s.personality.size() != nt) continue;
        if (const Staff* a = above(s); a && a->personality.size() == nt && a->age > s.age) { // never toward juniors
            const double coach = s.personality[static_cast<std::size_t>(w.pd.trait("coachability"))] / 20.0;
            const double youth = std::clamp(static_cast<double>(fade - s.age) / std::max(1, fade - young), 0.0, 1.0);
            for (std::size_t i = 0; i < nt; ++i) delta[k][i] += std::clamp((a->personality[i] - s.personality[i]) * toward * coach * youth, -cap, cap);
        }
        if (s.age >= WA.value("from", 55))
            for (auto it = WA.at("perYear").begin(); it != WA.at("perYear").end(); ++it) delta[k][static_cast<std::size_t>(w.pd.trait(it.key()))] += it.value().get<double>();
    }
    for (std::size_t k = 0; k < w.st.staff.size(); ++k) {
        Staff& s = w.st.staff[k];
        if (s.personality.size() != nt) continue;
        if (s.personalityCarry.size() != nt) s.personalityCarry.assign(nt, 0.0);
        for (std::size_t i = 0; i < nt; ++i) {
            double& c = s.personalityCarry[i];
            c += std::clamp(delta[k][i], -cap, cap);
            const int whole = c >= 1.0 ? static_cast<int>(std::floor(c)) : c <= -1.0 ? -static_cast<int>(std::floor(-c)) : 0;
            if (whole != 0) {
                c -= whole;
                s.personality[i] = clampi(s.personality[i] + whole, 1, 20);
            }
        }
    }
}
} // namespace fmgmt
