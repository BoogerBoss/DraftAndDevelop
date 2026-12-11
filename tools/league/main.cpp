// League report tool (design Topics 1-2). One seed -> a whole league: rosters, staff, a season with
// placeholder results, scouting (every team's fog), the draft class and a development soak. Writes
// readable Markdown / CSV reports, the JSON export (docs/reports/json, contract in SCHEMA.md) and the
// self-contained viewer (index.html).
//
//   league --out docs/reports --seed 2027 [--config default-32|stage4-8 | --teams 32|8]
//          [--fog-teams 3] [--no-viewer] [--soak-seasons 10] [--data DIR] [--viewer-dir DIR]
#include <chrono>
#include <iostream>
#include "footballmgmt/prof.h"
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <algorithm>
#include <filesystem>
#include <map>
#include <memory>
#include <set>
#include <string>

#include "footballmgmt/export.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise_export.h"
#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/trade_review.h"
#include "franchise_reports.h"
#include "reports.h"
#include "staff_effect.h"
#include "viewer_build.h"

namespace {

struct Options {
    std::string out = "docs/reports";
    std::string config = "default-32";
    std::string data, viewerDir;
    std::uint64_t seed = 2027;
    int fogTeams = 3;
    int soakSeasons = 10;
    int franchiseYears = 10;
    bool viewer = true;
    bool checkDaily = true;
    int tradeReview = 0;   // #62: league years with the referee on (0 = off)
    bool cleanRoom = false;
    std::string rows; // test tiers: print these soak areas' rows (comma-separated; "all"), plus every FAIL
    int rebrandYear = 3;     // #23 soak (#20 register): the first team rebrands, unveiled in this year of the run (0 = none)
    std::string staffRow; int staffLevel = 0; bool staffPlaceholder = false; // #20 R3 staff-effect test: one run (tools/staff_effect.py drives it)
    bool tradeTrace = false; // #62 Part A: one league year with you on the first team; the first trade of each kind traced
};

int run_trade_trace(const fmgmt::DataDir& dir, const Options& o)
{
    fmgmt::Franchise fr(dir, fmgmt::LeagueGenOptions{o.config, o.seed});
    fmgmt::World& w = fr.w();
    w.userTeam = w.L.teams.front().id;
    std::map<std::string, std::string> traces;
    w.tradeTraces = &traces;
    fr.run_league_year();
    while (w.afterTradeDeadline) fr.advance_day(); // into the next trading window
    fr.run_until(w.today + 30);
    // an offer from you: the third-best player of the next team, your assets added until it would say yes
    {
        const std::string other = w.L.teams[1].id;
        std::vector<fmgmt::Player*> ros = w.on_team(other, fmgmt::Status::Roster);
        std::stable_sort(ros.begin(), ros.end(), [](const fmgmt::Player* a, const fmgmt::Player* b) { return a->overall > b->overall; });
        fmgmt::TradeProposal t;
        t.from = w.userTeam;
        t.to = other;
        t.toPlayers = {ros.size() > 2 ? ros[2]->id : ros.front()->id};
        fmgmt::counter_offer(w, t);
        traces["an offer from you"] = fmgmt::trace_trade(w, t, "an offer from you");
    }
    w.tradeTraces = nullptr;
    std::string md = "# #62 Part A: trades end to end (" + o.config + ", seed " + std::to_string(o.seed) + ")\n\n";
    for (const auto& [k, v] : traces) md += v + "\n";
    std::filesystem::create_directories(o.out);
    const std::string path = (std::filesystem::path(o.out) / "trade-traces.md").string();
    if (FILE* f = std::fopen(path.c_str(), "wb")) { std::fwrite(md.data(), 1, md.size(), f); std::fclose(f); }
    std::printf("trade trace: %zu traces; wrote %s\n", traces.size(), path.c_str());
    return 0;
}

// #62 trade logic review: N league years with every trade valued three ways, the groups, and acceptance curves.
int run_trade_review(const fmgmt::DataDir& dir, const Options& o)
{
    fmgmt::Franchise fr(dir, fmgmt::LeagueGenOptions{o.config, o.seed});
    fmgmt::World& w = fr.w();
    std::vector<fmgmt::TradeReviewRow> rows;
    w.tradeReview = &rows;
    if (o.cleanRoom) fmgmt::clean_room(w);
    for (int y = 0; y < o.tradeReview; ++y) fr.run_league_year();
    w.tradeReview = nullptr;
    // acceptance curves at the start of the next league year (the trading window is open)
    while (w.afterTradeDeadline) fr.advance_day(); // into the next trading window
    fr.run_until(w.today + 30);
    const std::vector<double> shares = {0.7, 0.8, 0.9, 1.0, 1.1, 1.2, 1.3};
    const auto curves = fmgmt::acceptance_curves(w, shares);
    const auto groups = fmgmt::review_groups(rows);
    const std::string NL = "\n";
    std::string md = std::string("# #62 trade review: ") + (o.cleanRoom ? "clean room" : "the league as it plays") + " (" + o.config + ", seed " + std::to_string(o.seed) + ", " +
                     std::to_string(o.tradeReview) + " league years)" + NL + NL;
    md += "Every executed two-team trade, each side valued three ways: its own view; its own weights and philosophy with true ratings (fog off); "
          "true ratings with a neutral GM on Retool. As get / give: fog = own - fog-off, opinion = fog-off - true, logic = true against even. "
          "Flag: the logic past +/- 5 % over 30+ sides, more than two standard errors from even." + NL + NL;
    md += fmgmt::review_table(groups);
    md += NL + "## Acceptance curves" + NL + NL + "The answering team's acceptance (own view) of picks worth this share of the player's true value to it." + NL + NL + "| Group |";
    for (double s : shares) md += " " + std::to_string(static_cast<int>(s * 100 + 0.5)) + " % |";
    md += NL + "|---|";
    for (std::size_t i = 0; i < shares.size(); ++i) md += "---|";
    md += NL;
    for (const auto& [k, m] : curves) {
        md += "| " + k + " |";
        for (double s : shares) {
            const auto it = m.find(s);
            md += it == m.end() ? " - |" : " " + std::to_string(static_cast<int>(it->second * 100 + 0.5)) + " % |";
        }
        md += NL;
    }
    // round trips: buy at the asking price, sell at once elsewhere
    md += NL + "## Round trips" + NL + NL + "Buy a player at his team's asking price plus the margin, sell him at once to another team at its value less the margin." + NL + NL +
          "| Group | Pairs | Mean profit | Share that profit |" + NL + "|---|---|---|---|" + NL;
    for (const auto& [k, r] : fmgmt::round_trips(w)) {
        char b[160];
        std::snprintf(b, sizeof b, "| %s | %d | %+.1f %% | %.0f %% |", k.c_str(), r.n, 100.0 * (std::exp(r.meanLog) - 1.0), 100.0 * r.profitShare);
        md += b + NL;
    }
    std::filesystem::create_directories(o.out);
    const std::string path = (std::filesystem::path(o.out) / (o.cleanRoom ? "trade-review-clean-room.md" : "trade-review.md")).string();
    if (FILE* f = std::fopen(path.c_str(), "wb")) { std::fwrite(md.data(), 1, md.size(), f); std::fclose(f); }
    int flagged = 0;
    for (const auto& g : groups) flagged += g.flagged;
    std::printf("trade review: %zu trade sides, %d groups flagged; wrote %s\n", rows.size(), flagged, path.c_str());
    return 0;
}

void usage()
{
    std::printf(
        "usage: league [--out DIR] [--seed N] [--config default-32|stage4-8] [--teams 32|8] [--fog-teams N]\n"
        "              [--no-viewer] [--soak-seasons N] [--franchise-years N] [--no-daily-checks] [--rows A,B]\n"
        "              [--data DIR] [--viewer-dir DIR] [--rebrand-year N]\n"
        "  --staff-effect ROW LEVEL  #20 R3: one run with the first team's ROW staff (hc oc dc pos med st scout) held at LEVEL\n"
        "                     for --soak-seasons league years; one JSON line a year (tools/staff_effect.py pairs 5 vs 15)\n"
        "  --rebrand-year N   the franchise run's first team rebrands, unveiled in year N (default 3; 0 = none; #23 soak)\n"
        "  --out DIR         where reports go (default docs/reports)\n"
        "  --seed N           league seed (default 2027); same seed = same league, byte for byte\n"
        "  --config ID        league configuration in data/league/configs (default default-32)\n"
        "  --teams 32|8       shorthand for --config default-32 / stage4-8\n"
        "  --fog-teams N      teams with full per-rating fog in the export (default 3)\n"
        "  --no-viewer        skip index.html\n"
        "  --soak-seasons N   length of the development soak (default 10)\n"
        "  --franchise-years N  league years the franchise simulation runs day by day (default 10; 0 = skip)\n"
        "  --no-daily-checks  skip the roster and cap legality checks after every simulated day\n"
        "  --rows A,B         print the franchise soak's rows in these areas (e.g. committee,schemes; all = every row),\n"
        "                     plus every FAIL in any area\n"
        "  --trade-review N   #62: N league years with every trade valued three ways (fog, opinion, logic), acceptance\n"
        "                     curves, written to DIR/trade-review.md; --clean-room: fog off, every GM neutral on Retool\n"
        "Exit code 3: the franchise run broke a roster or cap rule on some day (listed in franchise/soak.md).\n");
}

// Removes the JSON files a previous run wrote (only *.json under json/ and json/knowledge/), so a
// smaller league never leaves stale team files behind. SCHEMA.md and anything else stay.
void clear_old_json(const std::filesystem::path& jsonDir)
{
    namespace fs = std::filesystem;
    for (const auto& sub : {jsonDir, jsonDir / "knowledge"}) {
        if (!fs::exists(sub)) continue;
        for (const auto& e : fs::directory_iterator(sub))
            if (e.is_regular_file() && e.path().extension() == ".json") fs::remove(e.path());
    }
}

} // namespace

