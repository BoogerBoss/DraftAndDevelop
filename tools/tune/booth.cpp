// --booth N [--booth-why]: N AI-vs-AI games called by the commentary booth (#110 part C). Prints the first game as
// a broadcast (each snap's situation, then the booth's lines with the speaker and when they're said; --booth-why adds
// the rule that won and the facts it matched), then the checks over all N: talk share, room for the crowd, variety,
// and the win-probability stand-in's calibration. Names are made up for reading (two lists, by team and slot).
#include <algorithm>
#include <cctype>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <set>
#include <string>
#include <vector>

#include "footballcall/booth_log.h"
#include "footballcall/broadcast.h"
#include "footballcall/sifter.h"

using namespace fsim;
using namespace fcall;

namespace {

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
    if (s == "story") return "story  ";
    if (s == "note") return "note   ";
    if (s == "clock") return "clock  ";
    if (s == "referee") return "referee";
    if (s == "timeout") return "timeout";
    if (s == "injury") return "injury ";
    if (s == "tally") return "tally  ";
    if (s == "interview") return "intervw";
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

// A line's template: the literal pieces between its {tokens}. A said line matches it when it starts with the first
// piece (any case: lines are capitalised), ends with the last and holds the rest in order.
std::vector<std::string> pieces(const std::string& t)
{
    std::vector<std::string> out(1);
    for (std::size_t i = 0; i < t.size(); ++i) {
        if (t[i] == '{') {
            const std::size_t e = t.find('}', i);
            if (e != std::string::npos) {
                out.emplace_back();
                i = e;
                continue;
            }
        }
        out.back() += t[i];
    }
    return out;
}

bool same_start(const std::string& text, const std::string& p)
{
    if (p.empty()) return true;
    if (text.size() < p.size()) return false;
    return std::tolower(static_cast<unsigned char>(text[0])) == std::tolower(static_cast<unsigned char>(p[0])) && text.compare(1, p.size() - 1, p, 1) == 0;
}

bool matches(const std::vector<std::string>& ps, const std::string& text)
{
    if (!same_start(text, ps.front())) return false;
    const std::string& last = ps.back();
    if (ps.size() > 1 && (text.size() < last.size() || text.compare(text.size() - last.size(), last.size(), last) != 0)) return false;
    std::size_t at = ps.front().size();
    for (std::size_t i = 1; i + 1 < ps.size(); ++i) {
        if (ps[i].empty()) continue;
        const std::size_t f = text.find(ps[i], at);
        if (f == std::string::npos) return false;
        at = f + ps[i].size();
    }
    return ps.size() > 1 || text == ps.front();
}

// Which of a rule's lines was said ("rule#variant"); the text itself when none matches (a line the booth reworded).
std::string wording(const RuleSet& rules, const Line& l)
{
    static std::map<std::string, std::vector<std::vector<std::string>>> cache;
    auto it = cache.find(l.rule);
    if (it == cache.end()) {
        std::vector<std::vector<std::string>> v;
        for (const Rule& r : rules.rules())
            if (r.id == l.rule)
                for (const std::string& t : r.response.lines) v.push_back(pieces(plain_teams(t))); // "the {off}" for {off.s}
        it = cache.emplace(l.rule, std::move(v)).first;
    }
    // the most specific template that fits (a short one like "{carrier} {run_gap} for {gain}." fits longer lines too)
    int best = -1;
    std::size_t best_len = 0;
    for (std::size_t i = 0; i < it->second.size(); ++i) {
        std::size_t len = 0;
        for (const std::string& p : it->second[i]) len += p.size();
        if (matches(it->second[i], l.text) && (best < 0 || len > best_len)) best = int(i), best_len = len;
    }
    return best >= 0 ? l.rule + "#" + std::to_string(best) : l.text;
}
} // namespace

