// #107 Team discipline (discipline.h; data locker/discipline.json; rulebook section 68).

#include "footballmgmt/discipline.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <set>

#include "footballmgmt/health.h"
#include "footballmgmt/league_office.h"
#include "footballmgmt/locker.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/relations.h"
#include "footballmgmt/room.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/tendencies.h"

namespace fmgmt {

namespace {

const Json& D(const World& w) { return discipline_data(w); }

double trait_of(const World& w, const Player& p, const char* k)
{
    const int i = w.pd.trait(k);
    return i >= 0 && static_cast<std::size_t>(i) < p.personality.size() ? p.personality[static_cast<std::size_t>(i)] : 10.0;
}

const Json* row_def(const World& w, const std::string& kind)
{
    for (const auto& r : D(w).at("infractions"))
        if (r.at("id").get<std::string>() == kind) return &r;
    return nullptr;
}

CodeCell cell_of(const Json& j) { return CodeCell{j.at(0).get<Money>(), j.at(1).get<int>(), j.at(2).get<int>()}; }

// quarters of 4 or more are whole games
CodeCell normal(CodeCell c)
{
    c.games += c.quarters / 4;
    c.quarters %= 4;
    return c;
}

// severity: fine / fineUnit + quarters (a game is 4)
double sev(const World& w, const CodeCell& c)
{
    return static_cast<double>(c.fine) / D(w).at("strictness").value("fineUnit", 10000.0) + c.quarters + 4.0 * c.games;
}

int units(const CodeCell& c) { return c.quarters + 4 * c.games; }

// the benching ladder's steps, and the step a cell sits on (the highest step it reaches)
std::vector<CodeCell> steps(const World& w)
{
    std::vector<CodeCell> out;
    for (const auto& s : D(w).at("ladder").at("steps")) out.push_back(CodeCell{0, s.at(0).get<int>(), s.at(1).get<int>()});
    return out;
}

int step_of(const World& w, const CodeCell& c)
{
    const auto st = steps(w);
    int at = 0;
    for (std::size_t i = 0; i < st.size(); ++i)
        if (units(st[i]) <= units(c)) at = static_cast<int>(i);
    return at;
}

CodeCell with_step(const World& w, CodeCell c, int step)
{
    const auto st = steps(w);
    step = std::clamp(step, 0, static_cast<int>(st.size()) - 1);
    c.quarters = st[static_cast<std::size_t>(step)].quarters;
    c.games = st[static_cast<std::size_t>(step)].games;
    return c;
}

Money round_fine(const World& w, double f)
{
    const double r = D(w).at("staff").value("round", 1000.0);
    return std::clamp(static_cast<Money>(std::llround(f / r) * static_cast<long long>(r)), Money(0), static_cast<Money>(D(w).value("maxFine", 100000.0)));
}

std::string money(Money m)
{
    std::string s = std::to_string(m < 0 ? -m : m), out;
    for (std::size_t i = 0; i < s.size(); ++i) {
        if (i > 0 && (s.size() - i) % 3 == 0) out += ',';
        out += s[i];
    }
    return "$" + out;
}

std::string nth(int n) { return n == 1 ? "1st" : n == 2 ? "2nd" : n == 3 ? "3rd" : std::to_string(n) + "th"; }

int head_coach_style(const World& w, const std::string& team)
{
    int s = coach_tendency(w, team_coach(w, team, "Head coach"), "coaching_style");
    if (trait_add(w, team, "discipline") > 0) s = std::max(s, D(w).at("staff").value("strictFrom", 16)); // the Taskmaster trait
    return s;
}

int tier_rank(const std::string& t) { return t == "leader" ? 3 : t == "voice" ? 2 : t == "core" ? 1 : 0; }

double standards_avg(const World& w, const Player& p)
{
    return (trait_of(w, p, "professionalism") + trait_of(w, p, "work_ethic") + trait_of(w, p, "competitiveness")) / 3.0;
}

// the code's pull on one player (point 5): + likes it, - chafes; before the starter and resilience factors
double code_pull(const World& w, const Player& p, double level)
{
    const double dev = std::clamp(level - 1.0, -1.0, 1.0);
    const double standards = (standards_avg(w, p) - 10.0) / 10.0;
    const double leash = ((trait_of(w, p, "ego") + 20.0 - trait_of(w, p, "coachability")) / 2.0 - 10.0) / 10.0;
    return dev * (standards - leash);
}

TeamCode& code_for(World& w, const std::string& team)
{
    TeamCode& c = w.discipline.codes[team];
    if (c.season != w.year.season || c.rows.empty()) {
        const bool keepYours = c.author == "you" && !c.rows.empty(); // your code carries over as next year's draft
        TeamCode fresh = keepYours ? c : staff_code(w, team);
        fresh.season = w.year.season;
        fresh.announced = false;
        for (const auto& [k, r] : usual_code(w).rows)
            if (!fresh.rows.count(k)) fresh.rows[k] = r; // a new infraction in the data
        c = fresh;
    }
    return c;
}

bool on_team_now(const World& w, const std::string& team, const std::string& id)
{
    const Player* p = w.player(id);
    return p && p->teamId == team;
}

// #5 / #87: a decision's reactions (point 4) and the double standard (4a)
void react(World& w, DisciplineCase& c)
{
    Player* p = w.player(c.playerId);
    if (!p) return;
    const Json& E = D(w).at("effects");
    const TeamCode& code = code_for(w, c.team);
    const std::string label = infraction_label(w, c.kind);
    const std::string word = code_strictness_word(w, code, c.team);
    const bool strictCode = word == "Strict" || word == "Iron-fisted";
    const double ego = trait_of(w, *p, "ego"), prof = trait_of(w, *p, "professionalism");
    const bool highEgo = ego >= E.value("egoFrom", 14.0);
    const bool fair = c.decided == c.code;
    const double fairPro = fair && prof >= E.value("professionalFrom", 14.0) ? E.value("fairProfessional", 0.5) : 1.0;
    const double sting = strictCode && highEgo ? E.value("egoSting", 1.5) : 1.0;
    const bool here = on_team_now(w, c.team, c.playerId);
    // the player: a fine is a mood reason as before; a benching a bigger one
    if (c.decided.fine > 0) add_mood_reason(w, c.playerId, "fined", label, sting * fairPro);
    if (units(c.decided) > 0)
        add_mood_reason(w, c.playerId, "team_benched", label,
                        sting * fairPro * (c.starter ? E.value("benchStarter", 1.5) : 1.0) * (highEgo ? E.value("benchEgo", 1.5) : 1.0));
    const double rel = sev(w, c.decided) - sev(w, c.code);
    const std::string dm = decision_maker(w, c.team);
    const std::string yr = ", " + std::to_string(w.year.season);
    if (rel < -1e-9) tie_reason(w, c.playerId, dm, "discipline_easy", E.value("tieDown", 3.0), "Went easy on him (" + label + ")" + yr, {}, 1.0);
    if (rel > 1e-9) tie_reason(w, c.playerId, dm, "discipline_hard", E.value("tieUp", -3.0), "Harder on him than the code (" + label + ")" + yr, {}, 1.0);
    // the room
    if (!here) return;
    if (std::abs(rel) <= 1e-9 || (rel > 0 && c.offence > 1)) buy_in_event(w, c.team, E.value("stickBuyIn", 0.15), "Held to the code");
    if (rel > 1e-9 && c.offence == 1) buy_in_event(w, c.team, E.value("harshFirstBuyIn", -0.3), "Harsh on a first offence");
    if (rel >= -1e-9 && units(c.decided) > 0 && (c.tier == "leader" || c.tier == "voice"))
        buy_in_event(w, c.team, E.value("starHeldBuyIn", 0.6), "The code applies to everyone");
    if (rel < -1e-9) { // going easier than the code upsets the professional players
        const double from = E.value("standardsFrom", 13.0), span = E.value("standardsSpan", 4.0);
        for (Player* q : w.on_team(c.team, Status::Roster)) {
            if (q->id == c.playerId) continue;
            const double avg = standards_avg(w, *q);
            if (avg < from) continue;
            double s = (avg - from + 1.0) / span;
            if (c.starter) s *= E.value("standardsStarter", 1.5);
            if (c.offence > 1) s *= E.value("standardsRepeat", 1.5);
            if (trait_of(w, *q, "ego") >= E.value("egoFrom", 14.0)) s *= E.value("egoShrug", 0.3);
            if (c.reasonFits) s *= D(w).value("fitShrink", 0.4);
            add_mood_reason(w, q->id, "standards", p->name() + " got off lightly (" + label + ")", s);
        }
    }
    // 4a the double standard: against the team's earlier cases of this infraction at this offence number
    const Json& S = D(w).at("doubleStandard");
    const double tol = S.value("tolerance", 0.5);
    const DisciplineCase* worst = nullptr;
    double worstSize = 0;
    std::string kind;
    for (const auto& e : w.discipline.cases) {
        if (e.id == c.id || e.open || e.team != c.team || e.kind != c.kind || e.offence != c.offence || e.season < c.season - 1 || e.by.empty()) continue;
        const double relE = sev(w, e.decided) - sev(w, e.code);
        const int rc = tier_rank(c.tier), re = tier_rank(e.tier);
        std::string k;
        double gap = 0;
        if (rc > re && rel < relE - tol && !c.reasonFits) { k = "favouritism"; gap = relE - rel; }   // softer on the higher-standing one
        if (rc < re && rel > relE + tol && !e.reasonFits) { k = "scapegoating"; gap = rel - relE; } // harsher on the lower-standing one
        if (k.empty()) continue;
        const double size = gap * (1.0 + S.value("standingStep", 0.5) * (std::abs(rc - re) - 1));
        if (size > worstSize) { worstSize = size; worst = &e; kind = k; }
    }
    if (!worst) return;
    c.doubleStandard = kind;
    w.discipline.soak.doubleStandards++;
    const std::string harsher = kind == "favouritism" ? worst->playerId : c.playerId;
    const std::string favoured = kind == "favouritism" ? c.playerId : worst->playerId;
    const Player* h = w.player(harsher);
    const Player* fv = w.player(favoured);
    const std::string why = "A double standard: " + (fv ? fv->name() : std::string("another player")) + " and " + (h ? h->name() : std::string("another player")) + " (" + label + ")";
    int pattern = 0;
    for (const auto& e : w.discipline.cases)
        if (e.team == c.team && !e.doubleStandard.empty() && e.season >= c.season - 1) ++pattern;
    const bool isPattern = pattern >= S.value("patternFrom", 3);
    // the player who got the harsher deal most; his group and his standing; professional players across the room
    if (h && h->teamId == c.team) {
        add_mood_reason(w, harsher, "double_standard", why, S.value("harshMood", 1.0) * worstSize);
        tie_reason(w, harsher, dm, "double_standard", S.value("harshWary", -15.0), why + yr, {}, 1.0);
        if (!favoured.empty()) tie_reason(w, harsher, favoured, "double_standard", S.value("harshFavoured", -5.0), why + yr, {}, 1.0);
    }
    const int hGroup = h && h->teamId == c.team ? group_of(w, c.team, harsher) : -1;
    const std::string hTier = h && h->teamId == c.team ? tier_of(w, c.team, harsher) : "";
    for (Player* q : w.on_team(c.team, Status::Roster)) {
        if (q->id == harsher || q->id == favoured) continue;
        if ((hGroup >= 0 && group_of(w, c.team, q->id) == hGroup) || (!hTier.empty() && tier_of(w, c.team, q->id) == hTier))
            add_mood_reason(w, q->id, "double_standard", "Rules are for the backups here", S.value("groupMood", 0.5) * worstSize);
        else if (standards_avg(w, *q) >= E.value("standardsFrom", 13.0))
            add_mood_reason(w, q->id, "standards", why, S.value("professionalMood", 0.5) * worstSize);
        // a buy-in cost that fades over about a season; a pattern is remembered longer
        tie_reason(w, q->id, dm, "double_standard_room", 2.0 * S.value("buyIn", -0.4) * worstSize * (isPattern ? S.value("patternMult", 1.5) : 1.0), why + yr, {},
                   isPattern ? S.value("patternSeasons", 2.0) : S.value("fadeSeasons", 1.0));
    }
    // a pattern: the locker voices say it out loud
    if (isPattern) {
        const Player* voice = nullptr;
        for (const Player* q : w.on_team(c.team, Status::Roster)) {
            const std::string t = tier_of(w, c.team, q->id);
            if ((t == "leader" || t == "voice") && q->id != favoured && (!voice || tier_rank(t) > tier_rank(tier_of(w, c.team, voice->id)))) voice = q;
        }
        if (voice) w.log_tx(c.team, "locker_voice", voice->id, "\"Rules are for the backups here\" (the room sees a double standard in discipline)");
    }
}

} // namespace

// ------------------------------------------------------------------ data

const Json& discipline_data(const World& w) { return w.dir.cached("locker/discipline.json"); }

std::vector<std::string> infraction_ids(const World& w)
{
    std::vector<std::string> out;
    for (const auto& r : D(w).at("infractions")) out.push_back(r.at("id").get<std::string>());
    return out;
}

std::string infraction_label(const World& w, const std::string& kind)
{
    const Json* r = row_def(w, kind);
    return r ? r->value("label", kind) : kind;
}

std::string code_cell_text(const CodeCell& c)
{
    std::string s = c.fine > 0 ? money(c.fine) : std::string("no fine");
    if (c.quarters > 0) s += " and " + std::to_string(c.quarters) + (c.quarters == 1 ? " quarter" : " quarters");
    if (c.games > 0) s += " and " + std::to_string(c.games) + (c.games == 1 ? " game" : " games");
    return s;
}

// ------------------------------------------------------------------ the code

TeamCode usual_code(const World& w)
{
    TeamCode c;
    for (const auto& r : D(w).at("infractions")) {
        CodeRow row;
        for (std::size_t i = 0; i < 3; ++i) row.cells[i] = normal(cell_of(r.at("usual").at(i)));
        c.rows[r.at("id").get<std::string>()] = row;
    }
    return c;
}

TeamCode staff_code(const World& w, const std::string& team)
{
    const Json& S = D(w).at("staff");
    const int style = head_coach_style(w, team);
    const double mult = 1.0 + S.value("finePerPoint", 0.05) * (style - 10.5);
    const int shift = style >= S.value("strictFrom", 16) ? 1 : style <= S.value("softTo", 5) ? -1 : 0;
    TeamCode c = usual_code(w);
    c.author = "head_coach";
    for (auto& [k, row] : c.rows) {
        const Json* def = row_def(w, k);
        const bool perDay = def && def->value("perDay", false);
        for (auto& cell : row.cells) {
            cell.fine = round_fine(w, static_cast<double>(cell.fine) * mult);
            if (shift != 0 && units(cell) > 0 && !perDay) cell = with_step(w, cell, step_of(w, cell) + shift);
        }
    }
    return c;
}

const TeamCode& team_code(World& w, const std::string& team) { return code_for(w, team); }

double code_level(const World& w, const TeamCode& c, const std::string& team)
{
    const TeamCode u = usual_code(w);
    double mine = 0, usual = 0;
    for (const auto& [k, row] : u.rows) {
        const auto it = c.rows.find(k);
        for (std::size_t i = 0; i < 3; ++i) {
            usual += sev(w, row.cells[i]);
            mine += sev(w, it == c.rows.end() ? row.cells[i] : it->second.cells[i]);
        }
    }
    // the social media line is #56's (one line for the team, posts.h); no team: Careful
    const double social = D(w).at("strictness").at("social").value(team.empty() ? std::string("careful") : social_line(w, team), 1.0);
    return usual > 0 ? mine / usual * social : 1.0;
}

std::string code_strictness_word(const World& w, const TeamCode& c, const std::string& team)
{
    const double l = code_level(w, c, team);
    for (const auto& b : D(w).at("strictness").at("words"))
        if (l < b.at(0).get<double>()) return b.at(1).get<std::string>();
    return "Iron-fisted";
}

std::string code_room_read(const World& w, const std::string& team, const TeamCode& c)
{
    const Json& R = D(w).at("codeReason");
    const double level = code_level(w, c, team);
    int chafe = 0, capLike = 0, capDislike = 0;
    const auto& caps = w.teams.at(team).locker.captains;
    for (const Player* p : w.on_team(team, Status::Roster)) {
        const double v = code_pull(w, *p, level);
        if (v < R.value("chafeBelow", -0.15)) ++chafe;
        if (std::find(caps.begin(), caps.end(), p->id) != caps.end()) {
            if (v > R.value("likeAbove", 0.15)) ++capLike;
            else if (v < R.value("chafeBelow", -0.15)) ++capDislike;
        }
    }
    std::string s = capLike > capDislike ? "your captains will like it" : capDislike > capLike ? "your captains won't like it" : "your captains can live with it";
    s += chafe == 0 ? "; nobody will chafe" : "; " + std::to_string(chafe) + (chafe == 1 ? " player will chafe" : " players will chafe");
    return s;
}

CodeCell code_line(const World& w, const TeamCode& c, const std::string& kind, int offence)
{
    const auto it = c.rows.find(kind);
    if (it == c.rows.end()) {
        const TeamCode u = usual_code(w);
        const auto jt = u.rows.find(kind);
        return jt == u.rows.end() ? CodeCell{} : jt->second.cells[static_cast<std::size_t>(std::clamp(offence, 1, 3) - 1)];
    }
    return it->second.cells[static_cast<std::size_t>(std::clamp(offence, 1, 3) - 1)];
}

namespace {
std::string check_cell(const World& w, const CodeCell& c)
{
    if (c.fine < 0 || c.fine > static_cast<Money>(D(w).value("maxFine", 100000.0))) return "a fine from $0 to " + money(static_cast<Money>(D(w).value("maxFine", 100000.0)));
    if (c.quarters < 0 || c.games < 0) return "a benching can't be negative";
    if (normal(c).games > D(w).value("maxGames", 4)) return "a benching of at most " + std::to_string(D(w).value("maxGames", 4)) + " games";
    return "";
}
std::string editable(World& w, const std::string& team)
{
    if (!w.teams.count(team)) return "unknown team";
    if (code_for(w, team).announced) return "the code was announced at camp: it stays fixed for the season";
    return "";
}
} // namespace

std::string code_set_cell(World& w, const std::string& team, const std::string& kind, int offence, const CodeCell& cell)
{
    if (std::string e = editable(w, team); !e.empty()) return e;
    if (!row_def(w, kind)) return "no infraction " + kind;
    if (offence < 1 || offence > 3) return "offence 1, 2 or 3 (3rd and later)";
    if (std::string e = check_cell(w, cell); !e.empty()) return e;
    TeamCode& c = code_for(w, team);
    c.rows[kind].cells[static_cast<std::size_t>(offence - 1)] = normal(cell);
    c.author = "you";
    return "";
}

std::string code_fill_ladder(World& w, const std::string& team, const std::string& kind)
{
    if (std::string e = editable(w, team); !e.empty()) return e;
    const Json* def = row_def(w, kind);
    if (!def) return "no infraction " + kind;
    TeamCode& c = code_for(w, team);
    CodeRow& row = c.rows[kind];
    const Json& F = D(w).at("ladder").at("fine");
    const bool perDay = def->value("perDay", false);
    for (std::size_t i = 1; i < 3; ++i) {
        if (perDay) { row.cells[i] = row.cells[0]; continue; } // a per-day fine doesn't climb
        // about x2, then x3; the benching a step longer than the column before
        CodeCell n = with_step(w, row.cells[0], step_of(w, row.cells[i - 1]) + 1);
        n.fine = round_fine(w, static_cast<double>(row.cells[0].fine) * F.at(i).get<double>());
        row.cells[i] = n;
    }
    c.author = "you";
    return "";
}

std::string code_to_head_coach(World& w, const std::string& team)
{
    if (std::string e = editable(w, team); !e.empty()) return e;
    TeamCode c = staff_code(w, team);
    c.season = w.year.season;
    w.discipline.codes[team] = c;
    return "";
}

// ------------------------------------------------------------------ the year

void discipline_new_league_year(World& w)
{
    DisciplineState& s = w.discipline;
    s.counts.clear();
    s.benchGames.clear(); // a benching left at the season's end isn't carried over
    s.benchQuarters.clear();
    s.cases.erase(std::remove_if(s.cases.begin(), s.cases.end(), [&](const DisciplineCase& c) { return c.season < w.year.season - 1 && !c.open; }), s.cases.end());
    for (const auto& t : w.L.teams) code_for(w, t.id); // drafted: the head coach's (or yours, carried over)
}

void discipline_camp(World& w)
{
    const Json& R = D(w).at("codeReason");
    for (const auto& t : w.L.teams) {
        TeamCode& c = code_for(w, t.id);
        c.announced = true;
        // the staff pop-up (Rob 2026-12-12): yours unless handed over; left alone, the code is announced as it stands, as yours
        if (c.author == "head_coach" && staff_hold(w, t.id, "code")) c.author = "you";
        const double level = code_level(w, c, t.id);
        const std::string word = code_strictness_word(w, c, t.id);
        if (t.id == w.userTeam) w.log_tx(t.id, "code_announced", "", "the code of conduct is announced: " + word);
        const auto& starters = w.teams.at(t.id).locker.lastStarters;
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            double v = code_pull(w, *p, level);
            if (std::abs(v) < 1e-9) continue;
            if (starters.count(p->id)) v *= R.value("starter", 1.5);
            v *= std::max(0.2, 1.0 - R.value("resiliencePer", 0.03) * (trait_of(w, *p, "resilience") - 10.0));
            add_mood_reason(w, p->id, "team_code", "A " + word + " code", v);
        }
        w.discipline.buyInAtCamp[t.id] = team_buy_in(w, t.id);
        // the conditioning test: whoever reported out of shape pays every day until he passes (health.json outOfShape)
        const Json& days = D(w).at("conditioningDays");
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            const std::string& o = w.files.at(p->id).outOfShape;
            if (o.empty()) continue;
            const int n = days.value(o, 3);
            discipline_infraction(w, t.id, p->id, "conditioning", "failed the conditioning test (" + std::to_string(n) + " days to pass)", n);
        }
    }
}

