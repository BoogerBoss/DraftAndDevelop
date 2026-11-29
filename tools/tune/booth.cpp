// --booth N [--booth-why]: N AI-vs-AI games called by the commentary booth (#110 part C). Prints the first game as
// a broadcast (each snap's situation, then the booth's lines with the speaker and when they're said; --booth-why adds
// the rule that won and the facts it matched), then the checks over all N: talk share, room for the crowd, variety,
// and the win-probability stand-in's calibration. Names are made up for reading (two lists, by team and slot).
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>
#include <string>
#include <vector>

#include "footballcall/broadcast.h"

using namespace fsim;
using namespace fcall;

namespace {
const char* const kFirst[] = {"Marcus", "Dell", "Terrell", "Jalen", "Danny", "Andre", "Cole", "Isaiah", "Tavon", "Malik", "Brent", "Quincy",
                              "Ray", "Devin", "Owen", "Caleb", "Trey", "Nate", "Elijah", "Grant", "Hollis", "Javon", "Kendall", "Luis",
                              "Mason", "Nico", "Pierce", "Rashad", "Silas", "Tobias", "Wade", "Xavier"};
const char* const kLast[] = {"Dellane", "Okafor", "Whitcomb", "Ruiz", "Kessler", "Brandt", "Mercer", "Pryce", "Halvorsen", "Abernathy", "Boateng", "Castellano", "Driscoll", "Esposito", "Fairweather", "Gunderson", "Hightower", "Ingram", "Jankowski", "Kowalczyk", "Lindqvist", "Marchetti", "Nwosu", "Oyelaran", "Pemberton", "Quarles", "Rasmussen", "Sorensen", "Thibodeaux", "Underwood", "Vasquez", "Wexler", "Yarborough", "Zielinski", "Achterberg", "Balogun", "Coldwell", "Dunleavy", "Ekwueme", "Falkner", "Gallardo", "Haverford", "Iwuchukwu", "Jeffcoat", "Kilbride", "Langford", "Mbeki", "Nordquist", "Ostrowski", "Pettigrew", "Quintero", "Redfield", "Stallworth", "Tremblay", "Ulrich", "Valentine", "Whitlock", "Ybarra", "Zamora", "Ashby", "Bellamy", "Crenshaw", "Delacroix", "Easterling", "Fontaine", "Galloway", "Holcomb", "Ivory", "Jessup", "Kincaid", "Lockhart", "Mayweather", "Northcutt", "Ogletree", "Prescott", "Rutledge", "Sandoval", "Templeton", "Upshaw", "Vance", "Winslow", "Yeager", "Zeller", "Arceneaux", "Blackwood", "Cartwright", "Dorsey", "Eldridge", "Finnegan"};
constexpr int kNF = sizeof kFirst / sizeof kFirst[0], kNL = sizeof kLast / sizeof kLast[0];
static_assert(kNL >= 2 * (kPeople + 3), "every person on both teams needs his own surname");

int name_index(int team, int person, int salt, int n)
{
    const unsigned h = static_cast<unsigned>((team * 131 + (person + 7) * 977 + salt * 7919) * 2654435761u);
    return static_cast<int>((h >> 7) % static_cast<unsigned>(n));
}
// Every (team, person) its own surname: people (kPeople, plus the kicker and punter) x 2 teams fit the list, and a
// stride coprime with its length visits each name once.
std::string last_of(int team, int p) { return kLast[((team * (kPeople + 3) + (p + 3)) * 37) % kNL]; }
std::string first_of(int team, int p) { return kFirst[name_index(team, p, 2, kNF)]; }

const char* slot_name(const std::string& s)
{
    if (s == "set-up") return "set-up ";
    if (s == "live") return "live   ";
    if (s == "result") return "result ";
    if (s == "analyst") return "analyst";
    if (s == "angle") return "angle  ";
    if (s == "flag") return "flag   ";
    if (s == "kick") return "kick   ";
    if (s == "follow") return "follow ";
    return "segment";
}

std::string snap_summary(const PlayRecord& p, const BoothInfo& info)
{
    char buf[200];
    const char* what = "";
    switch (p.kind) {
    case PlayKind::Pass: what = p.completed ? "pass complete" : p.interceptor >= 0 ? "pass intercepted" : "pass incomplete"; break;
    case PlayKind::Run: what = "run"; break;
    case PlayKind::Scramble: what = "scramble"; break;
    case PlayKind::Sack: what = "sack"; break;
    default: what = to_string(p.kind); break;
    }
    std::snprintf(buf, sizeof buf, "%s %d&%d at own %d: %s, %d yd%s%s", info.team[p.offense].c_str(), p.down, p.distance, p.yardline, what, p.yards,
                  p.touchdown ? ", TOUCHDOWN" : "", p.foul ? ", flag" : "");
    return buf;
}
} // namespace

