// #38 the draft board (proposals/38-draft-board.md). Settings: data/draft/consensus.json. Every number is a placeholder
// to tune.
#include "footballmgmt/consensus.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/audit.h"
#include "footballmgmt/draft.h"
#include "footballmgmt/draft_ai.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/staff.h"

namespace fmgmt {

namespace {

const Json& CJ(const World& w) { return w.dir.cached("draft/consensus.json"); }

int class_year(const World& w, int year) { return year > 0 ? year : w.upcoming_draft_year(); }

std::vector<const Player*> prospects_of(const World& w, int year)
{
    std::vector<const Player*> out;
    for (const auto& p : w.st.players)
        if (p.status == Status::DraftProspect && p.classYear == year) out.push_back(&p);
    return out;
}

double talent_mult(const World& w, int trueRank)
{
    for (const auto& m : CJ(w).at("talentMultipliers"))
        if (trueRank <= m.at("toRank").get<int>()) return m.at("mult").get<double>();
    return 1.0;
}

// one rolled gap: the band by its odds (talent multipliers on the bands over +/-5), the exact gap, the direction
int roll_gap(const World& w, const KeyedNoise& kn, const std::string& key, const Json& oddsJ, int trueRank, double tiltPoints)
{
    const Json& C = CJ(w);
    const Json& bands = C.at("bands");
    std::vector<double> odds;
    for (const auto& o : oddsJ) odds.push_back(o.get<double>());
    const double m = talent_mult(w, trueRank);
    double moved = 0;
    for (std::size_t i = 2; i < odds.size(); ++i) {
        const double o = odds[i] * m;
        moved += odds[i] - o;
        odds[i] = o;
    }
    odds[0] = std::max(0.0, odds[0] + moved);
    double total = 0;
    for (double o : odds) total += o;
    double u = kn.unit(key + "/band") * total;
    std::size_t band = odds.size() - 1;
    for (std::size_t i = 0; i < odds.size(); ++i) {
        if (u < odds[i]) { band = i; break; }
        u -= odds[i];
    }
    const int lo = bands[band][0].get<int>(), hi = bands[band][1].get<int>();
    int gap = 0;
    if (band + 1 == odds.size()) // "41 or more" fades: lo + an exponential, capped
        gap = std::min(C.value("tailCap", 200), lo + static_cast<int>(-C.value("tailMean", 30.0) * std::log(std::max(1e-9, 1.0 - kn.unit(key + "/tail")))));
    else
        gap = lo + std::min(hi - lo, static_cast<int>(kn.unit(key + "/exact") * (hi - lo + 1)));
    // up (the public reads him higher: a smaller rank) or down, 50/50 tilted by the blind spots
    const Json& B = C.at("blindSpots");
    const double tilt = std::clamp(tiltPoints * B.value("tiltPerPoint", 0.08), -B.value("maxTilt", 0.3), B.value("maxTilt", 0.3));
    return kn.unit(key + "/dir") < 0.5 + tilt ? -gap : gap;
}

int month_start(int year, int month) { return day_number(year, month, 1); }

std::string player_name(const World& w, const std::string& id)
{
    const Player* p = w.player(id);
    return p ? p->name() : id;
}

} // namespace

PublicCalendar public_calendar(const World& w, int year)
{
    year = class_year(w, year);
    const int s = w.year.season;
    PublicCalendar c;
    // fixed-date events (the draft) move by whole calendar years; the combine is anchored on the next league year
    c.draft = w.year.day_of("draft") + (day_number(year, 1, 1) - day_number(s, 1, 1));
    c.combine = w.year.day_of("combine") + (day_number(year, 1, 1) - day_number(s + 1, 1, 1));
    const Json& D = w.fog.tracks.at("sources").at("dates");
    c.allStar = c.combine + D.value("allStarFromCombine", -35);
    c.proDays = c.draft + D.value("proDaysFromDraft", -30);
    c.august = month_start(year - 1, 8);
    return c;
}

double consensus_progress(const World& w, int year, int day)
{
    year = class_year(w, year);
    const PublicCalendar cal = public_calendar(w, year);
    if (day >= cal.draft) return 1.0;
    double f = 0;
    for (const auto& st : CJ(w).at("path")) {
        int at = 0;
        if (st.contains("month")) {
            const int m = st.at("month").get<int>();
            at = month_start(m >= 8 ? year - 1 : year, m);
        } else {
            const std::string ev = st.value("event", "");
            at = ev == "allstar" ? cal.allStar : ev == "combine" ? cal.combine : cal.proDays;
        }
        if (day >= at) f += st.value("weight", 0.0);
    }
    return std::clamp(f, 0.0, 1.0);
}

double blind_spot_points(const World& w, const Player& p, bool afterCombine)
{
    const Json& B = CJ(w).at("blindSpots");
    double pts = 0;
    const Json& S = B.at("school");
    if (!p.bg.school.empty() && S.contains(p.bg.school)) pts += S.at(p.bg.school).get<double>();
    else if (p.international && S.contains("International")) pts += S.at("International").get<double>();
    if (afterCombine) { // measurables: a combine standout rises more than his tape earns ("workout warrior")
        const Json& M = B.at("workoutWarrior");
        const int sp = w.pd.rating("speed");
        if (sp >= 0 && static_cast<std::size_t>(sp) < p.ratings.size()) {
            const GroupDef& g = w.pd.group(p.group);
            const double mean = g.physical.count(sp) ? g.physical.at(sp) : 75.0;
            const double z = (p.ratings[static_cast<std::size_t>(sp)] - mean) / 8.0;
            if (z >= M.value("speedZ", 1.0)) pts += std::min(M.value("maxPoints", 3.0), M.value("pointsPerZ", 1.5) * z);
        }
    }
    return pts;
}

void apply_blind_spots(const World& w, const std::string& team, std::vector<BoardEntry>& board)
{
    if (board.empty()) return;
    double judging = 10;
    for (const auto& s : w.st.staff)
        if (s.teamId == team && s.role == "Director of player personnel") {
            const ScoutSkills k = scout_skills(w.sd, s);
            judging = (k.athleticism + k.technique + k.mental + k.potential) / 4.0;
        }
    const double share = std::clamp(CJ(w).at("blindSpots").value("scoutShare", 0.5) * (20.0 - judging) / 10.0, 0.0, 1.0);
    if (share <= 0) return;
    const int year = w.upcoming_draft_year();
    const bool afterCombine = w.today >= public_calendar(w, year).combine;
    for (auto& b : board)
        if (const Player* p = w.player(b.playerId)) b.value += share * blind_spot_points(w, *p, afterCombine);
    std::stable_sort(board.begin(), board.end(), [](const BoardEntry& a, const BoardEntry& b) { return a.value != b.value ? a.value > b.value : a.playerId < b.playerId; });
    for (std::size_t i = 0; i < board.size(); ++i) board[i].rank = static_cast<int>(i) + 1;
}

std::pair<int, int> consensus_gaps(const World& w, const Player& p, int trueRank)
{
    const int year = p.classYear > 0 ? p.classYear : w.upcoming_draft_year();
    const KeyedNoise kn{w.seed ^ Rng::hash("consensus/" + std::to_string(year))};
    const Json& C = CJ(w);
    return {roll_gap(w, kn, p.id + "/aug", C.at("augustOdds"), trueRank, blind_spot_points(w, p, false)),
            roll_gap(w, kn, p.id + "/draft", C.at("draftDayOdds"), trueRank, blind_spot_points(w, p, true))};
}

std::vector<BoardEntry> consensus_on(const World& w, int year, int day)
{
    year = class_year(w, year);
    if (day < 0) day = w.today;
    const Json& C = CJ(w);
    const auto cls = prospects_of(w, year);
    // the truth: draft value order
    std::vector<std::pair<double, const Player*>> tv;
    for (const Player* p : cls) tv.push_back({draft_value(w.pd, *p, p->overall, p->potential(w.pd)), p});
    std::stable_sort(tv.begin(), tv.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second->id < b.second->id; });
    const double f = consensus_progress(w, year, day);
    const PublicCalendar cal = public_calendar(w, year);
    const CivilDate cd = civil(std::max(day, cal.august));
    const int month = (cd.year - (year - 1)) * 12 + cd.month; // a month index for the wobble's key
    const KeyedNoise kn{w.seed ^ Rng::hash("consensus-wobble/" + std::to_string(year))};
    struct Row { double score; int trueRank; const Player* p; };
    std::vector<Row> rows;
    for (std::size_t i = 0; i < tv.size(); ++i) {
        const Player* p = tv[i].second;
        const int tr = static_cast<int>(i) + 1;
        const auto [aug, dd] = consensus_gaps(w, *p, tr);
        double score = tr + aug + f * (dd - aug);
        if (f < 1.0) { // the month's wobble around his path (re-rolled each month, never builds up)
            for (const auto& wb : C.at("wobble"))
                if (score <= wb.at("to").get<double>()) {
                    const int lo = wb.at("lo").get<int>(), hi = wb.at("hi").get<int>();
                    const std::string key = p->id + "/" + std::to_string(month);
                    const int size = lo + std::min(hi - lo, static_cast<int>(kn.unit(key + "/size") * (hi - lo + 1)));
                    score += kn.unit(key + "/dir") < 0.5 ? -size : size;
                    break;
                }
        }
        if (auto s = w.consensusShocks.find(p->id); s != w.consensusShocks.end() && s->second.from <= day) score += s->second.ranks;
        rows.push_back({score, tr, p});
    }
    std::stable_sort(rows.begin(), rows.end(), [](const Row& a, const Row& b) { return a.score != b.score ? a.score < b.score : a.trueRank < b.trueRank; });
    std::vector<BoardEntry> out;
    for (std::size_t i = 0; i < rows.size(); ++i) out.push_back({static_cast<int>(i) + 1, rows[i].p->id, tv[i].first});
    return out;
}

