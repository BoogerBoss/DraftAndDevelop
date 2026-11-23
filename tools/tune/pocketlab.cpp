// --pocketlab N (pass timing rework, 2026-11-23): one interior pass block, head up, N reps a matchup.
// A guard sets 1 yd off the ball against a tackle in a 2i; the QB sits at 7 yd (the gun's set). It
// prints where the pair is at each half second - how far the blocker has been walked back - and how
// fast the rusher gains ground while he's in a move and while he's only pushing. The game's pocket
// (tune --qbstats) is the judge; this shows the one-on-one behind it.
#include "footballsim/drill.h"
#include "footballsim/world.h"

#include <atomic>
#include <cstdlib>
#include <cstdio>
#include <functional>
#include <mutex>
#include <vector>

using namespace fsim;

// (sequential: a rep is a few milliseconds)

namespace {

struct LabAcc {
    double bx[7] = {}, rx[7] = {}, held[7] = {};
    double n = 0;
    double v_move = 0, t_move = 0, v_push = 0, t_push = 0, v_free = 0, t_free = 0;
    double shed = 0, press = 0, press_t = 0;
};

LinemanRatings at_level(int v)
{
    LinemanRatings r;
    r.strength = r.footwork = r.technique = r.balance = r.anticipation = r.speed = r.power_moves = r.finesse_moves = r.anchor = v;
    r.discipline = 75;
    return r;
}

void one_rep(const LinemanRatings& bl, const LinemanRatings& ru, std::uint64_t seed, LabAcc& a, std::mutex& m)
{
    World w(seed);
    const Vec2 qb{-yards(7), 0};
    const BodyId b = w.add_body(Side::Offense, body_params_from(bl), {-yards(1), 0}, {1, 0});
    const BodyId r = w.add_body(Side::Defense, body_params_from(ru), {yards(0.6), yards(0.3)}, {-1, 0});
    RushPair pair(w, b, r, bl, ru, RushStyle::Balanced, Vec2{0, 1}, false);
    LabAcc l;
    int mark = 0;
    while (w.time() < Scalar(3.05)) {
        const Input ri = pair.rusher_input(nullptr, qb);
        const Input bi = pair.blocker_input(qb);
        const BodyInput frame[2] = {{b, bi}, {r, ri}};
        w.step(frame);
        pair.after_step(w.time());
        const Body& rb = w.body(r);
        if (std::getenv("POCKETLAB_TRACE") && seed == 7000 && w.tick() % 3 == 0) {
            const Body& bb = w.body(b);
            const LinkId li = w.link_between(b, r);
            const Link* lk = li != kNoLink ? w.find_link(li) : nullptr;
            std::printf("t %.2f  B x %.2f vx %+.2f drive %+5.0f stick %+.2f | R x %.2f vx %+.2f drive %+5.0f | move %d ctr %d | link %s rest %.2f dist %.2f tens %+5.0f\n",
                        w.time(), bb.pos.x, bb.vel.x, bb.drive_force.x, bi.move().x, rb.pos.x, rb.vel.x, rb.drive_force.x, int(pair.move().move), int(pair.active_counter()),
                        lk ? "on " : "off", lk ? lk->params.rest_length : 0.0, length(rb.pos - bb.pos), lk ? lk->tension : 0.0);
        }
        const Scalar gain = -rb.vel.x * kTickDt / yards(1); // yd toward the QB this tick
        if (!pair.engaged()) { l.v_free += gain; l.t_free += kTickDt; }
        else if (pair.move().move != RushMove::None) { l.v_move += gain; l.t_move += kTickDt; }
        else { l.v_push += gain; l.t_push += kTickDt; }
        if (l.press_t <= 0 && length(rb.pos - qb) < yards(2)) l.press_t = w.time();
        if (mark < 7 && w.time() >= Scalar(0.5) * Scalar(mark) - Scalar(1e-4)) {
            l.bx[mark] = -w.body(b).pos.x / yards(1);
            l.rx[mark] = -rb.pos.x / yards(1);
            l.held[mark] = pair.engaged();
            ++mark;
        }
    }
    std::lock_guard<std::mutex> lock(m);
    for (int k = 0; k < 7; ++k) { a.bx[k] += l.bx[k]; a.rx[k] += l.rx[k]; a.held[k] += l.held[k]; }
    a.n += 1;
    a.v_move += l.v_move; a.t_move += l.t_move; a.v_push += l.v_push; a.t_push += l.t_push; a.v_free += l.v_free; a.t_free += l.t_free;
    a.shed += pair.shed_time() >= 0;
    if (l.press_t > 0) { a.press += 1; a.press_t += l.press_t; }
}

} // namespace

int run_pocketlab(int reps)
{
    const int lv[3][2] = {{75, 75}, {60, 90}, {90, 60}};
    for (const auto& pr : lv) {
        LabAcc a;
        std::mutex m;
        for (int i = 0; i < reps; ++i) one_rep(at_level(pr[0]), at_level(pr[1]), 7000 + std::uint64_t(i) * 131, a, m);
        const double n = a.n > 0 ? a.n : 1;
        std::printf("guard %d vs tackle %d, %d reps (the QB at 7 yd)\n", pr[0], pr[1], reps);
        std::printf("  time        ");
        for (int k = 0; k < 7; ++k) std::printf("  %4.1f s", 0.5 * k);
        std::printf("\n  guard depth ");
        for (int k = 0; k < 7; ++k) std::printf("  %5.2f", a.bx[k] / n);
        std::printf("\n  tackle depth");
        for (int k = 0; k < 7; ++k) std::printf("  %5.2f", a.rx[k] / n);
        std::printf("\n  engaged     ");
        for (int k = 0; k < 7; ++k) std::printf("  %4.0f%%", 100 * a.held[k] / n);
        std::printf("\n  the tackle gains: in a move %.2f yd/s (%.0f%% of the time), only pushing %.2f yd/s (%.0f%%), free %.2f yd/s (%.0f%%)\n",
                    a.v_move / (a.t_move > 0 ? a.t_move : 1), 100 * a.t_move / (3.05 * n), a.v_push / (a.t_push > 0 ? a.t_push : 1), 100 * a.t_push / (3.05 * n),
                    a.v_free / (a.t_free > 0 ? a.t_free : 1), 100 * a.t_free / (3.05 * n));
        std::printf("  shed %.0f%% of reps; within 2 yd of the QB by 3 s %.0f%% (at %.2f s)\n\n", 100 * a.shed / n, 100 * a.press / n, a.press > 0 ? a.press_t / a.press : 0.0);
    }
    return 0;
}
