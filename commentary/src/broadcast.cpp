#include "footballcall/broadcast.h"

#include "footballsim/passplay.h"

#include <cstdio>
#include <sstream>

namespace fcall {

RuleSet load_rules(const std::string& dir)
{
    RuleSet rs;
    Booth::declare(rs);
    rs.set_data_checks(true); // booth plan 1b
    rs.load_dir(dir);
    rs.validate();
    return rs;
}

std::string golden_transcript(const Booth& booth, const BoothInfo& info)
{
    const char tab = '\t';
    std::ostringstream o;
    o << "play" << tab << "quarter" << tab << "clock" << tab << "event" << tab << "speaker" << tab << "slot" << tab << "rule" << tab
      << "variant" << tab << "text" << '\n';
    for (const Line& l : booth.lines()) {
        const int c = static_cast<int>(l.clock);
        char clock[16];
        std::snprintf(clock, sizeof clock, "%d:%02d", c / 60, c % 60);
        std::string text = l.text;
        for (char& ch : text)
            if (ch == '\t' || ch == '\n' || ch == '\r') ch = ' ';
        o << l.snap << tab << l.quarter << tab << clock << tab << l.event << tab << speaker_name(info, l.speaker) << tab << l.slot << tab
          << l.rule << tab << l.variant << tab << text << '\n';
    }
    return o.str();
}

namespace {
// The situation after record i: the next record's "before", or the game as it stands for the last one.
After after_of(const fsim::Game& g, std::size_t i)
{
    const auto& plays = g.plays();
    After a;
    a.injuries = injuries_of(g); // (#93, P21: the booth tells who went down, then whether he's back)
    if (i + 1 < plays.size()) {
        const fsim::PlayRecord& n = plays[i + 1];
        a.quarter = n.quarter;
        a.clock = n.clock / 10.0;
        a.offense = n.offense;
        a.down = n.down;
        a.distance = n.distance;
        a.yardline = n.yardline;
        a.score[std::size_t(n.offense)] = n.score_off;
        a.score[std::size_t(1 - n.offense)] = n.score_def;
        a.momentum = n.momentum;
        a.has_momentum = true;
        return a;
    }
    const fsim::GameState& s = g.state();
    a.quarter = s.quarter;
    a.clock = s.clock;
    a.offense = s.offense;
    a.down = s.down;
    a.distance = s.distance;
    a.yardline = s.yardline;
    a.score = s.score;
    a.over = s.over;
    a.momentum = g.momentum_level();
    a.has_momentum = true;
    return a;
}
} // namespace

Broadcast broadcast_game(const fsim::GameSetup& setup, const RuleSet& rules, const BoothInfo& info, bool live_presnap,
                         const std::function<void(const fsim::Game&)>& watch, const std::function<void(Booth&)>& before_presnap)
{
    Broadcast b;
    b.game = std::make_unique<fsim::Game>(setup);
    b.booth = std::make_unique<Booth>(rules, info);
    fsim::Game& g = *b.game;
    Booth& booth = *b.booth;
    if (watch) watch(g);
    booth.open();
    // Records wait for the next one (their "after" is its "before"); the snap's own record keeps its detail.
    struct Held {
        std::size_t index;
        fsim::PassReport report;
        std::vector<fsim::PlayEvent> events;
        std::string name;
        bool snap = false;
    };
    std::vector<Held> held;
    std::size_t fed = 0;
    auto feed = [&](bool all) {
        const auto& plays = g.plays();
        while (fed < plays.size() && (all || fed + 1 < plays.size())) {
            SnapDetail d;
            const SnapDetail* dp = nullptr;
            for (const Held& h : held)
                if (h.index == fed && h.snap) {
                    d.report = &h.report;
                    d.events = &h.events;
                    d.play_name = h.name;
                    dp = &d;
                }
            booth.record(plays[fed], after_of(g, fed), dp);
            ++fed;
        }
    };
    while (!g.over()) {
        const fsim::PassSetup s = g.setup_for_next();
        if (watch) watch(g);
        if (!g.pending()) {
            feed(false);
            continue;
        }
        fsim::PassPlay p(s); // (the formation is on the field: the look the analyst reads)
        if (live_presnap) {
            feed(true); // everything before this snap first (kicks, flags), as the game shows them
            const PreSnapLook look = look_of(s, p.report());
            if (before_presnap) before_presnap(booth);
            booth.presnap(g.state(), &look);
        }
        while (!p.over()) p.step();
        const std::size_t first_new = g.plays().size();
        g.apply(p.report());
        if (watch) watch(g);
        // The first record apply made is the snap's.
        if (g.plays().size() > first_new) {
            Held h;
            h.index = first_new;
            h.report = p.report();
            h.events = p.events();
            h.name = s.run >= 0 ? fsim::run_book()[std::size_t(s.run) % fsim::run_book().size()].name
                                : fsim::playbook()[std::size_t(s.play) % fsim::playbook().size()].name;
            h.snap = true;
            held.push_back(std::move(h));
        }
        feed(false);
    }
    feed(true);
    booth.close(after_of(g, g.plays().size()));
    return b;
}

} // namespace fcall