std::vector<PublicRow> public_board_view(const World& w, const std::string& group)
{
    const int year = w.upcoming_draft_year();
    const int top = CJ(w).value("shownTop", 200);
    std::map<std::string, int> prev;
    if (auto it = w.consensusSnaps.find(year); it != w.consensusSnaps.end() && it->second.size() >= 2) prev = it->second[it->second.size() - 2].rank;
    std::vector<PublicRow> ranked, unranked;
    for (const auto& b : consensus_on(w, year, -1)) {
        const Player* p = w.player(b.playerId);
        if (!p || (!group.empty() && p->group != group)) continue;
        PublicRow r;
        r.playerId = p->id;
        r.name = p->name();
        r.group = p->group;
        const int was = prev.count(p->id) ? prev.at(p->id) : 0;
        if (b.rank <= top) {
            r.rank = b.rank;
            if (was > 0) r.move = was - b.rank;
            if (was > top) r.tag = "new";
            ranked.push_back(r);
        } else {
            if (was > 0 && was <= top) r.tag = "dropped off";
            unranked.push_back(r);
        }
    }
    std::stable_sort(unranked.begin(), unranked.end(), [&](const PublicRow& a, const PublicRow& b) {
        const Player* x = w.player(a.playerId);
        const Player* y = w.player(b.playerId);
        return x->last != y->last ? x->last < y->last : x->first < y->first;
    });
    ranked.insert(ranked.end(), unranked.begin(), unranked.end());
    return ranked;
}

