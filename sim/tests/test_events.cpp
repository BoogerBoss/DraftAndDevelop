// Play events and the play's description (#110 layers A and B; docs/design/proposals/110-play-events-and-calls.md):
// each play keeps its moments in order, they agree with its report, they're deterministic and survive a clone,
// fast mode keeps none (but the description), and the snap record carries the description.
#include <doctest/doctest.h>

#include <algorithm>
#include <cmath>

#include "footballsim/game.h"
#include "footballsim/kickplay.h"

using namespace fsim;

namespace {
int count(const std::vector<PlayEvent>& ev, PlayEventKind k)
{
    return static_cast<int>(std::count_if(ev.begin(), ev.end(), [&](const PlayEvent& e) { return e.kind == k; }));
}
int first(const std::vector<PlayEvent>& ev, PlayEventKind k)
{
    for (std::size_t i = 0; i < ev.size(); ++i)
        if (ev[i].kind == k) return static_cast<int>(i);
    return -1;
}
const PlayEvent* find(const std::vector<PlayEvent>& ev, PlayEventKind k)
{
    const int i = first(ev, k);
    return i < 0 ? nullptr : &ev[std::size_t(i)];
}
BodyId slot_body(const PassPlay& p, int who)
{
    if (who >= 0 && who < 7) return p.defender(who);
    if (who >= 7 && who < 11) return p.rusher(who - 7);
    return kNoBody;
}
bool same(const std::vector<PlayEvent>& a, const std::vector<PlayEvent>& b)
{
    if (a.size() != b.size()) return false;
    for (std::size_t i = 0; i < a.size(); ++i) {
        const PlayEvent &x = a[i], &y = b[i];
        if (x.tick != y.tick || x.kind != y.kind || x.side != y.side || x.actor != y.actor || x.other != y.other || x.value != y.value ||
            x.at.x != y.at.x || x.at.y != y.at.y)
            return false;
    }
    return true;
}

struct Tally {
    int plays = 0, catches = 0, handoffs = 0, sacks = 0, picks = 0, incompletes = 0, misses = 0, moves = 0, first_downs = 0;
    int tds = 0, flags = 0, kicks = 0, returns = 0, other_catcher = 0;
};

// Every rule a finished pass / run play's events must keep.
void check_pass_play(const PassPlay& p, const PassSetup& s, Tally& t)
{
    const PassReport& r = p.report();
    const auto& ev = p.events();
    ++t.plays;
    REQUIRE(ev.size() >= 2);
    CHECK(ev.front().kind == PlayEventKind::Snap);
    CHECK(ev.back().kind == PlayEventKind::PlayOver);
    CHECK(count(ev, PlayEventKind::PlayOver) == 1);
    for (std::size_t i = 1; i < ev.size(); ++i) CHECK(ev[i].tick >= ev[i - 1].tick);
    CHECK(ev.back().value == static_cast<int>(std::lround(r.yards * 10)));

    const bool thrown = count(ev, PlayEventKind::Throw) + count(ev, PlayEventKind::Throwaway) == 1;
    switch (r.outcome) {
    case PassOutcome::Complete: {
        ++t.catches;
        REQUIRE(thrown);
        const int th = first(ev, PlayEventKind::Throw), c = first(ev, PlayEventKind::Catch);
        REQUIRE(c > th);
        const PlayEvent& ce = ev[std::size_t(c)];
        // The man who caught it is the target (official scoring); any eligible within reach can catch it, so it
        // may not be the man it was thrown to (intended).
        CHECK(ce.actor == p.carrier());
        CHECK(ce.actor == p.receiver(r.target));
        REQUIRE(r.intended >= 0);
        t.other_catcher += r.intended != r.target;
        // Where it was caught agrees with the report's air yards and its description.
        CHECK(std::abs(ce.at.x / kMetresPerYard - r.air_yards) < Scalar(1.0));
        CHECK(r.catch_y == ce.at.y);
        CHECK(r.route == static_cast<int>(p.route_of(r.target)));
        CHECK(static_cast<int>(r.throw_type) == ev[std::size_t(th)].value);
        break;
    }
    case PassOutcome::Incomplete: {
        ++t.incompletes;
        CHECK(thrown);
        const int ends = count(ev, PlayEventKind::Incomplete) + count(ev, PlayEventKind::Drop) + count(ev, PlayEventKind::BreakUp) +
                         count(ev, PlayEventKind::Tipped);
        CHECK(ends == 1);
        CHECK(count(ev, PlayEventKind::Drop) == int(r.dropped && !r.tipped));
        break;
    }
    case PassOutcome::Interception: {
        ++t.picks;
        CHECK(thrown);
        const PlayEvent* e = find(ev, PlayEventKind::Interception);
        REQUIRE(e != nullptr);
        CHECK(e->actor == slot_body(p, r.intercepted_by));
        break;
    }
    case PassOutcome::Sack: {
        ++t.sacks;
        CHECK(count(ev, PlayEventKind::Sack) == 1);
        // A rusher who got there was within 2 yd first (unless the QB had already taken off).
        if (r.sacked_by >= 0 && !r.scramble_sacked) {
            const int pr = std::max(first(ev, PlayEventKind::Pressure), first(ev, PlayEventKind::Unblocked));
            CHECK(pr >= 0);
            CHECK(pr < first(ev, PlayEventKind::Sack));
        }
        break;
    }
    case PassOutcome::Run: {
        const bool hand = count(ev, PlayEventKind::Handoff) == 1, keep = count(ev, PlayEventKind::Keep) == 1,
                   scr = count(ev, PlayEventKind::Scramble) == 1, catch_ = count(ev, PlayEventKind::Catch) == 1;
        CHECK(hand + keep + scr + catch_ == 1);
        t.handoffs += hand;
        CHECK(int(scr) == int(r.scramble));
        break;
    }
    default: break;
    }
    CHECK(count(ev, PlayEventKind::Interception) == int(r.outcome == PassOutcome::Interception));
    CHECK(count(ev, PlayEventKind::Sack) == int(r.outcome == PassOutcome::Sack));
    // The ending of a play with a carrier.
    if (r.outcome == PassOutcome::Complete || r.outcome == PassOutcome::Run) {
        CHECK(count(ev, PlayEventKind::Touchdown) == int(r.touchdown && !r.fumbled));
        t.tds += r.touchdown;
        CHECK(count(ev, PlayEventKind::Fumble) == int(r.fumbled));
        if (!r.fumbled && !r.touchdown && !r.slid && !r.out_of_bounds) {
            const PlayEvent* e = find(ev, PlayEventKind::Tackle);
            REQUIRE(e != nullptr);
            CHECK(e->actor == slot_body(p, r.tackle_by));
            CHECK(e->other == slot_body(p, r.assist_by));
        }
        // Every miss the tackling system counted, by the man the report names.
        CHECK(count(ev, PlayEventKind::MissedTackle) == r.tackling.misses);
        t.misses += r.tackling.misses;
        const int mv = count(ev, PlayEventKind::Move);
        t.moves += mv;
        for (int m = 0; m < 3; ++m) CHECK((r.moves[std::size_t(m)] >= 0) == (m < mv));
        // The line to gain: crossed iff the play got there.
        if (s.to_go > 0 && !r.fumbled) {
            const bool got = r.yards >= Scalar(s.to_go) - Scalar(1e-4) || r.touchdown;
            CHECK(count(ev, PlayEventKind::FirstDown) == int(got));
            CHECK((r.first_down_at >= 0) == got);
            t.first_downs += got;
        }
    } else {
        CHECK(count(ev, PlayEventKind::Touchdown) == 0);
        CHECK(count(ev, PlayEventKind::Tackle) == 0);
    }
    t.flags += count(ev, PlayEventKind::Flag);
    CHECK(count(ev, PlayEventKind::Flag) == int(r.off_foul != Foul::None) + int(r.def_foul != Foul::None));
}
} // namespace