void discipline_season_end(World& w)
{
    DisciplineSoak& k = w.discipline.soak;
    const int from = D(w).at("doubleStandard").value("patternFrom", 3);
    for (const auto& t : w.L.teams) {
        ++k.teamSeasons;
        const auto cs = team_cases(w, t.id, w.year.season);
        if (cs.empty() || !w.discipline.buyInAtCamp.count(t.id)) continue;
        bool follower = true;
        int ds = 0;
        for (const DisciplineCase* c : cs) {
            follower = follower && !c->open && c->decided == c->code;
            if (!c->doubleStandard.empty()) ++ds;
        }
        const double delta = team_buy_in(w, t.id) - w.discipline.buyInAtCamp.at(t.id);
        if (follower) { ++k.followerSeasons; k.followerBuyIn += delta; }
        if (ds >= from) { ++k.patternSeasons; k.patternBuyIn += delta; }
    }
}

// ------------------------------------------------------------------ infractions

void discipline_week(World& w, const std::string& team)
{
    const TeamCode& code = code_for(w, team);
    const double level = code_level(w, code, team);
    const Json& De = D(w).at("deterrence");
    Rng r = w.rng("conduct/" + team);
    // a road trip: the team's latest game this week was away
    bool road = false;
    for (const auto& g : w.season.results)
        if (g.week == w.current_week() && (g.home == team || g.away == team)) road = g.away == team;
    for (Player* p : w.on_team(team, Status::Roster)) {
        // #83: the professionalism curve (a 20 never, a 1 often), base rate from office.json; the code shifts it (deterrence)
        const double prof = trait_of(w, *p, "professionalism");
        const double deter = std::clamp(1.0 - De.value("per", 0.3) * (level - 1.0) * (20.0 - prof) / 19.0, De.value("min", 0.6), De.value("max", 1.4));
        if (!r.chance(w.dir.cached("league/office.json").at("rates").value("teamConduct", 0.0015) * office_prof_mult(w, *p) * deter)) continue;
        std::vector<std::string> kinds;
        std::vector<double> wts;
        const bool hurt = w.injured(*p) || w.files.at(p->id).injuryGames > 0;
        for (const auto& d : D(w).at("infractions")) {
            const double wt = d.value("weight", 0.0);
            if (wt <= 0 || d.value("camp", false)) continue;
            if (d.value("hurtOnly", false) && !hurt) continue;
            if (d.value("roadOnly", false) && !road) continue;
            if (d.value("lockedOnly", false)) continue; // a post against the team: #56's posts open it (posts.cpp infraction)
            kinds.push_back(d.at("id").get<std::string>());
            wts.push_back(wt);
        }
        if (kinds.empty()) continue;
        discipline_infraction(w, team, p->id, kinds[static_cast<std::size_t>(r.weighted(wts))]);
    }
}