int run_booth(int games, int argc, char** argv)
{
    bool why = false, per_rule = false;
    // The golden set (tools/commentary/golden; output only, off by default): --booth-golden DIR writes every game's
    // transcript to DIR/seed_<seed>.tsv; --booth-seeds A-B plays the game seeds A..B themselves (B-A+1 games) instead
    // of the usual series; --booth-data DIR reads the line files from DIR (the diff tool's self-test).
    // --booth-log FILE: every decision as JSON lines (booth plan 2a); --booth-why-not RULE: every moment RULE missed by
    // exactly one condition (2c). --booth-sift: the story sifter (plan 5f) - game 1's news play by play, and per
    // pattern how many games it finished in, how often it brewed or was called wrong, and the furthest stage it got.
    std::string golden_dir, data_dir = FCALL_DATA_DIR, log_path, why_not;
    bool sift = false;
    long long seed_a = -1, seed_b = -1;
    for (int i = 1; i < argc; ++i) {
        why = why || !std::strcmp(argv[i], "--booth-why");
        per_rule = per_rule || !std::strcmp(argv[i], "--booth-rules"); // every rule's count, most heard first
        sift = sift || !std::strcmp(argv[i], "--booth-sift");
        if (!std::strcmp(argv[i], "--booth-golden") && i + 1 < argc) golden_dir = argv[i + 1];
        if (!std::strcmp(argv[i], "--booth-data") && i + 1 < argc) data_dir = argv[i + 1];
        if (!std::strcmp(argv[i], "--booth-log") && i + 1 < argc) log_path = argv[i + 1];    // booth plan 2a
        if (!std::strcmp(argv[i], "--booth-why-not") && i + 1 < argc) why_not = argv[i + 1]; // booth plan 2c
        if (!std::strcmp(argv[i], "--booth-seeds") && i + 1 < argc) {
            const std::string r = argv[i + 1];
            const std::size_t dash = r.find('-');
            seed_a = std::atoll(r.substr(0, dash).c_str());
            seed_b = dash == std::string::npos ? seed_a : std::atoll(r.substr(dash + 1).c_str());
            games = static_cast<int>(seed_b - seed_a + 1);
        }
    }
    const RuleSet rules = load_rules(data_dir);
    for (const std::string& e : rules.errors()) std::printf("line files: %s\n", e.c_str());
    for (const std::string& e : rules.warnings()) std::printf("line files (warning): %s\n", e.c_str());
    if (!rules.errors().empty()) return 1;
    DecisionLog dlog(rules, log_path, why_not);
    if (!dlog.ok()) {
        std::printf("can't write %s\n", log_path.c_str());
        return 1;
    }
    if (!why_not.empty() && !dlog.why_not_known()) {
        std::printf("--booth-why-not: no rule %s\n", why_not.c_str());
        return 1;
    }
    std::printf("Booth: %zu rules, %zu lines in data/commentary\n\n", rules.rules().size(),
                [&] { std::size_t n = 0; for (const Rule& r : rules.rules()) n += r.response.lines.size(); return n; }());

    int snaps = 0, analyst = 0, angles = 0, total_lines = 0, follow = 0;
    double spoken = 0, room = 0;
    std::map<std::string, int> text_count;  // non-routine lines (analyst, angles, follow-ups): how often each was heard
    std::map<std::string, int> rule_count;
    // Repetition (Rob 2026-12-03, "a variable feel and sound"): the same wording said again in one game.
    int said = 0, again = 0, worst_total = 0;
    std::map<std::string, int> worst_by; // a wording's most uses in one game, over all games
    std::array<double, 10> wp_n{}, wp_won{};
    struct SiftCount {
        int games = 0, completes = 0, brewing = 0, wrong = 0, furthest = -1;
    };
    std::map<std::string, SiftCount> sift_count;
    std::vector<std::string> sift_news; // game 1
    for (int g = 0; g < games; ++g) {
        GameSetup s;
        s.teams[0].name = "Home";
        s.teams[1].name = "Away";
        s.seed = seed_a >= 0 ? std::uint64_t(seed_a + g) : 51000ULL + std::uint64_t(g) * 977ULL;
        BoothInfo info;
        info.team = {"Freedom", "Founders"};
        info.city = {"Boston", "Philadelphia"};
        info.seed = s.seed;
        placeholder_names(info);
        if (!log_path.empty() || !why_not.empty()) dlog.attach(info, "seed_" + std::to_string(s.seed));
        std::set<std::string> sift_done; // the patterns finished this game
        if (sift)
            info.sift_log = [&, g](int index, const std::string& what) {
                if (g == 0) sift_news.push_back("  record " + std::to_string(index) + ": " + what);
                const std::string kind = what.substr(0, what.find(' ', what.rfind("called", 0) == 0 ? 7 : 0));
                const std::size_t at = what.find(' ', kind.size()) + 1;
                const std::string id = what.substr(at, what.find(' ', at) - at);
                SiftCount& c = sift_count[id];
                if (kind == "complete") {
                    ++c.completes;
                    sift_done.insert(id);
                } else if (kind == "brewing") ++c.brewing;
                else ++c.wrong;
            };
        const Broadcast b = broadcast_game(s, rules, info);
        dlog.end_game();
        if (sift && rules.patterns()) {
            for (const std::string& id : sift_done) ++sift_count[id].games;
            for (const Pattern& p : rules.patterns()->patterns()) {
                SiftCount& c = sift_count[p.id];
                c.furthest = std::max(c.furthest, b.booth->sifter().furthest(p.id));
            }
            if (g == 0) {
                sift_news.push_back("  live at the final whistle: " + std::to_string(b.booth->sifter().live().size()) + " partial matches");
                for (const Sifter::Partial& m : b.booth->sifter().live())
                    sift_news.push_back("    " + m.p->id + (m.done ? " (spent)" : " stage " + std::to_string(m.stage + 1) + " of " +
                                                                            std::to_string(m.p->stages.size()) + ", " + std::to_string(m.count) + " in it"));
            }
        }
        if (!golden_dir.empty()) std::ofstream(golden_dir + "/seed_" + std::to_string(s.seed) + ".tsv", std::ios::binary) << golden_transcript(*b.booth, info);
        const auto& plays = b.game->plays();
        const auto& lines = b.booth->lines();
        if (g == 0) {
            int shown = -2, shown_q = -1; // a new heading for each snap, and when the quarter turns (the break, then the new quarter's first play)
            for (const Line& l : lines) {
                if (l.snap != shown || l.quarter != shown_q) {
                    shown = l.snap;
                    shown_q = l.quarter;
                    const int c = static_cast<int>(l.clock);
                    if (l.snap >= 0 && l.snap < static_cast<int>(plays.size()))
                        std::printf("\nQ%d %2d:%02d  %s\n", l.quarter, c / 60, c % 60, snap_summary(plays[std::size_t(l.snap)], info).c_str());
                    else
                        std::printf("\n");
                }
                std::printf("  %+5.1fs  %-7s %s  %s\n", l.at, speaker_name(info, l.speaker).c_str(),
                            slot_name(l.slot), l.text.c_str());
                if (why) std::printf("                         [%s, score %d%s%s: %s]\n", l.rule.c_str(), l.score, l.link.empty() ? "" : ", picks up ",
                                     l.link.c_str(), l.why.c_str());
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
            if (l.slot == "analyst" || l.slot == "angle" || l.slot == "follow" || l.slot == "segment" || l.slot == "note") ++text_count[l.text];
            ++rule_count[l.rule];
        }
        std::map<std::string, int> uses;
        for (const Line& l : lines)
            if (l.speaker != Speaker::Referee) ++uses[wording(rules, l)];
        int worst = 0;
        for (const auto& [w, n] : uses) {
            said += n;
            again += n - 1;
            worst = std::max(worst, n);
            worst_by[w] = std::max(worst_by[w], n);
        }
        worst_total += worst;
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
    std::printf("  analyst on %.0f%% of snaps (target 25-45%%), a storyline on %.0f%%, %d follow-ups\n", 100.0 * analyst / std::max(1, snaps),
                100.0 * angles / std::max(1, snaps), follow);
    std::printf("  talk %.1f s a snap; quiet %.0f%% of the time between snaps (target 40-60%% of a 38 s gap, at least 10 s)\n", spoken / std::max(1, snaps),
                100.0 * room / std::max(1.0, 38.0 * snaps));
    std::printf("  repetition: %.0f%% of lines repeat a wording already said that game (the referee aside); the most-used wording\n"
                "    averages %.1f uses a game (target: under 10%% and no wording more than 4 times a game)\n",
                100.0 * again / std::max(1, said), double(worst_total) / std::max(1, games));
    {
        std::vector<std::pair<int, std::string>> w;
        for (const auto& [k, n] : worst_by) w.push_back({n, k});
        std::sort(w.rbegin(), w.rend());
        std::printf("    most in one game:");
        for (std::size_t i = 0; i < std::min<std::size_t>(8, w.size()); ++i) std::printf(" %s x%d%s", w[i].second.c_str(), w[i].first, i + 1 < std::min<std::size_t>(8, w.size()) ? "," : "");
        std::printf("\n");
    }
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
    if (per_rule) {
        std::vector<std::pair<int, std::string>> by;
        for (const auto& [id, n] : rule_count) by.push_back({n, id});
        std::sort(by.rbegin(), by.rend());
        std::printf("\nRules heard over %d games (count, rule):\n", games);
        for (const auto& [n, id] : by) std::printf("  %5d  %s\n", n, id.c_str());
    }
    if (!why_not.empty()) { // booth plan 2c
        std::printf("\nwhy not %s: its event raised %d times, every condition held %d times, one condition short %zu times\n", why_not.c_str(),
                    dlog.why_not_evals(), dlog.why_not_held(), dlog.why_not().size());
        std::map<std::string, int> by_key;
        for (const std::string& w : dlog.why_not()) ++by_key[w.substr(w.find(": ") + 2, w.find(" = ") - w.find(": ") - 2)];
        for (const auto& [k, n] : by_key) std::printf("  %s failed alone %d times\n", k.c_str(), n);
        for (std::size_t i = 0; i < std::min<std::size_t>(40, dlog.why_not().size()); ++i) std::printf("  %s\n", dlog.why_not()[i].c_str());
    }
    if (sift && rules.patterns()) { // booth plan 5f
        std::printf("\nStory sifting, game 1:\n");
        for (const std::string& n : sift_news) std::printf("%s\n", n.c_str());
        std::printf("\nStory patterns over %d games (games finished in, times, brewing, called wrong, furthest stage):\n", games);
        for (const Pattern& p : rules.patterns()->patterns()) {
            const SiftCount& c = sift_count[p.id];
            std::printf("  %-18s %4d games (%4.1f%%)  %4d times  %3d brewing  %3d called wrong  furthest %d of %zu%s\n", p.id.c_str(), c.games,
                        100.0 * c.games / std::max(1, games), c.completes, c.brewing, c.wrong, c.furthest, p.stages.size(),
                        c.furthest < static_cast<int>(p.stages.size()) ? (c.furthest < 0 ? "  (never started)" : "  (never finished: stage " + p.stages[std::size_t(std::max(0, c.furthest))].bind + ")").c_str() : "");
        }
    }
    if (!log_path.empty()) std::printf("\ndecision log: %s\n", log_path.c_str());
    return 0;
}
