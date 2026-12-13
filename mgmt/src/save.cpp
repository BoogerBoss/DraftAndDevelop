// M1: whole-World saves. A save is the session's header (JSON: options, where the season stands) and a binary
// snapshot of the World, the sim engine's box scores and season totals, and the session's own state; loading reads
// it back in seconds instead of replaying every day since the league began. Older replay saves still load.
#include <cstdint>
#include <cstring>
#include <fstream>
#include <sstream>

#include "save_io_headers.inc"
#include "save_io.h"

namespace fmgmt::saveio {
#include "save_io_gen.inc"

// SimEngine's saved part (the rest is the session's wiring)
template <>
struct Io<SimEngine> {
    template <class A>
    static void run(A& a, SimEngine& e)
    {
        io(a, e.boxes);
        io(a, e.seasonStats);
        io(a, e.seconds);
        io(a, e.gamesPlayed);
    }
};
} // namespace fmgmt::saveio

namespace fmgmt {

namespace {
constexpr char kMagic[8] = {'F', 'M', 'S', 'N', 'A', 'P', '0', '1'};
} // namespace

const char* save_schema() { return saveio::kSaveSchema; }

struct SessionSnapshot {
    template <class A>
    static void body(A& a, GameSession& s)
    {
        using saveio::io;
        io(a, s.w());
        io(a, s.engine_);
        io(a, s.team_);
        io(a, s.stop_);
        io(a, s.todos_);
        io(a, s.offers_);
        io(a, s.staffLog_);
        io(a, s.delegated_);
        io(a, s.coverKept_);
        io(a, s.seatTeam_);
        io(a, s.keepDepth_);
        io(a, s.keepActives_);
        io(a, s.hurt_);
        io(a, s.logCursor_);
        io(a, s.timelineCursor_);
        io(a, s.followCursor_);
        io(a, s.holesSeen_);
        io(a, s.floorSeason_);
        io(a, s.nextTodo_);
        io(a, s.nextOffer_);
        io(a, s.plan_);
        io(a, s.planRecords_);
        io(a, s.faBids_);
        io(a, s.faOutcomes_);
        io(a, s.oneTime_);
        io(a, s.last_sim);
        io(a, s.journal_);
    }

    // The caches that key on the World's serial or the day start cold after a save, in the saved game as in the
    // loaded one, so the two go on the same.
    static void cold(World& w)
    {
        w.new_serial();
        w.roomCache.clear();
        w.top51Cache.clear();
        w.tierRef.clear();
        w.tierTruthCache.clear();
    }

    // M6: the World alone, hashed: a speed-up's check that the same seed makes the same league (the engine's box
    // scores are left out: runs of one seed were seen to differ there while their Worlds matched field for field)
    static std::uint64_t digest(GameSession& s)
    {
        cold(s.w());
        saveio::SaveWriter wr;
        saveio::io(wr, s.w());
        return Rng::hash(wr.out);
    }

    static std::string write(GameSession& s, const Json& header)
    {
        cold(s.w());
        saveio::SaveWriter wr;
        wr.out.append(kMagic, sizeof kMagic);
        std::string h = header.dump();
        saveio::io(wr, h);
        std::string schema = saveio::kSaveSchema;
        saveio::io(wr, schema);
        body(wr, s);
        return std::move(wr.out);
    }