int discipline_infraction(World& w, const std::string& team, const std::string& playerId, const std::string& kind, const std::string& detail, int days)
{
    Player* p = w.player(playerId);
    const Json* def = row_def(w, kind);
    if (!p || !def || !w.teams.count(team)) return -1;
    DisciplineState& s = w.discipline;
    const TeamCode& code = code_for(w, team);
    DisciplineCase c;
    c.id = s.nextCase++;
    c.day = w.today;
    c.season = w.year.season;
    c.team = team;
    c.playerId = playerId;
    c.kind = kind;
    c.detail = detail;
    c.offence = ++s.counts[playerId][kind];
    c.days = days;
    c.code = code_line(w, code, kind, c.offence);
    if (def->value("perDay", false)) c.code.fine = round_fine(w, static_cast<double>(c.code.fine) * std::max(1, days));
    c.tier = tier_of(w, team, playerId);
    c.starter = w.teams.at(team).locker.lastStarters.count(playerId) > 0;
    {
        Rng r = w.rng("discipline-family/" + playerId + "/" + kind + "/" + std::to_string(c.offence));
        c.familyMatter = r.chance(D(w).value("familyChance", 0.1));
    }
    std::string hcReason;
    c.advice = head_coach_call(w, c, &hcReason);
    s.soak.infractions++;
    if (trait_of(w, *p, "professionalism") <= D(w).at("soak").value("lowProfTo", 8)) s.soak.lowProf++;
    // Rob 2026-12-12: a team discipline case is not an incident (only league incidents count against the owner's
    // Culture, the media and the clean-record goals)
    s.cases.push_back(c);
    const std::string gate = w.disciplineGate ? w.disciplineGate(w, s.cases.back()) : std::string();
    if (gate == "hold") {
        if (DisciplineCase* held = find_case(w, c.id)) held->open = true;
        return c.id;
    }
    if (gate == "code") decide_case(w, c.id, c.code, "", "code");
    else decide_case(w, c.id, c.advice, hcReason, "head_coach");
    return c.id;
}

