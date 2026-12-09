// Gap runs with pulling linemen (docs/research/football-philosophy/11-deep-fronts-run-engine.md
// 6.4-6.9, 8.5-8.7; Phase A step 4b): power, counter and trap with today's five linemen and one
// back, against the even front (ends outside the tackles, tackles shading the centre).
//
// Slots by play side p (+1 left): defensive linemen 0 = the play-side end (EMOL), 1 = the
// play-side tackle, 2 = the backside tackle, 3 = the backside end; offensive linemen 0 = the
// play-side tackle, 1 = the play-side guard, 2 = the centre, 3 = the backside guard, 4 = the
// backside tackle.
//
//  Power:   PST base on the end, PSG down on the tackle, C blocks back, BSG pulls and wraps up
//           through the hole to the first linebacker, BST hinges on the backside end.
//  Counter: the back takes a counter step; PSG down, C blocks back, BSG pulls and kicks out the
//           end (or logs him if he squeezed or spilled inside), BST pulls and wraps, PST climbs;
//           the backside end is unblocked.
//  Trap:    the play-side tackle is left unblocked on purpose and trapped by the BSG; PST base on
//           the end, PSG climbs, C blocks back on the backside tackle, BST hinges on the backside
//           end.

#include "footballsim/passplay.h"

#include <algorithm>
#include <cmath>

namespace fsim {

namespace {

Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }

Vec2 steer_to(Vec2 from, Vec2 to, Scalar slow_radius)
{
    const Vec2 d = to - from;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return {};
    return d / dist * min(Scalar(1), dist / slow_radius);
}

constexpr Scalar kOlY[5] = {Scalar(2.8), Scalar(1.4), Scalar(0), Scalar(-1.4), Scalar(-2.8)}; // m
constexpr Scalar kPullX = Scalar(-1.6); // the pull path: a yard behind the line's heels (m)

void set_input(std::vector<BodyInput>& frame, BodyId id, Input in)
{
    for (BodyInput& bi : frame) {
        if (bi.id == id) {
            bi.input = in;
            return;
        }
    }
    frame.push_back({id, in});
}

} // namespace

// Before the pairs are built: who blocks whom.
void PassPlay::plan_gap_blocks(const RunConcept& rc)
{
    gap_scheme_ = true;
    run_side_ = rc.hole_y >= 0 ? 1 : -1;
    const int p = run_side_;
    auto D = [p](int i) { return p > 0 ? i : 3 - i; };
    auto O = [p](int i) { return p > 0 ? i : 4 - i; };
    emol_ = D(0);
    puller_count_ = 0;
    auto pull = [&](int ol, PullKind kind, int pair) {
        Puller& q = pullers_[std::size_t(puller_count_++)];
        q.ol = ol;
        q.kind = kind;
        q.pair = pair;
    };
    switch (rc.scheme) {
    case RunScheme::Power:
        pair_ol_[std::size_t(D(0))] = O(0); // base on the end
        pair_ol_[std::size_t(D(1))] = O(1); // down
        pair_ol_[std::size_t(D(2))] = O(2); // the centre blocks back
        pair_ol_[std::size_t(D(3))] = O(4); // hinge on the backside end
        pull(O(3), PullKind::Wrap, -1);
        break;
    case RunScheme::Counter:
        pair_ol_[std::size_t(D(0))] = O(3); // the backside guard kicks the end
        pair_ol_[std::size_t(D(1))] = O(1); // down
        pair_ol_[std::size_t(D(2))] = O(2); // the centre blocks back
        pair_ol_[std::size_t(D(3))] = O(4); // nobody: the backside tackle pulls
        pull(O(3), PullKind::Kick, D(0));
        pull(O(4), PullKind::Wrap, -1);
        climbers_[0] = O(0);
        break;
    case RunScheme::Trap:
        // Against our even front the backside tackle shades the centre, so the centre blocks back
        // on him (a down block from the backside tackle would drive him into the trap hole) and
        // the backside tackle hinges on the end.
        pair_ol_[std::size_t(D(0))] = O(0); // base on the end
        pair_ol_[std::size_t(D(1))] = O(3); // the trap
        pair_ol_[std::size_t(D(2))] = O(2); // the centre blocks back
        pair_ol_[std::size_t(D(3))] = O(4); // hinge on the backside end
        pull(O(3), PullKind::Trap, D(1));
        climbers_[0] = O(1);
        break;
    default: break;
    }
}

