#include "footballmgmt/analytics.h"
#include "footballmgmt/world.h"
#include "footballmgmt/schemes.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/knowledge.h"
#include "footballmgmt/valuation.h"
#include "footballmgmt/news.h"
#include "footballmgmt/av_soak.h"

#include <algorithm>
#include <cmath>

#include "footballmgmt/soak.h"

namespace fmgmt {

const char* to_string(Reserve r)
{
    switch (r) {
    case Reserve::None: return "none";
    case Reserve::IR: return "injured_reserve";
    case Reserve::PUP: return "pup";
    case Reserve::NFI: return "nfi";
    case Reserve::Suspended: return "suspended";
    case Reserve::Exempt: return "exempt";
    case Reserve::DidNotReport: return "did_not_report";
    case Reserve::Retired: return "reserve_retired";
    }
    return "?";
}

SeasonLine& PlayerFile::line(int season, const std::string& teamId)
{
    for (auto& s : seasons)
        if (s.season == season) {
            if (!teamId.empty()) s.teamId = teamId;
            return s;
        }
    SeasonLine s;
    s.season = season;
    s.teamId = teamId;
    seasons.push_back(s);
    return seasons.back();
}

const SeasonLine* PlayerFile::line_of(int season) const
{
    for (const auto& s : seasons)
        if (s.season == season) return &s;
    return nullptr;
}

RosterPolicy load_roster_policy(const DataDir& dir)
{
    const Json j = dir.load("roster/policy.json");
    Problems p("roster/policy.json");
    RosterPolicy r;
    const Json& v = j.at("value");
    r.headroom = get_num(v, "headroom", p);
    r.agePenalty = get_num(v, "agePenalty", p);
    r.ageFrom = get_num(v, "ageFrom", p);
    r.valueNoiseSd = get_num(v, "valueNoiseSd", p);
    if (v.contains("riskQuantile")) {
        const Json& q = v.at("riskQuantile");
        r.riskCautious = q.value("cautious", 0.25);
        r.riskBalanced = q.value("balanced", 0.32);
        r.riskAggressive = q.value("aggressive", 0.40);
    }
    const Json afg = v.value("ageFromByGroup", Json::object());
    for (auto it = afg.begin(); it != afg.end(); ++it) r.ageFromByGroup[it.key()] = it.value();
    for (const auto& x : v.value("rookieKeepByRound", Json::array())) r.rookieKeepByRound.push_back(x.get<double>());
    r.udfaKeep = v.value("udfaKeep", 0.0);
    if (v.contains("cost")) {
        r.costPerMillion = v.at("cost").value("perMillion", 0.0);
        r.costRuthless = v.at("cost").value("ruthless", 0.0);
        r.costWinNow = v.at("cost").value("winNow", 0.0);
        r.costFreeRoomShare = v.at("cost").value("freeRoomShare", 0.1);
        r.costMinTight = v.at("cost").value("minTight", 0.1);
    }
    for (auto it = j.at("minimumByGroup").begin(); it != j.at("minimumByGroup").end(); ++it) r.minimumByGroup[it.key()] = it.value();
    for (auto it = j.at("specialists").begin(); it != j.at("specialists").end(); ++it) r.specialists[it.key()] = it.value();
    r.claimMargin = get_num(j, "claimMargin", p);
    r.psVeteranMargin = get_num(j, "practiceSquadVeteranMargin", p);
    r.poachMargin = get_num(j, "poachMargin", p);
    r.poachChancePerWeek = get_num(j, "poachChancePerWeek", p);
    r.elevateWhenShort = get_bool(j, "elevateWhenShort", p);
    r.irWhenOutGames = get_int(j, "irWhenOutGames", p);
    r.futuresPerTeam = get_int(j, "futuresPerTeam", p);
    r.offseasonFillTo = get_int(j, "offseasonFillTo", p);
    if (j.contains("udfaPool")) {
        r.udfaPoolPerTeam = j.at("udfaPool").value("perTeam", 0);
        r.udfaPoolMean = j.at("udfaPool").value("mean", 52.0);
        r.udfaPoolSd = j.at("udfaPool").value("sd", 4.0);
    }
    r.inSeasonSignMinimumValue = get_num(j, "inSeasonSignMinimumValue", p);
    r.offseasonFloor = j.contains("offseasonFloor") ? j.at("offseasonFloor").get<int>() : 70;
    r.cover = j.contains("cover") ? j.at("cover") : Json::object();
    const Json& inj = j.at("placeholderInjuries");
    r.injuriesPerTeamPerGame = get_num(inj, "perTeamPerGame", p);
    for (const auto& x : inj.at("gamesOut")) r.injuryGamesOut.push_back({x[0].get<int>(), x[1].get<double>()});
    if (r.injuryGamesOut.empty()) p.add("placeholderInjuries.gamesOut is empty");
    p.throw_if_any();
    return r;
}

namespace {
std::uint64_t worldSerials = 0;
}

void World::new_serial() { serial = ++worldSerials; }

World::World(const DataDir& d, LeagueState state, const PlayerDefs& defs, const GeneratorData& g)
    : dir(d), st(std::move(state)), pd(defs), gen(g), L(st.league), rules(st.league.rules), policy(load_roster_policy(d)), sd(load_staff_defs(d)),
      depthData(load_depth_data(d)), schemes(load_scheme_data(d)), figures(load_contract_figures(d)), market(load_market_data(d)), draftData(load_draft_data(d)), fog(load_fog_settings(d, defs)), dev(load_dev_settings(d, defs)),
      yearData(load_year_data(d)), placeholder(load_placeholder_model(d)), tiebreakers(load_tiebreakers(d)), seed(st.seed)
{
    new_serial();
    reindex();
    negotiationData = d.load("contracts/negotiation.json");
    reputationData = d.load("contracts/reputation.json");
    faData = d.load("contracts/free_agency.json");
    tradeData = d.load("trades/trades.json");
    positionMoves = d.load("ai/position_moves.json");
    valuationData = d.load("ai/valuation.json");
    structureData = d.load("contracts/structure.json");
    reasonData = d.load("ai/reasons.json");
    practiceData = d.load("practice/practice.json");
    healthData = d.load("health/health.json");
    traitData = d.load("staff/traits.json");
    facilityData = d.load("facilities/facilities.json");
    moodData = d.load("locker/mood.json");
    roomData = d.load("locker/room.json");
    cultureData = d.load("locker/culture.json");
    storyData = d.load("story/story.json");
    ownerData = d.load("owner/owner.json");
    ladders = d.exists("display/ladders.json") ? d.load("display/ladders.json") : Json::object(); // #24
    businessData = d.load("business/business.json");
    analytics_load(*this); // #14 Part B
    for (const auto& t : L.teams) {
        TeamFile tf;
        tf.id = t.id;
        tf.reputation.credibility = negotiationData.at("promises").at("startCredibility");
        teams[t.id] = tf;
    }
    for (auto& p : st.players) {
        PlayerFile& f = files[p.id];
        f.id = p.id;
        f.ipp = p.college == gen.internationalPathway;
        if (p.status == Status::DraftProspect) p.classYear = st.season;
        // a generated veteran's service: years in the league (rookies none)
        f.accrued = f.credited = std::max(0, p.yearsPro);
        if (p.status == Status::Roster || p.status == Status::PracticeSquad) {
            f.draftedBy = p.yearsWithTeam >= p.yearsPro ? p.teamId : "";
            f.draftYear = st.season - p.yearsPro;
        }
    }
}

void World::reindex()
{
    idx_.clear();
    for (std::size_t i = 0; i < st.players.size(); ++i) idx_[st.players[i].id] = i;
}

Player* World::player(const std::string& id)
{
    auto it = idx_.find(id);
    return it == idx_.end() ? nullptr : &st.players[it->second];
}

const Player* World::player(const std::string& id) const
{
    auto it = idx_.find(id);
    return it == idx_.end() ? nullptr : &st.players[it->second];
}

PlayerFile& World::file(const std::string& id)
{
    PlayerFile& f = files[id];
    if (f.id.empty()) {
        f.id = id;
        if (const Player* p = player(id)) f.ipp = p->college == gen.internationalPathway;
    }
    return f;
}

std::vector<Player*> World::on_team(const std::string& teamId, Status s)
{
    std::vector<Player*> out;
    for (auto& p : st.players)
        if (p.status == s && p.teamId == teamId) out.push_back(&p); // the status first: a cheap check that drops the retired and free agents
    return out;
}

namespace {
struct HeldRosters { const World* w = nullptr; std::map<std::pair<std::string, int>, std::vector<const Player*>> memo; };
thread_local HeldRosters* t_heldRosters = nullptr;
} // namespace

RosterHold::RosterHold(const World& w) : owner(t_heldRosters == nullptr)
{
    if (owner) t_heldRosters = new HeldRosters{&w, {}};
}

RosterHold::~RosterHold()
{
    if (!owner) return;
    delete t_heldRosters;
    t_heldRosters = nullptr;
}

std::vector<const Player*> World::on_team(const std::string& teamId, Status s) const
{
    if (t_heldRosters && t_heldRosters->w == this) {
        const auto key = std::make_pair(teamId, static_cast<int>(s));
        auto it = t_heldRosters->memo.find(key);
        if (it == t_heldRosters->memo.end()) {
            std::vector<const Player*> out;
            for (const auto& p : st.players)
                if (p.status == s && p.teamId == teamId) out.push_back(&p);
            it = t_heldRosters->memo.emplace(key, std::move(out)).first;
        }
        return it->second;
    }
    std::vector<const Player*> out;
    for (const auto& p : st.players)
        if (p.status == s && p.teamId == teamId) out.push_back(&p); // the status first: a cheap check that drops the retired and free agents
    return out;
}

int World::count(const std::string& teamId, Status s) const
{
    if (t_heldRosters && t_heldRosters->w == this) return static_cast<int>(on_team(teamId, s).size());
    int n = 0;
    for (const auto& p : st.players) n += p.status == s && p.teamId == teamId;
    return n;
}

bool World::injured(const Player& p) const
{
    auto it = files.find(p.id);
    return it != files.end() && ((it->second.injuryGames > 0 && !it->second.playingThrough) || it->second.suspendedGames > 0); // MG26: playing through a knock; MG29: suspended players are unavailable too
}

double World::cap_tightness(const std::string& team) const
{
    auto it = roomCache.find(team);
    if (it == roomCache.end() || it->second.first != today) {
        const int s = cap_season(*this);
        const Money lim = cap_limit(*this, team, s);
        const double share = lim > 0 ? static_cast<double>(cap_room(*this, team, s)) / static_cast<double>(lim) : 0.0;
        const double t = std::clamp(1.0 - share / std::max(0.01, policy.costFreeRoomShare), policy.costMinTight, 1.0);
        it = roomCache.insert_or_assign(team, std::make_pair(today, t)).first;
    }
    return it->second.second;
}

double World::value(const Player& p, const std::string& byTeam) const
{
    const auto af = policy.ageFromByGroup.find(p.group);
    const double ageFrom = af == policy.ageFromByGroup.end() ? policy.ageFrom : af->second;
    // FS8 (#25, #36): a team reads its beliefs, never the truth (the league's view, byTeam "", is the truth)
    // Answers (#9 section 3): read at the GM's quantile of the band, so a player a team barely knows is read lower
    double v;
    if (byTeam.empty() || !teams.count(byTeam)) {
        const Belief b = risk_read(*this, byTeam, p);
        v = b.overall + policy.headroom * std::max(0.0, b.potential - b.overall) - policy.agePenalty * std::max(0.0, p.age - ageFrom);
    } else
        // AV2 (#9 sections 1-3, one valuation for everyone): a team reads the player over its GM's horizon from its own
        // projection at its risk quantile (growth, decline and scheme fit inside), counted by the chance to keep him
        v = horizon_overall(*this, byTeam, p) - valuationData.at("value").value("worldAgePenalty", 0.0) * policy.agePenalty * std::max(0.0, p.age - ageFrom);
    // scheme fit (Topic 4 #1, MG24) is inside the projection for a team (projection.cpp, x schemes.fitWeight)
    // value for money (MG24T): what cutting him would save beyond a minimum-salary replacement
    if (policy.costPerMillion > 0 && !byTeam.empty() && p.teamId == byTeam)
        if (auto c = contracts.find(p.id); c != contracts.end() && c->second.teamId == byTeam) {
            const Money excess = release_saving(*this, p.id) - minimum_salary(*this, 0, cap_season(*this));
            if (excess > 0) {
                const Philosophy& ph = teams.at(byTeam).philosophy;
                const double f = std::max(0.2, 1.0 + policy.costRuthless * (ph.get("ruthless") - 10) - policy.costWinNow * (ph.get("win_now") - 10));
                // per million in base-season dollars (#183): the cap grows with league revenue, so a fixed
                // per-dollar charge tripled as the cap tripled and teams stopped paying their good players
                const int s = cap_season(*this);
                const double toBase = static_cast<double>(league_cap(*this, figures.baseSeason)) / static_cast<double>(std::max<Money>(1, league_cap(*this, s)));
                v -= policy.costPerMillion * f * cap_tightness(byTeam) * static_cast<double>(excess) / 1e6 * toBase;
            }
        }
    // a team keeps the rookies it just drafted (or signed undrafted) through their first season
    if (p.yearsPro == 0 && !byTeam.empty() && p.teamId == byTeam && p.status != Status::DraftProspect)
        if (auto f = files.find(p.id); f != files.end()) {
            if (f->second.draftRound >= 1 && f->second.draftRound <= static_cast<int>(policy.rookieKeepByRound.size()))
                v += policy.rookieKeepByRound[static_cast<std::size_t>(f->second.draftRound - 1)];
            else if (f->second.draftRound == 0) v += policy.udfaKeep;
        }
    return v; // FS8: teams read players differently through their own knowledge (the old staff-noise placeholder is gone)
}

Rng World::rng(const std::string& purpose) const
{
    return Rng(seed ^ Rng::hash(purpose + "@" + std::to_string(today)), Rng::hash(purpose) | 1u);
}

bool World::regular_or_playoffs() const
{
    const std::string p = part();
    return p == "regular" || p == "playoffs";
}

int World::current_week() const { return year.week_of(today); }

int World::upcoming_draft_year() const { return today <= year.day_of("draft_day3") ? year.season : year.season + 1; }

bool World::offseason_roster() const { return today < year.day_of("cutdown") || today >= year.day_of("season_end"); }

void World::log_tx(const std::string& team, const std::string& kind, const std::string& playerId, const std::string& detail, const std::string& other)
{
    log.push_back({today, team, kind, playerId, detail, other, "", "", "", ""});
    describe_transaction(*this, log.back()); // AV8: the reason, the decider, the lean and the public line
    // AV7: a player in at a group fills that group's need for the week
    if (!team.empty() && !playerId.empty() && (kind == "sign" || kind == "claim" || kind == "trade_acquire" || kind == "promote"))
        if (const Player* p = player(playerId)) {
            // AV9 soak: a second player in at a group within the week, in season, while the group wasn't short of
            // healthy players (replacing two who got hurt is not a double fill)
            if (auto it = needFilled.find(team + "|" + p->group); it != needFilled.end() && today - it->second < 7 && regular_or_playoffs() && kind != "promote") {
                int have = 0;
                for (const Player* q : on_team(team, Status::Roster)) have += q->group == p->group && q->id != p->id && !injured(*q);
                const auto mn = policy.minimumByGroup.find(p->group);
                if (mn == policy.minimumByGroup.end() || have >= mn->second) av_double_fill(*this);
            }
            needFilled[team + "|" + p->group] = today;
        }
}

} // namespace fmgmt