DisciplineCase* find_case(World& w, int id)
{
    for (auto& c : w.discipline.cases)
        if (c.id == id) return &c;
    return nullptr;
}

const DisciplineCase* find_case(const World& w, int id)
{
    for (const auto& c : w.discipline.cases)
        if (c.id == id) return &c;
    return nullptr;
}

bool reason_fits(const World& w, const DisciplineCase& c, const std::string& reason)
{
    if (reason.empty()) return false;
    std::string fits;
    for (const auto& r : D(w).at("reasons"))
        if (r.at("id").get<std::string>() == reason) fits = r.value("fits", "never");
    if (fits == "family") return c.familyMatter;
    if (fits == "repeat") {
        if (c.offence > 1) return true;
        const auto it = w.discipline.history.find(c.playerId);
        return it != w.discipline.history.end() && !it->second.empty();
    }
    if (fits == "first_in_years") {
        if (c.offence > 1) return false;
        const auto it = w.discipline.history.find(c.playerId);
        if (it != w.discipline.history.end())
            for (const auto& m : it->second)
                if (m.season >= c.season - 2) return false;
        for (const auto& [k, n] : w.discipline.counts.count(c.playerId) ? w.discipline.counts.at(c.playerId) : std::map<std::string, int>{})
            if (k != c.kind && n > 0) return false;
        return true;
    }
    return false;
}