// After the pairs are built: each block type's roll (11 6.5), the pullers' late hands, the
// defenders left unblocked, the end's fit (spill or box) and the trapped lineman's read.
void PassPlay::setup_gap_pairs()
{
    const int p = run_side_;
    auto D = [p](int i) { return std::size_t(p > 0 ? i : 3 - i); };
    switch (scheme_) {
    case RunScheme::Power:
        pairs_[D(0)]->set_run_roll(Scalar(0.18), Scalar(0.5), Scalar(0.20)); // base vs head-up
        pairs_[D(1)]->set_run_roll(Scalar(0.10), Scalar(0.4), Scalar(0.10)); // down: the angle helps the blocker (T: late shed 0.10, research 0.15)
        // Block back (T: the research's 0.28 + 0.5e is against a 3-technique across the gap; our
        // tackles shade the centre: penetration 0.15 + 0.5e, late shed 0.15 + 0.5e).
        pairs_[D(2)]->set_run_roll(Scalar(0.15), Scalar(0.5), Scalar(0.15));
        // The backside tackle hinges on the end from the snap (T: the research leaves him
        // unblocked to be out-run, but our pursuit takes perfect angles and the back is slower).
        pairs_[D(3)]->set_run_roll(Scalar(0.16), Scalar(0.5), Scalar(0.25));
        break;
    case RunScheme::Counter:
        pairs_[D(0)]->set_late();
        pairs_[D(0)]->set_drive(normalized_or(Vec2{Scalar(0.5), Scalar(p)}, {1, 0})); // the kick-out drives him out (11 6.8)
        pairs_[D(1)]->set_run_roll(Scalar(0.10), Scalar(0.4), Scalar(0.10));
        pairs_[D(2)]->set_run_roll(Scalar(0.15), Scalar(0.5), Scalar(0.15)); // block back (T, as power)
        pair_off_[D(3)] = true;                                                // the backside end: unblocked (the tackle pulls)
        pairs_[D(3)]->set_inactive();
        break;
    case RunScheme::Trap:
        pairs_[D(0)]->set_run_roll(Scalar(0.18), Scalar(0.5), Scalar(0.20));
        pairs_[D(1)]->set_late();
        pairs_[D(1)]->set_drive(normalized_or(Vec2{Scalar(0.5), Scalar(p)}, {1, 0})); // the trap drives him out
        pairs_[D(2)]->set_run_roll(Scalar(0.15), Scalar(0.5), Scalar(0.15)); // block back (T, as power)
        pairs_[D(3)]->set_run_roll(Scalar(0.16), Scalar(0.5), Scalar(0.25)); // hinge on the end (T, as power)
        break;
    default: break;
    }
    // The backside end, unblocked on every gap run (11 6.9): he holds his spot at the line until
    // the handoff, then chases from behind (no crash at the mesh: that's the zone read's end).
    end_crash_ = false;
    end_spot_y_ = dl_start_y_[D(3)];
    // The end's technique against a puller (11 4.5: a spill team wrong-arms, a box team keeps his
    // outside arm free; T: half and half until the coordinator has the dial).
    spill_ = w_.rng().next_unit() < Scalar(0.5);
    // The trapped lineman feels no block: he squeezes (closes inside, meets the trapper at the line)
    // with chance 0.25 + 0.5 x recognition - 0.3 x shoots gaps (anticipation stands in for
    // recognition, shoots gaps 0.5 for linemen until they have it).
    if (scheme_ == RunScheme::Trap) {
        const LinemanRatings& tr = setup_.rush[D(1)];
        trap_squeeze_ = w_.rng().next_unit() < Scalar(0.25) + Scalar(0.5) * unit(tr.recog_r()) - Scalar(0.15); // #184 items 37, 42: his play recognition
    }
}