std::vector<Mover> risers_fallers(const World& w, bool risers)
{
    std::vector<Mover> out;
    auto it = w.consensusSnaps.find(w.upcoming_draft_year());
    if (it == w.consensusSnaps.end() || it->second.size() < 2) return out;
    const ConsensusSnap& a = it->second[it->second.size() - 2];
    const ConsensusSnap& b = it->second.back();
    const Json& R = CJ(w).at("risers");
    const int top = CJ(w).value("shownTop", 200);
    std::vector<std::pair<int, Mover>> v;
    for (const auto& [id, to] : b.rank) {
        auto f = a.rank.find(id);
        if (f == a.rank.end()) continue;
        const int move = f->second - to; // + = up
        if ((risers ? move : -move) < R.value("minMove", 5)) continue;
        if (f->second > top && to > top) continue; // moves among the Unranked aren't shown
        Mover m;
        m.playerId = id;
        m.name = player_name(w, id);
        m.from = f->second <= top ? f->second : 0;
        m.to = to <= top ? to : 0;
        if (auto s = w.consensusShocks.find(id); s != w.consensusShocks.end() && s->second.from > a.day && s->second.from <= b.day) m.reason = s->second.reason;
        else if (const Player* p = w.player(id); p && b.label == "the combine" && risers && blind_spot_points(w, *p, true) > blind_spot_points(w, *p, false))
            m.reason = "ran fast at the combine";
        else m.reason = std::string(risers ? "rose" : "fell") + " on " + b.label;
        v.push_back({risers ? move : -move, m});
    }
    std::stable_sort(v.begin(), v.end(), [](const auto& x, const auto& y) { return x.first > y.first; });
    for (std::size_t i = 0; i < v.size() && static_cast<int>(i) < R.value("n", 10); ++i) out.push_back(v[i].second);
    return out;
}