CodeCell head_coach_call(const World& w, const DisciplineCase& c, std::string* reason)
{
    const Json& H = D(w).at("headCoach");
    const Json& S = D(w).at("staff");
    const int style = head_coach_style(w, c.team);
    const Staff* hc = team_coach(w, c.team, "Head coach");
    const bool favourite = style <= H.value("easyTo", 8) &&
                           (c.tier == "leader" || c.tier == "voice" || (hc && tie_score(w, hc->id, c.playerId) >= H.value("favouriteTie", 15.0)));
    Rng r = w.rng("discipline-hc/" + c.playerId + "/" + c.kind + "/" + std::to_string(c.offence));
    if (reason) reason->clear();
    if (r.chance(H.value("stick", 0.75) - (favourite ? H.value("favourite", 0.3) : 0.0))) return c.code;
    const bool down = style <= S.value("softTo", 5) || favourite ? true : style >= S.value("strictFrom", 16) ? false : r.chance(0.5);
    const Json* def = row_def(w, c.kind);
    const bool perDay = def && def->value("perDay", false);
    CodeCell out = c.code;
    out.fine = round_fine(w, static_cast<double>(c.code.fine) * (down ? H.value("down", 0.5) : H.value("up", 1.5)));
    if (!perDay && units(c.code) > 0) out = with_step(w, out, step_of(w, c.code) + (down ? -1 : 1)); // a benching a step shorter or longer
    if (reason) {
        if (down) *reason = reason_fits(w, c, "first_in_years") ? "first_in_years" : c.familyMatter ? "family" : "none";
        else *reason = reason_fits(w, c, "done_before") ? "done_before" : "none";
    }
    return out;
}

