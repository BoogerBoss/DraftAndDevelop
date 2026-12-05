// Group 10 M3: #83 the league office (league_office.h).

#include "footballmgmt/league_office.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/cap_economy.h"
#include "footballmgmt/league_timeline.h"
#include "footballmgmt/mood.h"
#include "footballmgmt/news.h"
#include "footballmgmt/seat.h"

namespace fmgmt {

namespace {

const Json& OF(const World& w) { return w.dir.cached("league/office.json"); }

int clamp20(double v) { return std::clamp(static_cast<int>(std::lround(v)), 1, 20); }

std::string word_for(const Json& ladder, int v)
{
    std::string out;
    for (const auto& step : ladder)
        if (v >= step[0].get<int>()) out = step[1].get<std::string>();
    return out;
}

Commissioner make_commissioner(World& w, Rng& r, int season, bool atStart)
{
    const Json& C = OF(w).at("commissioner");
    Commissioner c;
    c.id = "comm" + std::to_string(w.office.nextId++);
    c.first = w.gen.first.empty() ? "Commissioner" : r.pick(w.gen.first);
    c.last = w.gen.last.empty() ? c.id : r.pick(w.gen.last);
    c.age = std::clamp(static_cast<int>(std::lround(r.gauss(C.value("ageMean", 60.0), C.value("ageSd", 5.0)))), C.value("ageMin", 50), C.value("ageMax", 68));
    c.retireAge = r.range(C.value("retireAgeMin", 70), C.value("retireAgeMax", 77));
    c.since = atStart ? season - r.below(C.value("tenureAtStartMax", 12) + 1) : season;
    if (atStart) c.since = std::max(c.since, season - std::max(0, c.age - C.value("ageMin", 50)));
    c.personality.assign(w.pd.traits.size(), 10);
    for (auto& v : c.personality) v = clamp20(r.gauss(10.5, 4.0));
    c.mind["consistency"] = clamp20(r.gauss(C.value("consistencyMean", 11.0), C.value("consistencySd", 4.0)));
    for (const char* k : {"clutch", "learning"}) c.mind[k] = clamp20(r.gauss(10.5, 4.0));
    c.strictness = clamp20(r.gauss(C.value("strictnessMean", 10.5), C.value("strictnessSd", 4.5)));
    return c;
}

void open_era(World& w)
{
    const Commissioner& c = w.office.current;
    CommissionerEra e;
    e.commissioner = c.id;
    e.name = c.name();
    e.from = c.since;
    e.strictness = c.strictness;
    e.consistency = commissioner_consistency(c);
    w.office.eras.push_back(e);
}

void install(World& w, int season, const std::string& why)
{
    Rng r = w.rng("office/new/" + std::to_string(season) + "/" + std::to_string(w.office.nextId));
    w.office.current = make_commissioner(w, r, season, false);
    const Json& A = OF(w).at("approval");
    w.office.approval = std::clamp(r.gauss(A.value("start", 62.0), A.value("startSd", 8.0)), 30.0, 90.0);
    open_era(w);
    const Commissioner& c = w.office.current;
    league_event(w, "commissioner", c.name() + " is the league's new commissioner (" + why + "): " + strictness_word(w, c.strictness) + ", " +
                                        consistency_word(w, commissioner_consistency(c)),
                 {{"id", c.id}, {"name", c.name()}, {"age", c.age}, {"strictness", c.strictness}, {"consistency", commissioner_consistency(c)}, {"why", why}});
    seat_count(w, "office:newCommissioner");
}

void close_era(World& w, int season, const std::string& ended)
{
    if (w.office.eras.empty()) return;
    CommissionerEra& e = w.office.eras.back();
    e.to = season;
    e.ended = ended;
}

// The league's local revenue growth against the price index over the last two seasons of books (0 with Off).
double league_revenue_vs_index(const World& w)
{
    double last = 0, before = 0;
    int sl = -1, sb = -1;
    for (const auto& t : w.L.teams) {
        const auto& h = w.teams.at(t.id).business.history;
        if (h.size() < 2) continue;
        last += h.back().revenue();
        before += h[h.size() - 2].revenue();
        sl = h.back().season;
        sb = h[h.size() - 2].season;
    }
    if (last <= 0 || before <= 0 || sl <= sb) return 0;
    return last / before - price_index(w, sl) / price_index(w, sb);
}

} // namespace

int commissioner_consistency(const Commissioner& c)
{
    auto it = c.mind.find("consistency");
    return it == c.mind.end() ? 10 : it->second;
}

std::string strictness_word(const World& w, int v) { return word_for(OF(w).at("words").at("strictness"), v); }
std::string consistency_word(const World& w, int v) { return word_for(OF(w).at("words").at("consistency"), v); }

double office_prof_mult(const Json& O, double prof)
{
    const Json& P = O.at("professionalismCurve");
    if (P.empty()) return 1;
    if (prof <= P.front()[0].get<double>()) return P.front()[1].get<double>();
    for (std::size_t i = 1; i < P.size(); ++i) {
        const double x0 = P[i - 1][0].get<double>(), x1 = P[i][0].get<double>();
        if (prof > x1) continue;
        const double y0 = P[i - 1][1].get<double>(), y1 = P[i][1].get<double>();
        const double t = x1 > x0 ? (prof - x0) / (x1 - x0) : 1.0;
        if (y0 > 0 && y1 > 0) return std::exp(std::log(y0) + t * (std::log(y1) - std::log(y0))); // smooth: log-linear
        return y0 + t * (y1 - y0);
    }
    return P.back()[1].get<double>();
}

double office_prof_mult(const World& w, const Player& p)
{
    return office_prof_mult(OF(w), p.personality[static_cast<std::size_t>(w.pd.trait("professionalism"))]);
}

RulingOutcome office_ruling(const Json& O, const RulingInput& in, Rng& r)
{
    const Json& R = O.at("ruling");
    RulingOutcome out;
    const double strict = (std::clamp(in.strictness, 1, 20) - 1) / 19.0;
    const double consistent = (std::clamp(in.consistency, 1, 20) - 1) / 19.0;
    out.expected = R.value("lowPoint", 0.15) + strict * (R.value("highPoint", 0.85) - R.value("lowPoint", 0.15)) +
                   std::min(R.value("incidentMax", 0.4), R.value("perIncident", 0.2) * in.priorIncidents) + R.value("heat", 0.2) * std::clamp(in.profile, 0.0, 1.0);
    const double sd = R.value("noiseErratic", 0.35) + consistent * (R.value("noiseConsistent", 0.05) - R.value("noiseErratic", 0.35));
    out.point = std::clamp(out.expected + r.gauss(0.0, sd), 0.0, 1.0);
    out.expected = std::clamp(out.expected, 0.0, 1.0);
    if (in.kind == "conduct") {
        const int lo = R.at("conductGames")[0].get<int>(), hi = R.at("conductGames")[1].get<int>();
        // the range's whole numbers share it evenly (1-3: under a third is 1, the top third is 3)
        out.games = std::min(hi, lo + static_cast<int>(std::floor(out.point * (hi - lo + 1))));
    } else if (in.kind == "ped") {
        const auto& ladder = R.at("pedLadder");
        out.games = ladder[static_cast<std::size_t>(std::clamp(in.pedOffence, 0, static_cast<int>(ladder.size()) - 1))].get<int>();
    } else {
        const double lo = R.at("recreationalFine")[0].get<double>(), hi = R.at("recreationalFine")[1].get<double>();
        out.fine = static_cast<Money>(std::lround((lo + out.point * (hi - lo)) / 1000.0) * 1000);
    }
    return out;
}

void office_new_league_year(World& w, int season)
{
    LeagueOffice& o = w.office;
    const Json& A = OF(w).at("approval");
    if (!o.ready) {
        o.ready = true;
        Rng r = w.rng("office/start");
        o.current = make_commissioner(w, r, season, true);
        o.approval = std::clamp(r.gauss(A.value("start", 62.0), A.value("startSd", 8.0)), 30.0, 90.0);
        open_era(w);
        return;
    }
    Commissioner& c = o.current;
    c.age++;
    // the owners' approval: drift back, falling revenue, a long tenure
    o.approval += (A.value("driftTo", 60.0) - o.approval) * A.value("drift", 0.25);
    if (league_revenue_vs_index(w) < 0) o.approval -= A.value("revenueDrop", 6.0);
    if (season - c.since > A.value("tenureFrom", 12)) o.approval -= A.value("longTenure", 2.0);
    o.approval = std::clamp(o.approval, 0.0, 100.0);
    seat_count(w, "office:approvalSum", o.approval);
    seat_count(w, "office:approvalN");
    if (c.age >= c.retireAge) {
        league_event(w, "commissioner_retires", c.name() + " retires as commissioner after " + std::to_string(season - c.since) + " seasons",
                     {{"id", c.id}, {"name", c.name()}, {"seasons", season - c.since}});
        close_era(w, season, "retired");
        install(w, season, "his predecessor retired");
    }
}

void office_annual_meeting(World& w)
{
    LeagueOffice& o = w.office;
    if (!o.ready) return;
    const Json& A = OF(w).at("approval");
    const int season = w.year.season;
    if (o.approval >= A.value("voteBelow", 25.0) || season - o.lastVoteSeason < A.value("voteEvery", 3)) return;
    o.lastVoteSeason = season;
    Rng r = w.rng("office/vote/" + std::to_string(season));
    const bool revenueFalling = league_revenue_vs_index(w) < 0;
    int remove = 0;
    for (const auto& t : w.L.teams) {
        const OwnerState& ow = w.teams.at(t.id).owner;
        auto mo = ow.scales.find("motive");
        const bool profit = mo != ow.scales.end() && mo->second >= A.value("moneyMotiveFrom", 13);
        double p = 0.5 + (A.value("voteBelow", 25.0) - o.approval) / 30.0 + (profit && revenueFalling ? 0.15 : 0.0);
        remove += r.chance(std::clamp(p, 0.05, 0.95));
    }
    const int need = static_cast<int>(std::ceil(A.value("majority", 0.75) * static_cast<double>(w.L.teams.size())));
    const Commissioner c = o.current;
    seat_count(w, "office:votes");
    if (remove >= need) {
        league_event(w, "commissioner_vote", "The owners vote " + c.name() + " out as commissioner (" + std::to_string(remove) + " of " + std::to_string(w.L.teams.size()) + ")",
                     {{"id", c.id}, {"for", remove}, {"need", need}, {"passed", true}});
        close_era(w, season, "voted_out");
        install(w, season, "the owners voted his predecessor out");
        seat_count(w, "office:votedOut");
    } else {
        league_event(w, "commissioner_vote", c.name() + " survives the owners' vote (" + std::to_string(remove) + " to remove him; " + std::to_string(need) + " needed)",
                     {{"id", c.id}, {"for", remove}, {"need", need}, {"passed", false}});
        o.approval = std::min(100.0, o.approval + A.value("survivedBonus", 12.0));
    }
}

OfficeRuling office_rule(World& w, Player& p, const std::string& kind)
{
    const Json& O = OF(w);
    LeagueOffice& o = w.office;
    if (!o.ready) office_new_league_year(w, w.year.season);
    PlayerFile& f = w.file(p.id);
    RulingInput in;
    in.kind = kind;
    in.strictness = o.current.strictness;
    in.consistency = commissioner_consistency(o.current);
    in.priorIncidents = f.leagueIncidents;
    in.pedOffence = f.pedOffences;
    const double profile = public_profile(w, p);
    in.profile = std::clamp(profile / O.at("ruling").value("profileFull", 20.0), 0.0, 1.0);
    Rng r = w.rng("ruling/" + p.id);
    const RulingOutcome out = office_ruling(O, in, r);
    f.leagueIncidents++;
    if (kind == "ped") f.pedOffences++;
    OfficeRuling rl;
    rl.day = w.today;
    rl.season = w.year.season;
    rl.playerId = p.id;
    rl.team = p.teamId;
    rl.kind = kind;
    rl.games = out.games;
    rl.fine = out.fine;
    rl.point = out.point;
    rl.expected = out.expected;
    rl.commissioner = o.current.id;
    if (out.games > 0) rl.detail = std::to_string(out.games) + "-game suspension";
    else rl.detail = "treatment programme and a $" + std::to_string(static_cast<long long>(out.fine)) + " fine";
    const Json& Q = O.at("quotes").at(kind).at(out.point >= 0.5 ? "high" : "low");
    std::vector<std::string> qs;
    for (const auto& q : Q) qs.push_back(q.get<std::string>());
    rl.quote = qs.empty() ? "" : r.pick(qs);
    // the owners' read: far from where they expected (a high-profile player counts double)
    const Json& A = O.at("approval");
    if (std::abs(out.point - out.expected) > A.value("unpopularFrom", 0.3)) {
        o.approval = std::max(0.0, o.approval - A.value("perUnpopular", 1.5) * (in.profile >= A.value("highProfile", 0.6) ? 2.0 : 1.0));
        seat_count(w, "office:unpopular");
    }
    if (!o.eras.empty()) {
        CommissionerEra& e = o.eras.back();
        e.rulings++;
        if (kind == "conduct") { e.conductRulings++; e.conductGames += out.games; }
    }
    o.rulings.push_back(rl);
    // soak: lengths by step, by strictness half
    seat_count(w, "office:rulings");
    if (kind == "conduct") {
        seat_count(w, "office:conductGames" + std::to_string(out.games));
        const std::string half = o.current.strictness >= 11 ? "Strict" : "Lenient";
        seat_count(w, "office:conduct" + half + "N");
        seat_count(w, "office:conduct" + half + "Games", out.games);
    }
    return rl;
}

void office_offseason_week(World& w)
{
    const Json& O = OF(w);
    const Json& K = O.at("rates");
    const double share = K.value("offseasonShare", 0.5);
    for (const auto& t : w.L.teams) {
        Rng r = w.rng("office/offseason/" + t.id);
        for (Player* p : w.on_team(t.id, Status::Roster)) {
            PlayerFile& f = w.file(p->id);
            if (!f.pendingIncident.empty()) continue;
            const double m = office_prof_mult(w, *p) * share;
            std::string kind;
            if (r.chance(K.value("conduct", 0.000125) * m)) kind = "conduct";
            else if (r.chance(K.value("recreational", 0.0002) * m)) kind = "recreational";
            else if (r.chance(K.value("ped", 0.000075) * m)) kind = "ped";
            seat_count(w, "office:expected", (K.value("conduct", 0.000125) + K.value("recreational", 0.0002) + K.value("ped", 0.000075)) * m);
            if (kind.empty()) continue;
            f.pendingIncident = kind;
            f.rulingDay = w.today + w.cultureData.at("league").value("investigationDays", 14);
            w.log_tx(t.id, "league_incident", p->id, kind == "conduct" ? "a minor arrest: the league investigates" : kind == "ped" ? "a failed test (performance-enhancing): the league investigates" : "a failed test (recreational): the league investigates");
            w.teams.at(t.id).incidentsThisSeason++;
            seat_count(w, "office:incidents");
            seat_count(w, "office:offseasonIncidents");
            const double prof = p->personality[static_cast<std::size_t>(w.pd.trait("professionalism"))];
            if (prof >= 18) seat_count(w, "office:incidents18");
        }
    }
}

std::vector<BallotItem> office_ballot(const World& w, std::vector<BallotItem> items)
{
    const Json& B = OF(w).at("ballot");
    const double lean = B.value("safetyLean", 0.3) * (w.office.current.strictness - 10) / 10.0;
    std::vector<std::pair<double, std::size_t>> order;
    for (std::size_t i = 0; i < items.size(); ++i) order.push_back({items[i].score + (items[i].safety ? lean : 0.0), i});
    std::stable_sort(order.begin(), order.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
    std::vector<BallotItem> out;
    for (const auto& [s, i] : order) {
        if (static_cast<int>(out.size()) >= B.value("size", 3)) break;
        BallotItem b = items[i];
        // his stance: what the triggers say, and a strict commissioner's lean on safety items
        const double v = (b.score - 0.5) + (b.safety ? lean : 0.0);
        b.stance = v >= B.value("supportFrom", 0.15) ? "supports" : v <= B.value("opposeBelow", -0.15) ? "opposes" : "neutral";
        out.push_back(b);
    }
    return out;
}

Json office_view(const World& w, int recent)
{
    const LeagueOffice& o = w.office;
    if (!o.ready) return Json::object();
    const Commissioner& c = o.current;
    Json rulings = Json::array();
    const int n = static_cast<int>(o.rulings.size());
    for (int i = n - 1; i >= std::max(0, n - recent); --i) {
        const OfficeRuling& r = o.rulings[static_cast<std::size_t>(i)];
        const Player* p = w.player(r.playerId);
        rulings.push_back({{"day", r.day}, {"season", r.season}, {"player", r.playerId}, {"name", p ? p->name() : r.playerId}, {"team", r.team},
                           {"kind", r.kind}, {"detail", r.detail}, {"games", r.games}, {"fine", r.fine}, {"quote", r.quote}});
    }
    Json eras = Json::array();
    for (const auto& e : o.eras)
        eras.push_back({{"commissioner", e.commissioner}, {"name", e.name}, {"from", e.from}, {"to", e.to}, {"ended", e.ended},
                        {"strictness", strictness_word(w, e.strictness)}, {"consistency", consistency_word(w, e.consistency)}, {"rulings", e.rulings},
                        {"meanConductGames", e.conductRulings ? static_cast<double>(e.conductGames) / e.conductRulings : 0.0}});
    const double a = o.approval;
    const std::string approval = a >= 70 ? "Strong" : a >= 50 ? "Solid" : a >= 35 ? "Mixed" : a >= 25 ? "Weak" : "Very weak";
    return {{"commissioner", {{"id", c.id}, {"name", c.name()}, {"age", c.age}, {"since", c.since},
                              {"strictness", strictness_word(w, c.strictness)}, {"consistency", consistency_word(w, commissioner_consistency(c))}}},
            {"ownersApproval", approval}, {"rulings", rulings}, {"eras", eras}};
}

} // namespace fmgmt