namespace {

void add_shock(World& w, const std::string& id, int ranks, const std::string& reason)
{
    ConsensusShock& s = w.consensusShocks[id];
    if (s.ranks == 0) s.from = w.today;
    s.ranks += ranks;
    s.reason = s.reason.empty() ? reason : s.reason + "; " + reason;
}

// the soak's checks for a class, the day before its draft (consensus_on is pure; the class is still whole)
Json class_check(const World& w, int year)
{
    const PublicCalendar cal = public_calendar(w, year);
    const auto cls = prospects_of(w, year);
    std::vector<std::pair<double, std::string>> tv;
    for (const Player* p : cls) tv.push_back({draft_value(w.pd, *p, p->overall, p->potential(w.pd)), p->id});
    std::stable_sort(tv.begin(), tv.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first > b.first : a.second < b.second; });
    std::map<std::string, int> tr;
    for (std::size_t i = 0; i < tv.size(); ++i) tr[tv[i].second] = static_cast<int>(i) + 1;
    const Json& bands = CJ(w).at("bands");
    auto tier = [](int r) { return r <= 10 ? "1-10" : r <= 32 ? "11-32" : r <= 64 ? "33-64" : r <= 128 ? "65-128" : "129+"; };
    Json out;
    const std::pair<const char*, int> when[] = {{"august", cal.august}, {"draft", cal.draft - 1}};
    for (const auto& [label, day] : when) {
        // the gap the public rank shows (true rank against public rank), by band and talent tier
        std::map<std::string, std::vector<int>> counts;
        std::set<std::string> top32;
        for (const auto& b : consensus_on(w, year, day)) {
            const int t = tr.at(b.playerId), gap = std::abs(b.rank - t);
            std::size_t band = bands.size() - 1;
            for (std::size_t i = 0; i < bands.size(); ++i)
                if (gap <= bands[i][1].get<int>()) { band = i; break; }
            for (const std::string k : {std::string("all"), std::string(tier(t))}) {
                auto& c = counts[k];
                if (c.empty()) c.assign(bands.size() + 1, 0);
                c[band]++;
                c.back()++;
            }
            if (b.rank <= 32) top32.insert(b.playerId);
        }
        Json j;
        for (const auto& [k, c] : counts) {
            Json pct = Json::array();
            for (std::size_t i = 0; i + 1 < c.size(); ++i) pct.push_back(100.0 * c[i] / std::max(1, c.back()));
            j[k] = pct;
        }
        int overlap = 0;
        for (const auto& id : top32) overlap += tr.at(id) <= 32;
        j["top32Overlap"] = overlap;
        out[label] = j;
    }
    // combine risers: 30+ places from the refresh before the combine to the one after it; worse than the new rank
    int risers = 0, worse = 0;
    if (auto it = w.consensusSnaps.find(year); it != w.consensusSnaps.end())
        for (std::size_t i = 1; i < it->second.size(); ++i)
            if (it->second[i].label == "the combine")
                for (const auto& [id, to] : it->second[i].rank) {
                    auto f = it->second[i - 1].rank.find(id);
                    if (f == it->second[i - 1].rank.end() || f->second - to < 30) continue;
                    ++risers;
                    worse += tr.count(id) && tr.at(id) > to;
                }
    out["combineRisers30"] = risers;
    out["combineRisersWorse"] = worse;
    return out;
}

} // namespace