std::string decide_case(World& w, int caseId, const CodeCell& decidedIn, const std::string& reason, const std::string& by)
{
    DisciplineCase* cp = find_case(w, caseId);
    if (!cp) return "no such case";
    if (!cp->by.empty()) return "already decided";
    if (std::string e = check_cell(w, decidedIn); !e.empty()) return e;
    if (!reason.empty()) {
        bool known = false;
        for (const auto& r : D(w).at("reasons")) known = known || r.at("id").get<std::string>() == reason;
        if (!known) return "pick a reason from the list";
    }
    DisciplineCase& c = *cp;
    c.decided = normal(decidedIn);
    c.reason = reason;
    c.reasonFits = reason_fits(w, c, reason);
    c.by = by;
    c.open = false;
    DisciplineState& s = w.discipline;
    const std::string label = infraction_label(w, c.kind);
    const std::string nthText = c.offence > 1 ? " (" + nth(c.offence) + " this season)" : "";
    // a Locked-down post's fine keeps #56's "social_media" tag: internal, never itself a complaint post (posts.cpp)
    const std::string tag = c.kind == "social_post" ? "social_media: " : "";
    if (c.decided.fine > 0) w.log_tx(c.team, "conduct_fine", c.playerId, tag + label + ": fined " + money(c.decided.fine) + nthText);
    if (units(c.decided) > 0) {
        const bool here = on_team_now(w, c.team, c.playerId);
        if (here) {
            if (c.decided.games > 0) s.benchGames[c.playerId] += c.decided.games;
            if (c.decided.quarters > 0) s.benchQuarters[c.playerId] += c.decided.quarters; // recorded; not served (sim hook)
        }
        // benchings are public: he doesn't play (#107 Media and fans; the news feed)
        std::string len = c.decided.games > 0 ? std::to_string(c.decided.games) + (c.decided.games == 1 ? " game" : " games") : "";
        if (c.decided.quarters > 0) len += (len.empty() ? "" : " and ") + std::to_string(c.decided.quarters) + (c.decided.quarters == 1 ? " quarter" : " quarters");
        w.log_tx(c.team, "discipline_bench", c.playerId, "benched by the team for " + len + " (a team rules violation)");
        s.soak.benchings++;
        if (c.starter) s.soak.starterBenchings++;
    }
    if (c.decided.fine == 0 && units(c.decided) == 0) w.log_tx(c.team, "discipline_waived", c.playerId, label + ": no fine" + nthText);
    const double rel = sev(w, c.decided) - sev(w, c.code);
    if (rel < -1e-9) s.soak.adjustedDown++;
    if (rel > 1e-9) s.soak.adjustedUp++;
    if (c.decided.fine > 0 || units(c.decided) > 0) s.history[c.playerId].push_back(DisciplineMark{c.season, c.team, c.kind, c.decided.fine, c.decided.quarters, c.decided.games});
    // the head coach overruled on a card he advised (your call differs from his)
    if (by == "you" && c.advice != c.decided)
        if (const Staff* hc = team_coach(w, c.team, "Head coach"))
            if (Staff* m = find_staff(w, hc->id))
                staff_morale_event(w, *m, "overruled", "Overruled on discipline (" + label + ")", D(w).at("doubleStandard").value("overruled", 1.0));
    react(w, c); // (reads the case list; nothing is added to it, so c stays valid)
    return "";
}