    static std::unique_ptr<GameSession> read(const std::string& bytes, std::string& error, const DataDir& dir)
    {
        saveio::SaveReader rd(bytes, sizeof kMagic);
        std::string h, schema;
        saveio::io(rd, h);
        saveio::io(rd, schema);
        if (schema != saveio::kSaveSchema) {
            error = "a save from another version of the game (its league data has a different shape)";
            return nullptr;
        }
        const Json header = Json::parse(h);
        const Json& o = header.at("options");
        SessionOptions so;
        so.config = o.value("config", so.config);
        so.seed = std::stoull(o.value("seed", std::string("2027")));
        so.team = o.value("team", "");
        so.simGames = o.value("simGames", true);
        so.fast = o.value("fast", true);
        so.offerDays = o.value("offerDays", so.offerDays);
        so.build = o.value("build", Json());
        std::unique_ptr<GameSession> s(new GameSession(so, dir, GameSession::LoadTag{}));
        body(rd, *s);
        if (rd.pos != bytes.size()) {
            error = "the save is damaged (bytes left over)";
            return nullptr;
        }
        World& w = s->w();
        w.reindex();
        cold(w);
        s->wire();
        return s;
    }
};

bool is_snapshot_save(const std::string& bytes) { return bytes.size() >= sizeof kMagic && std::memcmp(bytes.data(), kMagic, sizeof kMagic) == 0; }

Json snapshot_header(const std::string& bytes)
{
    saveio::SaveReader rd(bytes, sizeof kMagic);
    std::string h;
    saveio::io(rd, h);
    return Json::parse(h);
}

std::string snapshot_write(GameSession& s, const Json& header) { return SessionSnapshot::write(s, header); }
std::uint64_t world_digest(GameSession& s) { return SessionSnapshot::digest(s); }

std::unique_ptr<GameSession> snapshot_read(const std::string& bytes, std::string& error, const DataDir& dir)
{
    try {
        return SessionSnapshot::read(bytes, error, dir);
    } catch (const std::exception& e) {
        error = std::string("the save couldn't be read: ") + e.what();
        return nullptr;
    }
}

std::vector<std::pair<std::string, std::size_t>> snapshot_sizes(World& w)
{
    std::vector<std::pair<std::string, std::size_t>> out;
    auto size = [&](const char* name, auto& v) {
        saveio::SaveWriter wr;
        saveio::io(wr, v);
        out.emplace_back(name, wr.out.size());
    };
    saveio::each_world_field(w, size);
    std::sort(out.begin(), out.end(), [](const auto& a, const auto& b) { return a.second > b.second; });
    return out;
}

std::vector<std::string> snapshot_diff(World& a, World& b)
{
    std::map<std::string, std::string> bytesA;
    auto keepA = [&](const char* name, auto& v) {
        saveio::SaveWriter wr;
        saveio::io(wr, v);
        bytesA[name] = std::move(wr.out);
    };
    saveio::each_world_field(a, keepA);
    saveio::each_world_static(a, keepA);
    std::vector<std::string> out;
    auto cmpB = [&](const char* name, auto& v) {
        saveio::SaveWriter wr;
        saveio::io(wr, v);
        if (bytesA[name] != wr.out) out.push_back(name);
    };
    saveio::each_world_field(b, cmpB);
    saveio::each_world_static(b, cmpB);
    // the first few people and files that differ, field by field
    auto fields = [](auto& x, auto& y) {
        std::map<std::string, std::string> fa;
        saveio::each_field(x, [&](const char* n, auto& v) { saveio::SaveWriter wr; saveio::io(wr, v); fa[n] = std::move(wr.out); });
        std::string d;
        saveio::each_field(y, [&](const char* n, auto& v) { saveio::SaveWriter wr; saveio::io(wr, v); if (fa[n] != wr.out) d += std::string(n) + ","; });
        return d;
    };
    int shown = 0;
    for (std::size_t i = 0; i < std::min(a.st.players.size(), b.st.players.size()) && shown < 6; ++i)
        if (const std::string d = fields(a.st.players[i], b.st.players[i]); !d.empty()) { out.push_back("player " + a.st.players[i].id + ":" + d); ++shown; }
    shown = 0;
    for (auto& [id, f] : a.files)
        if (auto it = b.files.find(id); it != b.files.end() && shown < 6)
            if (const std::string d = fields(f, it->second); !d.empty()) { out.push_back("file " + id + ":" + d); ++shown; }
    shown = 0;
    for (auto& [id, t] : a.teams)
        if (auto it = b.teams.find(id); it != b.teams.end() && shown < 4)
            if (const std::string d = fields(t, it->second); !d.empty()) { out.push_back("team " + id + ":" + d); ++shown; }
    return out;
}

} // namespace fmgmt