int run_booth(int games, int argc, char** argv)
{
    bool why = false;
    for (int i = 1; i < argc; ++i) why = why || !std::strcmp(argv[i], "--booth-why");
    const RuleSet rules = load_rules();
    for (const std::string& e : rules.errors()) std::printf("line files: %s\n", e.c_str());
    if (!rules.errors().empty()) return 1;
    std::printf("Booth: %zu rules, %zu lines in data/commentary\n\n", rules.rules().size(),
                [&] { std::size_t n = 0; for (const Rule& r : rules.rules()) n += r.response.lines.size(); return n; }());

    int snaps = 0, analyst = 0, angles = 0, total_lines = 0, follow = 0;
    double spoken = 0, room = 0;
    std::map<std::string, int> text_count;  // non-routine lines (analyst, angles, follow-ups): how often each was heard
    std::map<std::string, int> rule_count;
    std::array<double, 10> wp_n{}, wp_won{};
    for (int g = 0; g < games; ++g) {
        GameSetup s;
        s.teams[0].name = "Home";
        s.teams[1].name = "Away";
        s.seed = 51000ULL + std::uint64_t(g) * 977ULL;
        BoothInfo info;
        info.team = {"Freedom", "Founders"};
        info.city = {"Boston", "Philadelphia"};
        info.seed = s.seed;
        info.full_name = [](int t, int p) { return first_of(t, p) + " " + last_of(t, p); };
        info.last_name = [](int t, int p) { return last_of(t, p); };
        const Broadcast b = broadcast_game(s, rules, info);
        const auto& plays = b.game->plays();
        const auto& lines = b.booth->lines();
        if (g == 0) {
            int shown = -2;
            for (const Line& l : lines) {
                if (l.snap != shown) {
                    shown = l.snap;
                    const int c = static_cast<int>(l.clock);
                    if (l.snap >= 0 && l.snap < static_cast<int>(plays.size()))
                        std::printf("\nQ%d %2d:%02d  %s\n", l.quarter, c / 60, c % 60, snap_summary(plays[std::size_t(l.snap)], info).c_str());
                    else
                        std::printf("\n");
                }
                std::printf("  %+5.1fs  %-7s %s  %s\n", l.at, l.speaker == Speaker::PlayByPlay ? info.pbp_name.c_str() : info.analyst_name.c_str(),
                            slot_name(l.slot), l.text.c_str());
                if (why) std::printf("                         [%s, score %d: %s]\n", l.rule.c_str(), l.score, l.why.c_str());
            }
            std::printf("\nFinal: %s %d, %s %d\n\n", info.team[0].c_str(), b.game->state().score[0], info.team[1].c_str(), b.game->state().score[1]);
        }
        // The checks.
        std::map<int, double> per_snap;
        std::map<int, bool> has_an, has_ang;
        for (const Line& l : lines) {
            ++total_lines;
            per_snap[l.snap] += l.seconds;
            if (l.slot == "analyst") has_an[l.snap] = true;
            if (l.slot == "angle") has_ang[l.snap] = true;
            if (l.slot == "follow") ++follow;
            if (l.slot == "analyst" || l.slot == "angle" || l.slot == "follow" || l.slot == "segment") ++text_count[l.text];
            ++rule_count[l.rule];
        }
        for (std::size_t i = 0; i < plays.size(); ++i) {
            const PlayKind k = plays[i].kind;
            if (k != PlayKind::Pass && k != PlayKind::Run && k != PlayKind::Scramble && k != PlayKind::Sack) continue;
            ++snaps;
            analyst += has_an[int(i)];
            angles += has_ang[int(i)];
            spoken += per_snap[int(i)];
            room += std::max(0.0, 38 - per_snap[int(i)]);
        }
        const int winner = b.game->state().score[0] > b.game->state().score[1] ? 0 : b.game->state().score[0] < b.game->state().score[1] ? 1 : -1;
        for (const Booth::WpSample& w : b.booth->wp_samples()) {
            const int bin = std::clamp(static_cast<int>(w.wp * 10), 0, 9);
            wp_n[std::size_t(bin)] += 1;
            wp_won[std::size_t(bin)] += winner < 0 ? 0.5 : (winner == w.team ? 1.0 : 0.0);
        }
    }
    std::printf("Over %d games, %d scrimmage snaps, %d lines (%.1f a snap):\n", games, snaps, total_lines, double(total_lines) / std::max(1, snaps));
    std::printf("  analyst on %.0f%% of snaps (target 25-40%%), a storyline on %.0f%%, %d follow-ups\n", 100.0 * analyst / std::max(1, snaps),
                100.0 * angles / std::max(1, snaps), follow);
    std::printf("  talk %.1f s a snap; quiet %.0f%% of the time between snaps (target 40-60%% of a 38 s gap, at least 10 s)\n", spoken / std::max(1, snaps),
                100.0 * room / std::max(1.0, 38.0 * snaps));
    std::vector<std::pair<int, std::string>> most;
    for (const auto& [t, n] : text_count) most.push_back({n, t});
    std::sort(most.rbegin(), most.rend());
    std::printf("  most-heard non-routine lines over %d games (target: none more than 3 times in 10 games):\n", games);
    for (std::size_t i = 0; i < std::min<std::size_t>(5, most.size()); ++i) std::printf("    %3d x  %s\n", most[i].first, most[i].second.c_str());
    std::printf("  win probability stand-in (team with the ball, before the snap): predicted -> won\n   ");
    for (int i = 0; i < 10; ++i)
        if (wp_n[std::size_t(i)] > 0) std::printf(" %d0%%: %.0f%% (%d)", i, 100.0 * wp_won[std::size_t(i)] / wp_n[std::size_t(i)], int(wp_n[std::size_t(i)]));
    std::printf("\n");
    std::size_t used = 0;
    for (const Rule& r : rules.rules()) used += rule_count.count(r.id) > 0;
    std::printf("  rules used at least once: %zu of %zu\n", used, rules.rules().size());
    return 0;
}