std::string case_card_text(const World& w, const DisciplineCase& c)
{
    const Player* p = w.player(c.playerId);
    std::string what = c.detail.empty() ? infraction_label(w, c.kind) : c.detail;
    if (!what.empty()) what[0] = static_cast<char>(std::tolower(static_cast<unsigned char>(what[0])));
    return (p ? p->position + " " + p->name() : c.playerId) + ": " + what + " (" + nth(c.offence) + " this season). The code says " + code_cell_text(c.code) + ".";
}

// ------------------------------------------------------------------ game day

bool discipline_benched(const World& w, const std::string& playerId)
{
    const auto it = w.discipline.benchGames.find(playerId);
    if (it == w.discipline.benchGames.end() || it->second <= 0) return false;
    return std::find(w.year.weekGames.begin(), w.year.weekGames.end(), w.today) != w.year.weekGames.end();
}

void discipline_after_game(World& w, const std::string& team)
{
    for (auto it = w.discipline.benchGames.begin(); it != w.discipline.benchGames.end();) {
        const Player* p = w.player(it->first);
        if (p && p->teamId == team && --it->second <= 0) it = w.discipline.benchGames.erase(it);
        else ++it;
    }
}

// ------------------------------------------------------------------ views

std::string discipline_history_line(const World& w, const std::string& playerId, const std::string& viewer)
{
    const auto it = w.discipline.history.find(playerId);
    if (it == w.discipline.history.end()) return "";
    int fines = 0, games = 0, quarters = 0;
    std::set<int> seasons;
    for (const auto& m : it->second) {
        const bool own = m.team == viewer;
        if (own && m.fine > 0) { ++fines; seasons.insert(m.season); }
        if (m.games > 0 || m.quarters > 0) { games += m.games; quarters += m.quarters; seasons.insert(m.season); }
    }
    std::string s;
    if (fines > 0) s = "Fined " + std::to_string(fines) + (fines == 1 ? " time" : " times");
    if (games > 0 || quarters > 0) {
        std::string b = "benched ";
        if (games > 0) b += std::to_string(games) + (games == 1 ? " game" : " games");
        if (quarters > 0) b += (games > 0 ? " and " : "") + std::to_string(quarters) + (quarters == 1 ? " quarter" : " quarters");
        s += (s.empty() ? "B" + b.substr(1) : "; " + b);
    }
    if (!s.empty()) s += " in " + std::to_string(seasons.size()) + (seasons.size() == 1 ? " season" : " seasons");
    return s;
}

std::vector<const DisciplineCase*> team_cases(const World& w, const std::string& team, int season)
{
    std::vector<const DisciplineCase*> out;
    for (const auto& c : w.discipline.cases)
        if (c.team == team && c.season == season) out.push_back(&c);
    return out;
}

} // namespace fmgmt