void consensus_daily(World& w)
{
    const int year = w.upcoming_draft_year();
    const PublicCalendar cal = public_calendar(w, year);
    const Json& C = CJ(w);
    const Json& S = C.at("shocks");
    // real shocks: a college injury (as soon as it's known), a medical flag and a red flag at the combine
    for (const Player* p : prospects_of(w, year)) {
        auto f = w.files.find(p->id);
        if (f == w.files.end()) continue;
        const bool shocked = w.consensusShocks.count(p->id);
        if (!f->second.collegeInjury.empty() && !shocked) add_shock(w, p->id, S.value("collegeInjury", 25), "college injury: " + f->second.collegeInjury);
        if (w.today == cal.combine) {
            if (f->second.medicalFlag && f->second.collegeInjury.empty()) add_shock(w, p->id, S.value("medicalFlag", 20), "medical flag at the combine");
            if (const int pi = w.pd.trait("professionalism"); pi >= 0 && p->personality[static_cast<std::size_t>(pi)] <= S.value("redFlagFrom", 5)) add_shock(w, p->id, S.value("redFlag", 15), "red flag in interviews");
        }
    }
    // the refreshes: monthly (Aug .. Apr) and the day after each public event
    std::string label;
    const CivilDate cd = civil(w.today);
    if (cd.day == 1 && w.today >= cal.august && w.today < cal.draft) {
        static const char* names[] = {"", "January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
        label = names[cd.month];
    }
    if (w.today == cal.allStar + 1) label = "the all-star game";
    if (w.today == cal.combine + 1) label = "the combine";
    if (w.today == cal.proDays + 1) label = "pro days";
    if (!label.empty()) {
        ConsensusSnap s;
        s.day = w.today;
        s.label = label;
        for (const auto& b : consensus_on(w, year, w.today)) s.rank[b.playerId] = b.rank;
        auto& v = w.consensusSnaps[year];
        if (v.empty() || v.back().day != w.today) v.push_back(std::move(s));
        // the draft analyst writes the big moves inside the top 100 as news
        const Json& R = C.at("risers");
        for (bool up : {true, false})
            for (const Mover& m : risers_fallers(w, up)) {
                const int from = m.from > 0 ? m.from : 999, to = m.to > 0 ? m.to : 999;
                if (std::abs(from - to) < R.value("newsMove", 30) || std::min(from, to) > 100) continue;
                NewsItem n;
                n.day = w.today;
                n.kind = up ? "draft_riser" : "draft_faller";
                n.playerId = m.playerId;
                n.headline = m.name + (up ? " climbs to " : " falls to ") + (m.to > 0 ? "#" + std::to_string(m.to) : std::string("Unranked")) +
                             " on the consensus board (" + m.reason + ")";
                w.news.push_back(n);
            }
    }
    // the soak's check, the day before the draft (the whole class still on the board)
    if (w.today == cal.draft - 1 && !w.consensusChecks.count(year)) w.consensusChecks[year] = class_check(w, year);
    // old classes' snapshots and shocks go after their draft
    for (auto it = w.consensusSnaps.begin(); it != w.consensusSnaps.end();)
        it = it->first < year - 1 ? w.consensusSnaps.erase(it) : std::next(it);
    if (w.today == cal.draft + 3)
        for (auto it = w.consensusShocks.begin(); it != w.consensusShocks.end();) {
            const Player* p = w.player(it->first);
            it = (!p || p->status != Status::DraftProspect) ? w.consensusShocks.erase(it) : std::next(it);
        }
}

// ------------------------------------------------------------------ the director's board
int tier_of_value(const World& w, double v)
{
    const auto& cut = w.fog.roundCutoffs;
    for (std::size_t r = 0; r < cut.size(); ++r)
        if (v >= cut[r]) return static_cast<int>(r) + 1;
    return !cut.empty() && v >= cut.back() - CJ(w).at("tiers").value("pfaBand", 3.0) ? 8 : 9;
}

std::vector<ScoutView> scout_split(const World& w, const std::string& team, const std::string& playerId)
{
    std::vector<ScoutView> out;
    const Player* p = w.player(playerId);
    if (!p) return out;
    const int pct = std::clamp(static_cast<int>(std::lround(known_pct(w, team, *p, TrFootball))), 0, 100);
    for (const auto& s : w.st.staff) {
        if (s.teamId != team || !(s.role == "College scout" || s.role == "Director of player personnel")) continue;
        const ScoutSkills sk = scout_skills(w.sd, s);
        AssessContext ctx{team, &sk, pct, false, false, w.st.seed, w.st.season};
        ctx.known = known_of(w, team, p->id);
        const PlayerKnowledge k = assess(w.fog, w.pd, *p, ctx);
        out.push_back({s.id, s.first + " " + s.last, k.draftValue, tier_of_value(w, k.draftValue)});
    }
    return out;
}

std::vector<DirectorRow> director_rows(const World& w, const std::string& team)
{
    std::vector<DirectorRow> out;
    const int top = CJ(w).value("shownTop", 200);
    std::map<std::string, int> cons;
    for (const auto& b : consensus_on(w, 0, -1)) cons[b.playerId] = b.rank;
    const BoardMarks* marks = w.boardMarks.count(team) ? &w.boardMarks.at(team) : nullptr;
    const double split = CJ(w).value("scoutSplit", 4.0);
    for (const auto& b : team_board(w, team)) {
        const Player* p = w.player(b.playerId);
        if (!p || p->status != Status::DraftProspect) continue;
        DirectorRow r;
        r.rank = b.rank;
        r.playerId = b.playerId;
        r.value = b.value;
        r.tier = tier_of_value(w, b.value);
        const int c = cons.count(b.playerId) ? cons.at(b.playerId) : 0;
        r.consensus = c > 0 && c <= top ? c : 0;
        r.versus = r.consensus > 0 ? r.consensus - b.rank : 0;
        if (marks) {
            if (auto t = marks->tier.find(b.playerId); t != marks->tier.end()) r.tier = t->second;
            r.pinned = std::find(marks->pins.begin(), marks->pins.end(), b.playerId) != marks->pins.end();
            r.dontDraft = marks->dontDraft.count(b.playerId) > 0;
            if (r.dontDraft) r.tier = 9;
        }
        if (static_cast<int>(out.size()) < 150) { // the split marker on the top of the board (it reads every scout)
            const auto views = scout_split(w, team, b.playerId);
            double lo = 1e9, hi = -1e9;
            for (const auto& v : views) { lo = std::min(lo, v.value); hi = std::max(hi, v.value); }
            r.split = views.size() >= 2 && hi - lo > split;
        }
        r.need = need_overlay(w, team, *p);
        out.push_back(r);
    }
    // pins first, in order
    if (marks && !marks->pins.empty())
        std::stable_sort(out.begin(), out.end(), [&](const DirectorRow& a, const DirectorRow& b) {
            auto ia = std::find(marks->pins.begin(), marks->pins.end(), a.playerId), ib = std::find(marks->pins.begin(), marks->pins.end(), b.playerId);
            return ia != ib && ia < ib; // unpinned are at end(): pinned sort before them, in pin order
        });
    return out;
}

namespace {
std::string mark_check(const World& w, const std::string& team, const std::string& playerId)
{
    if (!w.teams.count(team)) return "unknown team " + team;
    const Player* p = w.player(playerId);
    if (!p || p->status != Status::DraftProspect) return playerId + " is not a draft prospect";
    return "";
}
} // namespace

std::string set_board_tier(World& w, const std::string& team, const std::string& playerId, int tier)
{
    if (auto e = mark_check(w, team, playerId); !e.empty()) return e;
    if (tier < 0 || tier > 9) return "a tier is 1-7 (rounds), 8 (priority free agent) or 9 (don't draft); 0 clears";
    if (tier == 0) w.boardMarks[team].tier.erase(playerId);
    else w.boardMarks[team].tier[playerId] = tier;
    return "";
}

std::string pin_prospect(World& w, const std::string& team, const std::string& playerId, bool pin)
{
    if (auto e = mark_check(w, team, playerId); !e.empty()) return e;
    auto& pins = w.boardMarks[team].pins;
    pins.erase(std::remove(pins.begin(), pins.end(), playerId), pins.end());
    if (pin) pins.push_back(playerId);
    return "";
}

std::string set_dont_draft(World& w, const std::string& team, const std::string& playerId, bool flag)
{
    if (auto e = mark_check(w, team, playerId); !e.empty()) return e;
    if (flag) w.boardMarks[team].dontDraft.insert(playerId);
    else w.boardMarks[team].dontDraft.erase(playerId);
    return "";
}

// ------------------------------------------------------------------ the draft room
std::string reach_or_steal(const World& w, int pick, int boardRank)
{
    const Json& R = CJ(w).at("reachSteal");
    if (boardRank <= 0 || boardRank > CJ(w).value("shownTop", 200)) return "Unranked";
    const double spots = std::max(R.value("minSpots", 8.0), R.value("perPick", 0.25) * pick);
    if (boardRank - pick >= spots) return "reach";
    if (pick - boardRank >= spots) return "steal";
    return "";
}

PickTags pick_tags(const World& w, const DraftRecord& r, const std::string& yourTeam)
{
    PickTags t;
    t.consensus = reach_or_steal(w, r.number, r.consensusRank);
    if (!yourTeam.empty())
        if (auto it = w.boardCache.find(yourTeam); it != w.boardCache.end())
            for (const auto& b : it->second)
                if (b.playerId == r.playerId) {
                    const std::string rs = reach_or_steal(w, r.number, b.rank);
                    t.yours = "you had him " + std::to_string(b.rank) + (b.rank % 10 == 1 && b.rank % 100 != 11 ? "st" : b.rank % 10 == 2 && b.rank % 100 != 12 ? "nd" : b.rank % 10 == 3 && b.rank % 100 != 13 ? "rd" : "th") +
                              (rs.empty() || rs == "Unranked" ? "" : " (" + rs + ")");
                }
    return t;
}

} // namespace fmgmt
