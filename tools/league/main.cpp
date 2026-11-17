// League report tool (design Topics 1-2). Builds a league from data + a seed, plays a season with
// placeholder results and writes readable reports. See docs/handoffs/topics-1-2-progress.md.
//
//   league --out docs/reports --seed 2027 [--config default-32|stage4-8] [--data <dir>]
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <string>

#include "footballmgmt/season.h"
#include "reports.h"

namespace {

struct Options {
    std::string out = "docs/reports";
    std::string config = "default-32";
    std::string data;
    std::uint64_t seed = 2027;
};

void usage()
{
    std::printf("usage: league [--out DIR] [--seed N] [--config default-32|stage4-8] [--data DIR]\n");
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
        else if (a == "--teams") { const std::string t = val(); o.config = t == "8" ? "stage4-8" : "default-32"; }
        else if (a == "--data") o.data = val();
        else if (a == "--help" || a == "-h") { usage(); return 0; }
        else { std::fprintf(stderr, "unknown option %s\n", a.c_str()); usage(); return 2; }
    }
    try {
        const fmgmt::DataDir dir(o.data.empty() ? fmgmt::DataDir::default_root() : o.data);
        const fmgmt::League L = fmgmt::load_league(dir, o.config);
        fmgmt::SeasonRunner run(L, dir, o.seed);
        run.play_season();
        freport::write_season_report(o.out, L, run.history().back(), o.seed);
        const fmgmt::PlayerDefs defs = fmgmt::load_player_defs(dir);
        const fmgmt::GeneratorData gdata = fmgmt::load_generator_data(dir, defs);
        fmgmt::PlayerGenerator gen(defs, gdata);
        fmgmt::Rng drng(o.seed ^ fmgmt::Rng::hash("draft"));
        std::vector<fmgmt::GuardrailCheck> checks;
        const auto cls = gen.draft_class(L.team_count(), L.firstSeason, drng, &checks);
        freport::write_draft_report(o.out, defs, cls, checks, L.firstSeason + 1, o.seed);
        const fmgmt::DevSettings dev = fmgmt::load_dev_settings(dir, defs);
        const fmgmt::LeagueState st = fmgmt::generate_league(dir, {o.config, o.seed}, defs, gdata);
        const fmgmt::SoakResult soak = fmgmt::run_soak(dir, st, defs, gdata, dev);
        freport::write_development_report(o.out, L, soak, o.seed);
        std::printf("%s (%s, seed %llu): champion %s\n", L.name.c_str(), o.config.c_str(), static_cast<unsigned long long>(o.seed),
                    L.team(run.history().back().bracket.champion).fullName.c_str());
        std::printf("wrote %s/season.md, standings.csv, schedule.csv, draft-class.md, draft-class.csv, development.md\n", o.out.c_str());
        return 0;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "error: %s\n", e.what());
        return 1;
    }
}