// Linebackers read the pull (11 8.5): each box linebacker follows the guard with chance
// 0.39 + 0.55 x play recognition (#184 item 40: a 50 misfits 1 in 3) - the play-side one to the hole, the backside one into the gap
// the puller left. On counter a linebacker who misreads the counter step loses 0.2 s (chance
// 0.45 x (1 - play recognition)).
void PassPlay::gap_pull_reads()
{
    const RunConcept& rc = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
    const Scalar p = Scalar(run_side_);
    const Scalar vacated = kOlY[run_side_ > 0 ? 3 : 1];
    for (int i = 0; i < 7; ++i) {
        const std::size_t u = std::size_t(i);
        if (fit_[u] != RunFit::Gap || roles_[u].job == Job::Blitz) continue;
        const Scalar r = unit(setup_.defenders[u].play_recognition);
        if (w_.rng().next_unit() < Scalar(0.39) + Scalar(0.55) * r /* #184 item 40 (final tuning): a 50 misfits 1 run in 3 (was 0.35: 37.5%) */) gap_y_[u] = gap_y_[u] * p >= 0 ? yards(rc.hole_y) : vacated;
        if (scheme_ == RunScheme::Counter && w_.rng().next_unit() < Scalar(0.45) * (1 - r)) run_seen_[u] += 12;
    }
}