TEST_CASE("play events: every snap of an AI game tells its story in order and agrees with the report")
{
    Tally t;
    for (std::uint64_t seed : {11ull, 12ull}) {
        GameSetup gs;
        gs.seed = seed;
        Game g(gs);
        while (!g.over()) {
            const PassSetup s = g.setup_for_next();
            if (!g.pending()) continue;
            PassPlay p(s);
            while (!p.over()) p.step();
            check_pass_play(p, s, t);
            g.apply(p.report());
        }
    }
    MESSAGE("plays " << t.plays << ": catches " << t.catches << ", incompletions " << t.incompletes << ", picks " << t.picks << ", sacks " << t.sacks
                     << ", handoffs " << t.handoffs << ", touchdowns " << t.tds << ", first downs " << t.first_downs << ", missed tackles "
                     << t.misses << ", moves " << t.moves << ", flags " << t.flags << ", caught by someone other than the man it was thrown to " << t.other_catcher);
    // The checks above ran on every kind of play.
    CHECK(t.catches > 20);
    CHECK(t.incompletes > 10);
    CHECK(t.sacks > 0);
    CHECK(t.handoffs > 20);
    CHECK(t.first_downs > 10);
    CHECK(t.misses > 0);
    CHECK(t.moves > 0);
}

TEST_CASE("play events are deterministic and a clone plays on with the same events")
{
    for (int i = 0; i < 12; ++i) {
        PassSetup s;
        s.full_line = true;
        s.seed = 500 + std::uint64_t(i);
        if (i % 3 == 0) s.run = i % static_cast<int>(run_book().size());
        else s.play = i % static_cast<int>(playbook().size());
        PassPlay a(s), b(s);
        std::unique_ptr<PassPlay> c;
        int n = 0;
        while (!a.over()) {
            a.step();
            b.step();
            if (++n == 90) c = a.clone();
        }
        CHECK(same(a.events(), b.events()));
        if (c) {
            while (!c->over()) c->step();
            CHECK(same(a.events(), c->events()));
        }
        // Recording them changes nothing: the play's hash matches a run() of the same setup.
        PassPlay d(s);
        d.run();
        CHECK(d.hash() == a.hash());
    }
}

