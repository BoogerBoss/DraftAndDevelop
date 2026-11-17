// League report tool (design Topics 1-2). One seed -> a whole league: rosters, staff, a season with
// placeholder results, scouting (every team's fog), the draft class and a development soak. Writes
// readable Markdown / CSV reports, the JSON export (docs/reports/json, contract in SCHEMA.md) and the
// self-contained viewer (index.html).
//
//   league --out docs/reports --seed 2027 [--config default-32|stage4-8 | --teams 32|8]
//          [--fog-teams 3] [--no-viewer] [--soak-seasons 10] [--data DIR] [--viewer-dir DIR]
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <filesystem>
#include <memory>
#include <string>

#include "footballmgmt/export.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/franchise_export.h"
#include "footballmgmt/franchise_soak.h"
#include "footballmgmt/contracts.h"
#include "footballmgmt/dates.h"
#include "franchise_reports.h"
#include "reports.h"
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
};

void usage()
{
    std::printf(
        "usage: league [--out DIR] [--seed N] [--config default-32|stage4-8] [--teams 32|8] [--fog-teams N]\n"
        "              [--no-viewer] [--soak-seasons N] [--franchise-years N] [--no-daily-checks] [--data DIR] [--viewer-dir DIR]\n"
        "  --out DIR          where reports go (default docs/reports)\n"
        "  --seed N           league seed (default 2027); same seed = same league, byte for byte\n"
        "  --config ID        league configuration in data/league/configs (default default-32)\n"
        "  --teams 32|8       shorthand for --config default-32 / stage4-8\n"
        "  --fog-teams N      teams with full per-rating fog in the export (default 3)\n"
        "  --no-viewer        skip index.html\n"
        "  --soak-seasons N   length of the development soak (default 10)\n"
        "  --franchise-years N  league years the franchise simulation runs day by day (default 10; 0 = skip)\n"
        "  --no-daily-checks  skip the roster and cap legality checks after every simulated day\n"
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
        else if (a == "--data") o.data = val();
        else if (a == "--viewer-dir") o.viewerDir = val();
        else if (a == "--help" || a == "-h") { usage(); return 0; }
        else { std::fprintf(stderr, "unknown option %s\n", a.c_str()); usage(); return 2; }
    }
    try {
        const auto t0 = std::chrono::steady_clock::now();
        const fmgmt::DataDir dir(o.data.empty() ? fmgmt::DataDir::default_root() : o.data);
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
        }
        std::printf("  wrote %s: Markdown reports, %zu JSON files (%.1f MB)%s\n", o.out.c_str(), files.size(), bytes / 1e6,
                    o.viewer ? (", index.html (" + std::to_string(html / 100000 / 10.0).substr(0, 4) + " MB)").c_str() : "");
        std::printf("  took %.1f s\n", secs);
        return fr && fr->w().invariantViolations > 0 ? 3 : 0;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
}