// The pullers, the climbers, and the end / trapped lineman before the puller gets there.
void PassPlay::gap_line_inputs(std::vector<BodyInput>& frame)
{
    const Scalar p = Scalar(run_side_);
    const RunConcept& rc = run_book()[static_cast<std::size_t>(setup_.run) % run_book().size()];
    const int tick = static_cast<int>(w_.tick());

    for (int q = 0; q < puller_count_; ++q) {
        Puller& pl = pullers_[std::size_t(q)];
        const BodyId me = ol_[std::size_t(pl.ol)];
        const Body& b = w_.body(me);
        if (b.is_down()) continue;
        if (pl.pair >= 0 && pairs_[std::size_t(pl.pair)]->engaged()) continue; // on him: the pair's block
        Vec2 target;
        if (pl.kind == PullKind::Wrap) {
            // Turn up through the hole, then the first linebacker in a 3-yard window; nobody there
            // 0.4 s after turning up: on to the alley player. Blocked by a pile: he's stuck in it.
            if (piled_ && pl.up) {
                set_input(frame, me, Input{});
                continue;
            }
            // He turns up at the designed hole (just outside the last down block), wherever the
            // back ends up going.
            const Scalar aim = yards(rc.hole_y);
            target = {Scalar(0.3), aim};
            if (pl.up) {
                if (pl.lb < 0) {
                    Scalar best = 1e9;
                    for (int i = 0; i < 7; ++i) {
                        const Body& d = w_.body(defenders_[std::size_t(i)]);
                        if (d.is_down() || d.pos.x < 0 || d.pos.x > yards(6) || abs(d.pos.y - aim) > yards(3)) continue;
                        const Scalar dd = length(d.pos - b.pos);
                        if (dd < best) {
                            best = dd;
                            pl.lb = i;
                        }
                    }
                    if (pl.lb < 0 && tick > pl.up_tick + 24) {
                        for (int i = 0; i < 7; ++i) {
                            const Body& d = w_.body(defenders_[std::size_t(i)]);
                            if (d.is_down() || d.pos.x < 0 || d.pos.y * p < 0) continue;
                            const Scalar dd = length(d.pos - b.pos);
                            if (dd < best) {
                                best = dd;
                                pl.lb = i;
                            }
                        }
                    }
                }
                target = pl.lb >= 0 ? w_.body(defenders_[std::size_t(pl.lb)]).pos : Vec2{yards(3), aim};
            }
        } else {
            // Kick / trap: the defender's inside shoulder (the trap hits the near hip from the
            // backside).
            const Body& d = w_.body(dl_[std::size_t(pl.pair)]);
            target = d.pos + Vec2{Scalar(-0.1), -p * Scalar(0.25)}; // into his inside half: hands lock inside 1.05 m
            // Kick or log (11 6.8), decided within 2 yards of the end: squeezed inside the last
            // down block plus a yard, or spilling and already inside the puller -> log him (seal
            // him in; the ball goes outside).
            if (pl.kind == PullKind::Kick && !log_ && length(d.pos - b.pos) < yards(2)) {
                const Scalar last_down = w_.body(ol_[std::size_t(run_side_ > 0 ? 1 : 3)]).pos.y;
                if (d.pos.y * p < last_down * p + yards(1) || (spill_ && d.pos.y * p < b.pos.y * p)) {
                    log_ = true;
                    gap_key_ = 1;
                }
            }
        }
        // The path: a flat pull a yard behind the line, then square up into it 1.5 yards before
        // the turn (T: full speed - the research's 85% got him to the end at 1.5 s, not 0.9-1.2).
        // On the lateral leg he steers against his own momentum (aims 0.25 s of his velocity
        // short), so a heavy man turns up where he means to instead of running past it.
        Input in;
        const Vec2 damp = b.vel * Scalar(0.25);
        // A second puller (counter's tackle, who wraps inside the kick) runs 0.8 m deeper so he
        // doesn't run up the first one's back.
        const Scalar path_x = q > 0 ? kPullX - Scalar(0.8) : kPullX;
        if (!pl.up && abs(b.pos.y - target.y) > yards(1.5)) {
            in = Input::from_stick(steer_to(b.pos + damp, {path_x, target.y}, Scalar(1.0)), kButtonSprint);
        } else {
            if (!pl.up) {
                pl.up = true;
                pl.up_tick = tick;
            }
            in = Input::from_stick(steer_to(b.pos, target, Scalar(0.3)), kButtonSprint); // turned up: straight into him
        }
        set_input(frame, me, in);
    }

    climber_inputs(frame);

    // Until the puller gets there, the defender he's coming for plays his technique at the line:
    // the end boxes (squeezes a yard, outside arm free) or spills (attacks the puller's inside
    // half); the trapped tackle squeezes into the line or comes upfield. He only leaves it to
    // tackle a back who comes within 2.5 yards of him.
    for (int q = 0; q < puller_count_; ++q) {
        const Puller& pl = pullers_[std::size_t(q)];
        if (pl.pair < 0 || pl.contested || pairs_[std::size_t(pl.pair)]->engaged()) continue;
        const BodyId id = dl_[std::size_t(pl.pair)];
        const Body& d = w_.body(id);
        if (contact_ && length(w_.body(carrier_).pos - d.pos) < yards(2.5)) continue;
        Vec2 spot;
        if (pl.kind == PullKind::Kick) {
            const Body& pb = w_.body(ol_[std::size_t(pl.ol)]);
            spot = spill_ && pl.up ? pb.pos + Vec2{Scalar(0.4), p * Scalar(0.3)} : Vec2{Scalar(0.4), dl_start_y_[std::size_t(pl.pair)] - p * yards(1)};
        } else {
            spot = trap_squeeze_ ? Vec2{Scalar(0.3), dl_start_y_[std::size_t(pl.pair)] - p * yards(0.5)} : Vec2{-yards(1.5), dl_start_y_[std::size_t(pl.pair)]};
        }
        set_input(frame, id, Input::from_stick(steer_to(d.pos, spot, Scalar(0.3)), kButtonSprint));
    }
}