int main(int argc, char** argv)
{
    Options o;
    for (int i = 1; i < argc; ++i) {
        const std::string a = argv[i];
        auto val = [&]() -> std::string {
            if (i + 1 >= argc) { std::fprintf(stderr, "%s needs a value\n", a.c_str()); std::exit(2); }
            return argv[++i];
        };
        if (a == "--out") o.out = val();
        else if (a == "--seed") o.seed = std::strtoull(val().c_str(), nullptr, 10);
        else if (a == "--config") o.config = val();
        else if (a == "--teams") {
            const std::string t = val();
            if (t == "8") o.config = "stage4-8";
            else if (t == "32") o.config = "default-32";
            else { std::fprintf(stderr, "--teams must be 32 or 8\n"); return 2; }
        }
        else if (a == "--fog-teams") o.fogTeams = std::atoi(val().c_str());
        else if (a == "--soak-seasons") o.soakSeasons = std::atoi(val().c_str());
        else if (a == "--franchise-years") o.franchiseYears = std::atoi(val().c_str());
        else if (a == "--no-viewer") o.viewer = false;
        else if (a == "--no-daily-checks") o.checkDaily = false;
        else if (a == "--rows") o.rows = val();
        else if (a == "--data") o.data = val();
        else if (a == "--viewer-dir") o.viewerDir = val();
        else if (a == "--trade-review") o.tradeReview = std::atoi(val().c_str());
        else if (a == "--clean-room") o.cleanRoom = true;
        else if (a == "--trade-trace") o.tradeTrace = true;
        else if (a == "--rebrand-year") o.rebrandYear = std::atoi(val().c_str());
        else if (a == "--staff-placeholder") o.staffPlaceholder = true; // the staff test on the strength formula, not the sim
        else if (a == "--staff-effect") { o.staffRow = val(); o.staffLevel = std::atoi(val().c_str()); }
        else if (a == "--help" || a == "-h") { usage(); return 0; }
        else { std::fprintf(stderr, "unknown option %s\n", a.c_str()); usage(); return 2; }
    }
    try {
        const auto t0 = std::chrono::steady_clock::now();
        const fmgmt::DataDir dir(o.data.empty() ? fmgmt::DataDir::default_root() : o.data);
        if (o.tradeReview > 0) return run_trade_review(dir, o);
        if (o.tradeTrace) return run_trade_trace(dir, o);
        if (!o.staffRow.empty()) return run_staff_effect(dir, o.config, o.seed, o.staffRow, o.staffLevel, o.soakSeasons, !o.staffPlaceholder);
        fmgmt::ReportOptions ro;
        ro.config = o.config;
        ro.seed = o.seed;
        ro.fogTeams = o.fogTeams;
        ro.soakSeasons = o.soakSeasons;
        const fmgmt::LeagueReport r = fmgmt::build_league_report(dir, ro);
        auto files = fmgmt::export_json(r);
        // the franchise simulation (Topics 3-6): the same league, lived day by day
        std::unique_ptr<fmgmt::Franchise> fr;
        fmgmt::FranchiseRun run{o.config, o.seed, o.franchiseYears};
        if (o.franchiseYears > 0) {
            fr = std::make_unique<fmgmt::Franchise>(dir, fmgmt::LeagueGenOptions{o.config, o.seed});
            fr->w().you.proxy = true; // #16 soak: a scripted you goes through the job market (never takes a seat)
            if (o.rebrandYear > 0) { // #23 soak: a rebrand in year N (history continuous, fans recover, merchandise bump)
                fr->w().brand.soakSeason = fr->w().year.season + o.rebrandYear - 1;
                fr->w().brand.soakTeam = fr->w().L.teams.front().id;
            }
            long long days = 0, bad = 0;
            std::vector<std::string> samples;
            auto check = [&](const fmgmt::World& w) {
                ++days;
                auto v = fmgmt::check_rosters(w);
                for (auto& x : fmgmt::check_contracts(w)) v.push_back(std::move(x));
                if (v.empty()) return;
                ++bad;
                for (std::size_t i = 0; i < v.size() && samples.size() < 20; ++i) samples.push_back(fmgmt::iso_date(w.today) + ": " + v[i]);
            };
            for (int y = 0; y < o.franchiseYears; ++y) {
                if (o.checkDaily) fr->run_league_year(check);
                else fr->run_league_year();
            }
            fr->w().invariantDays = days;
            fr->w().invariantViolations = bad;
            fr->w().invariantSamples = samples;
            fmgmt::build_all_depth_charts(fr->w()); // charts for the rosters as of the export date
            for (auto& [k, v] : fmgmt::export_franchise(fr->w(), run)) files[k] = std::move(v);
        }
        const std::filesystem::path jsonDir = std::filesystem::path(o.out) / "json";
        clear_old_json(jsonDir);
        const std::size_t bytes = fmgmt::write_json_files(jsonDir.string(), files);
        freport::write_all_reports(o.out, r, dir, o.viewer);
        if (fr) freport::write_franchise_reports(o.out, fr->w(), run);
        std::size_t html = 0;
        if (o.viewer) {
#ifdef FLEAGUE_VIEWER_DIR
            const std::string vdir = o.viewerDir.empty() ? std::string(FLEAGUE_VIEWER_DIR) : o.viewerDir;
#else
            const std::string vdir = o.viewerDir.empty() ? std::string("tools/league/viewer") : o.viewerDir;
#endif
            html = freport::build_viewer(vdir, files, (std::filesystem::path(o.out) / "index.html").string());
        }
        const auto& L = r.state.league;
        int fails = 0;
        for (const auto& s : r.soak.sanity) fails += !s.pass;
        const double secs = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
        std::printf("%s (%s, seed %llu)\n", L.name.c_str(), L.configId.c_str(), static_cast<unsigned long long>(o.seed));
        std::printf("  %d teams, %zu players, %zu staff, %zu prospects; champion %s\n", L.team_count(), r.state.players.size(), r.state.staff.size(),
                    r.state.draft_class().size(), L.team(r.season.bracket.champion).fullName.c_str());
        std::printf("  development soak: %zu seasons, %zu sanity checks, %d failed\n", r.soak.seasons.size(), r.soak.sanity.size(), fails);
        int soakFails = 0;
        if (fr) {
            const auto checks = fmgmt::franchise_sanity(fr->w());
            for (const auto& c : checks) soakFails += c.verdict == "FAIL";
            std::printf("  franchise: %d league year(s) day by day, %zu transactions; %lld days checked, %lld with a violation; %zu sanity checks, %d FAIL\n",
                        o.franchiseYears, fr->w().log.size(), fr->w().invariantDays, fr->w().invariantViolations, checks.size(), soakFails);
            if (!o.rows.empty()) {
                std::set<std::string> want;
                for (std::size_t a = 0; a <= o.rows.size();) {
                    const std::size_t b = std::min(o.rows.find(',', a), o.rows.size());
                    if (b > a) want.insert(o.rows.substr(a, b - a));
                    a = b + 1;
                }
                for (const auto& c : checks)
                    if (want.count("all") || want.count(c.group) || c.verdict == "FAIL") {
                        const std::string v = c.verdict == "ok" ? c.verdict : "**" + c.verdict + "**";
                        std::printf("  | %s | %s | %.2f | %s | %s |\n", c.group.c_str(), c.check.c_str(), c.value, c.target.c_str(), v.c_str());
                    }
            }
        }
        std::printf("  wrote %s: Markdown reports, %zu JSON files (%.1f MB)%s\n", o.out.c_str(), files.size(), bytes / 1e6,
                    o.viewer ? (", index.html (" + std::to_string(html / 100000 / 10.0).substr(0, 4) + " MB)").c_str() : "");
        std::printf("  took %.1f s\n", secs);
        if (fmgmt::prof::on()) { std::fflush(stdout); fmgmt::prof::report(std::cout, 80); } // #46: FMGMT_PROFILE=1
        return fr && fr->w().invariantViolations > 0 ? 3 : 0;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
}