TEST_CASE("fast mode keeps no events, but the play's description")
{
    int thrown = 0;
    for (int i = 0; i < 20; ++i) {
        PassSetup s;
        s.full_line = true;
        s.seed = 900 + std::uint64_t(i);
        s.play = i % static_cast<int>(playbook().size());
        s.step_ticks = 2;
        PassPlay p(s);
        const PassReport r = p.run();
        CHECK(p.events().empty());
        if (r.outcome == PassOutcome::Complete) {
            ++thrown;
            CHECK(r.route == static_cast<int>(p.route_of(r.target)));
            CHECK(std::abs(r.catch_y) < Scalar(27));
        }
    }
    CHECK(thrown > 0);
}

TEST_CASE("kick events: kicked, then fielded or not, then how it ended")
{
    int kicks = 0, returns = 0, tds = 0;
    for (std::uint64_t seed : {21ull, 22ull, 23ull}) {
        GameSetup gs;
        gs.seed = seed;
        Game g(gs);
        g.play_all();
        for (const KickRecord& k : g.kicks()) {
            if (k.field_goal) continue;
            KickPlay kp(k.setup);
            while (!kp.over()) kp.step();
            const KickReport& r = kp.report();
            const auto& ev = kp.events();
            ++kicks;
            REQUIRE(!ev.empty());
            CHECK(ev.back().kind == PlayEventKind::PlayOver);
            CHECK(count(ev, PlayEventKind::PlayOver) == 1);
            for (std::size_t i = 1; i < ev.size(); ++i) CHECK(ev[i].tick >= ev[i - 1].tick);
            if (r.result == KickResult::Blocked) {
                CHECK(count(ev, PlayEventKind::Blocked) == 1);
                continue;
            }
            CHECK(ev.front().kind == PlayEventKind::Kick);
            CHECK(count(ev, PlayEventKind::Touchdown) == int(r.result == KickResult::ReturnTD));
            tds += r.result == KickResult::ReturnTD;
            CHECK(count(ev, PlayEventKind::Touchback) == int(r.result == KickResult::Touchback));
            CHECK(count(ev, PlayEventKind::FairCatch) == int(r.result == KickResult::FairCatch));
            if (r.result == KickResult::Returned) {
                ++returns;
                const int f = first(ev, PlayEventKind::Fielded);
                REQUIRE(f >= 0);
                const int end = std::max(first(ev, PlayEventKind::Tackle), first(ev, PlayEventKind::OutOfBounds));
                CHECK(end > f);
                CHECK(count(ev, PlayEventKind::MissedTackle) == r.tackling.misses);
            }
        }
    }
    MESSAGE("kicks " << kicks << ", returned " << returns << ", return touchdowns " << tds);
    CHECK(kicks > 20);
    CHECK(returns > 5);
}

TEST_CASE("the snap record carries the play's description")
{
    int thrown = 0, runs = 0, fd = 0, moves = 0;
    for (std::uint64_t seed : {31ull, 32ull}) {
        GameSetup gs;
        gs.seed = seed;
        Game g(gs);
        g.play_all();
        for (const PlayRecord& p : g.plays()) {
            if (p.kind == PlayKind::Pass && p.target >= 0) {
                ++thrown;
                CHECK(p.intended >= 0);
                if (p.completed) CHECK(p.carrier == p.target);
                else CHECK(p.intended == p.target);
                CHECK(p.route >= 0);
                CHECK(p.throw_type >= 0);
                CHECK(p.throw_type <= static_cast<int>(ThrowType::Lob));
                // In bounds (26.7 yd from the middle), or a ball reached for past it: a catch no more than 1/2 yd out (rulebook 15).
                if (p.completed) CHECK(std::abs(p.catch_y) <= 272);
                else CHECK(std::abs(p.catch_y) <= 300);
            }
            if (p.kind == PlayKind::Run) {
                ++runs;
                CHECK(p.route == -1);
                if (p.yards > 0) CHECK(p.crossed);
                if (p.crossed) CHECK(std::abs(p.cross_y) <= 270);
            }
            if (p.first_down_at >= 0) {
                ++fd;
                CHECK(p.first_down_at == p.distance * 10);
            }
            for (int m = 0; m < 3; ++m) {
                moves += p.moves[std::size_t(m)] >= 0;
                if (p.moves[std::size_t(m)] < 0) CHECK((p.moves_won & (1u << m)) == 0);
            }
        }
    }
    MESSAGE("thrown " << thrown << ", runs " << runs << ", reached the line to gain " << fd << ", moves " << moves);
    CHECK(thrown > 40);
    CHECK(runs > 30);
    CHECK(fd > 20);
}