// Climbers (gap runs; any run where the tight end freed a tackle): the nearest linebacker nobody
// else has.
void PassPlay::climber_inputs(std::vector<BodyInput>& frame)
{
    for (int c : climbers_) {
        if (c < 0) continue;
        const Body& b = w_.body(ol_[std::size_t(c)]);
        Vec2 to = b.pos + Vec2{yards(3), 0};
        Scalar best = 1e9;
        for (int i = 0; i < 7; ++i) {
            const Body& d = w_.body(defenders_[std::size_t(i)]);
            if (d.is_down() || d.pos.x < b.pos.x - Scalar(1)) continue;
            const Scalar dd = length(d.pos - b.pos);
            bool taken = false;
            for (int q = 0; q < puller_count_; ++q) taken = taken || pullers_[std::size_t(q)].lb == i;
            if (!taken && dd < best) {
                best = dd;
                to = d.pos;
            }
        }
        set_input(frame, ol_[std::size_t(c)], Input::from_stick(steer_to(b.pos, to, Scalar(0.4)), kButtonSprint));
    }
}

// When a kick or trap puller's hands meet his man: the contest (11 6.8).
void PassPlay::gap_contests()
{
    const int tick = static_cast<int>(w_.tick());
    for (int q = 0; q < puller_count_; ++q) {
        Puller& pl = pullers_[std::size_t(q)];
        if (pl.pair < 0 || pl.contested) continue;
        RushPair& pair = *pairs_[std::size_t(pl.pair)];
        if (!pair.engaged()) continue;
        pl.contested = true;
        const LinemanRatings& pr = setup_.line[std::size_t(pl.ol)];
        const LinemanRatings& dr = setup_.rush[std::size_t(pl.pair)];
        const Scalar e = Scalar(0.5) * (strength_moment(dr.shed_r(), dr.strength) - strength_moment(pr.technique, pr.strength)) // (#92: his shed; #184 item 24)
                         + pair.collision_edge(); // #184 item 25: the collision
        const Scalar roll = w_.rng().next_unit();
        const int early = tick + 6 + static_cast<int>(w_.rng().next_below(12));
        const int late = tick + 36 + static_cast<int>(w_.rng().next_below(24));
        if (pl.kind == PullKind::Trap) {
            // Squeezed: he meets it at the line and wins about 45% of the time. Caught upfield: an
            // easy kick (his edge - 0.20, the down block's roll).
            if (trap_squeeze_) {
                pair.decide_run(roll < Scalar(0.45) ? early : -1);
            } else {
                const Scalar e2 = e - Scalar(0.2);
                const Scalar p_pen = clamp(Scalar(0.10) + Scalar(0.4) * e2, Scalar(0.02), Scalar(0.5));
                const Scalar p_shed = clamp(Scalar(0.15) + Scalar(0.5) * e2, Scalar(0.02), Scalar(0.5));
                pair.decide_run(roll < p_pen ? early : roll < p_pen + p_shed ? late : -1);
            }
            continue;
        }
        // Kick-out: logged already (sealed inside, the ball outside him); otherwise the kick
        // contest, e_k = his edge - 0.10 (the puller's momentum).
        if (log_) {
            pair.decide_run(-1);
            continue;
        }
        const Scalar ek = e - Scalar(0.10);
        if (!spill_) {
            // Box: kicked 0.55 - 0.5e_k, stalemate 0.30 (he gets off late), else he squeezes the
            // hole shut (off it at once; the ball has to find the linebackers' gaps inside).
            const Scalar kicked = clamp(Scalar(0.55) - Scalar(0.5) * ek, Scalar(0.02), Scalar(0.9));
            pair.decide_run(roll < kicked ? -1 : roll < kicked + Scalar(0.30) ? late : early);
            gap_key_ = 0;
        } else {
            // Spill: kicked 0.45 - 0.5e_k, stalemate 0.20, else a pile at the line: the wrap is
            // blocked by it and the ball bounces outside to the force / alley.
            const Scalar kicked = clamp(Scalar(0.45) - Scalar(0.5) * ek, Scalar(0.02), Scalar(0.9));
            if (roll < kicked) {
                pair.decide_run(-1);
                gap_key_ = 0;
            } else if (roll < kicked + Scalar(0.20)) {
                pair.decide_run(late);
                gap_key_ = 0;
            } else {
                pair.decide_run(-1);
                piled_ = true;
                gap_key_ = 2;
            }
        }
    }
}

} // namespace fsim
