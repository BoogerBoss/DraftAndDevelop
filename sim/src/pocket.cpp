// The QB in the pocket (docs/research/football-philosophy/12-deep-qb-reads.md 7.1-7.3): step up,
// escape, scramble, throw it away, slip a sack. Read engine only (the classic QB keeps his slide).
//
// Ratings: pocket presence is its own rating (QbRatings::pocket, #34 fix pass); throw on the run (#89 E) and
// break sack (#89 T2-24) are the QB's own; the tendencies (scramble, throw away) are
// QbRatings::scramble / throw_away (#74).

#include "footballsim/passplay.h"
#include "footballsim/curve.h"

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

constexpr Scalar kSpeedFactor = Scalar(0.25); // at QB speed 70 (the full card, #92: + his speed - 0.70; unsent 70)
constexpr Scalar kBreakSack = Scalar(1.5); // (#34 step 4, T: 0.5 -> 0.7, slipping 0.15 -> 0.19 at 75, for the flatter line's sacks; Rob 2026-11-22 re-centre after league-average scrambles: 0.7 -> 1.3, 0.31; QB realism Q2 later reads: 1.5, 0.35)
constexpr Scalar kBreakSackR = Scalar(0.8); // #89 T2-24: + 0.8 x (break sack - 0.75) on the slip roll
constexpr Scalar kScrambleChance = Scalar(0.2); // per check at tendency 10 (Rob 2026-11-22: 10 scrambles at the league average; pass timing rework 0.6 -> 0.2 once the interior held and the lane ahead opened)
constexpr Scalar kScrambleLane = Scalar(2.5);   // yd: nobody this close to the spot 5 yd ahead
constexpr Scalar kScrambleMid = Scalar(2.0);   // yd: ...and nobody this close to the spot halfway there
constexpr Scalar kScrambleMan = Scalar(1.6);   // against man (he reads it): the backs are turned, the lanes stay open longer
constexpr Scalar kScrambleChase = Scalar(3.0); // yd: he doesn't take off with a free rusher this close (he'd be run down behind the line)
constexpr Scalar kScrambleAfter = Scalar(0.6); // s after the set: the early look (about when his first read is gone; by the clock, so fast mode plays it the same)
constexpr Scalar kScrambleEarly = Scalar(1);   // once his first read is gone: x this x tendency (0..1)
constexpr Scalar kStepUpRoom = Scalar(3.0);    // yd: he steps up only with no rusher this close in front
constexpr Scalar kThrowAway = Scalar(1.3);      // the throwaway chance at tendency 10 (Rob 2026-11-22: league average)

} // namespace

// Movement after the drop: escape (a rusher closing, an open lane), else step up (the edge
// closing behind him, nothing in front), else the slide. Then the scramble check.
Input PassPlay::pocket_ai(Input move, Scalar set, bool steps_done)
{
    if (!setup_.full_line) return move;
    const Body& q = w_.body(qb_);
    const Scalar t = w_.time();
    const int tick = static_cast<int>(w_.tick());
    const Scalar r = unit(setup_.qb.pocket); // pocket presence
    const std::vector<BodyId> rushers = rush_bodies();

    // Escape (12 7.1): a rusher within 2 yd closing faster than 2 m/s, and a 60-degree lane (lateral
    // or forward, away from him first) with no rusher within 3 yd.
    if (!escape_ && t > Scalar(0.6)) {
        int threat = -1;
        for (std::size_t k = 0; k < rushers.size(); ++k) {
            const Body& b = w_.body(rushers[k]);
            if (b.is_down() || held_by_blocker(rushers[k])) continue;
            const Vec2 to_q = q.pos - b.pos;
            const Scalar d = length(to_q);
            // #89 B: he feels it at 2 + 2 x (pocket presence - 0.75) yd (2.5 at 99, 1.3 at 40); #184 item 78: +-0.5 yd a
            // rusher, and one he doesn't feel at all (8 / 15 / 25 / 40%, twice for one behind him or on his blind side).
            if (unfelt(rushers[k])) continue;
            const Scalar per = (static_cast<Scalar>((rushers[k] * 2654435761u) % 1000) / 1000 - Scalar(0.5)) * yards(1);
            if (d < yards(2 + 2 * (r - Scalar(0.75))) + per && dot(b.vel - q.vel, normalized_or(to_q, {-1, 0})) > 2) threat = static_cast<int>(k);
        }
        // #184 item 80 (marked for tuning): the rated slide - the smallest move that works, right 90 / 80 / 65 / 50% by
        // pocket presence (a roll every 0.3 s); wrong is too small (he holds 0.3 s) or too big (he bails early, back and away).
        bool bail = false;
        if (threat >= 0 && tick < slide_hold_) threat = -1;
        else if (threat >= 0 && tick >= slide_next_) {
            slide_next_ = tick + 18;
            if (rng01() >= rating_curve(setup_.qb.pocket, Scalar(0.90), Scalar(0.80), Scalar(0.65), Scalar(0.50))) {
                if (rng01() < Scalar(0.5)) {
                    slide_hold_ = tick + 18;
                    threat = -1;
                } else {
                    bail = true;
                }
            }
        }
        if (threat >= 0) {
            const Scalar away = w_.body(rushers[std::size_t(threat)]).pos.y >= q.pos.y ? Scalar(-1) : Scalar(1);
            const Vec2 lanes[5] = {{0, away}, {Scalar(0.7), Scalar(0.7) * away}, {1, 0}, {Scalar(0.7), -Scalar(0.7) * away}, {0, -away}};
            // #89 B: under 75 pocket presence, with chance 1.2 x (0.75 - pocket presence) (0.42 at 40) he bails
            // backwards and away instead of finding a lane.
            if (bail || rng01() < rating_curve(setup_.qb.pocket, Scalar(0.08), Scalar(0.15), Scalar(0.30), Scalar(0.50))) { // #184 item 79: 8 / 15 / 30 / 50%
                escape_ = true;
                escape_dir_ = Vec2{-Scalar(0.7), Scalar(0.7) * away};
                report_.escaped = true;
                eyes_drop(); // #184 item 81
            }
            for (const Vec2& lane : lanes) {
                if (escape_) break;
                bool open = true;
                for (BodyId id : rushers) {
                    const Vec2 rel = w_.body(id).pos - q.pos;
                    const Scalar d = length(rel);
                    if (d < yards(3) && dot(normalized_or(rel, lane), lane) > Scalar(0.866)) open = false;
                }
                if (open) {
                    escape_ = true;
                    escape_dir_ = lane;
                    report_.escaped = true;
                    eyes_drop(); // #184 item 81
                    break;
                }
            }
        }
    }

    // Scramble (12 7.2): checked every 0.1 s once his reads are done (or he's escaped past his
    // first step, or it's man with nobody underneath within 7 yd of the middle) - if the point 5 yd
    // ahead along his lane has nobody within kScrambleLane, halfway there nobody within kScrambleMid,
    // and no rusher within kScrambleChase of him, he goes with chance kScrambleChance x the scramble
    // lean (tendency_lean: x0.2 at 0, x1 at 50, x1.8 at 100; #74) x (0.5 + speed), x kScrambleMan
    // against man (rulebook section 14, "The pocket").
    if (!scramble_ && tick % 6 == 0 && t > set) {
        bool man_bonus = false;
        if (man_read_) {
            man_bonus = true;
            for (int i = 0; i < 7; ++i) {
                const Vec2 p = w_.body(defenders_[std::size_t(i)]).pos;
                if (p.x > yards(1) && p.x < yards(10) && abs(p.y) < yards(7)) man_bonus = false;
            }
        }
        // The early look (#74; Rob 2026-11-22): from kScrambleAfter s after the set (at once if he reads
        // man) he also looks to run before his reads are done, the chance x the tendency (0..1).
        const Scalar ts = unit(setup_.qb.scramble);
        const bool usual = steps_done || escape_ || man_bonus;
        const bool early = !usual && t >= set + (man_read_ ? Scalar(0) : kScrambleAfter);
        if (usual || early) { // T: the research waits for his first step to pass after an escape
            const Vec2 dir = escape_ ? normalized_or(escape_dir_ + Vec2{1, 0}, {1, 0}) : Vec2{1, 0};
            const Vec2 spot = q.pos + dir * yards(5), mid = q.pos + dir * yards(2.5);
            // #89 B: under 75 pocket presence he misjudges the lane: it needs only x(1 - (0.75 - pocket presence))
            // of the room (0.65 at 40), so he runs into the crowd.
            const Scalar judge = lane_judge_; // #184 item 79: a random error either way, +-10 / 20 / 35 / 50% of the room
            bool open = true;
            for (const Body& b : w_.bodies())
                if (b.side == Side::Defense && !b.is_down() && (length(b.pos - spot) < yards(kScrambleLane) * judge || length(b.pos - mid) < yards(kScrambleMid) * judge)) open = false; // T: research 5 yd; the midpoint too (Rob 2026-11-22: he was run down on the way)
            if (open && (!setup_.full_line || nearest_rusher() > yards(kScrambleChase)) && rng01() < kScrambleChance * tendency_lean(setup_.qb.scramble) * (Scalar(0.5) + max(Scalar(0), kSpeedFactor + unit(setup_.qb.card.get(Rating::Speed, 70)) - Scalar(0.70))) * /* (his speed, #92: 70 as before) */ (early ? kScrambleEarly * ts : Scalar(1)) * (man_read_ ? kScrambleMan : Scalar(1)) * setup_.scramble_scale) {
                scramble_ = true;
                scramble_dir_ = dir;
            }
        }
    }
    if (scramble_) {
        // Downhill through his lane; past half a yard beyond the line he's a ball carrier.
        return Input::from_stick(normalized_or(scramble_dir_ + Vec2{Scalar(0.6), 0}, {1, 0}), kButtonSprint);
    }
    if (escape_) {
        // Out of the pocket at a sprint, staying behind the line (he keeps reading on the move).
        Vec2 to = q.pos + escape_dir_ * yards(3);
        to.x = min(to.x, -yards(1.5));
        to.y = clamp(to.y, -yards(18), yards(18));
        return Input::from_stick(steer_to(q.pos, to, Scalar(0.5)), kButtonSprint);
    }

    // Step up (12 7.1): an end outside the tackle level with or behind him, nobody within 2 yd in
    // front: a yard and a half up at 60% speed, 0.25 - 0.15 x pocket presence s after he sees it.
    bool edge_behind = false, front_clear = true;
    for (int k : {0, 3}) {
        if (dropping(k)) continue;
        const Body& b = w_.body(dl_[std::size_t(k)]);
        if (abs(b.pos.y) > Scalar(2.8) && b.pos.x <= q.pos.x + yards(1)) edge_behind = true;
    }
    // (Pass timing rework: room in front is kStepUpRoom; at 2 yd he climbed until a tackle was in his face,
    // and 65% of pressures came from the interior with the QB 5.2 yd deep.)
    for (BodyId id : rushers) {
        const Vec2 rel = w_.body(id).pos - q.pos;
        if (rel.x > 0 && length(rel) < yards(kStepUpRoom)) front_clear = false;
    }
    // #184 item 80: the step up's wrong moves - too small (he holds 0.3 s more), too big (he escapes, away from the edge),
    // or, with the front not clear, he climbs into the interior rush anyway.
    const Scalar slide_right = rating_curve(setup_.qb.pocket, Scalar(0.90), Scalar(0.80), Scalar(0.65), Scalar(0.50));
    if (edge_behind && !front_clear && t > Scalar(0.6) && !escape_ && tick >= slide_next_) {
        slide_next_ = tick + 18;
        if (rng01() >= slide_right && rng01() < Scalar(0.5)) climb_until_ = tick + 18;
    }
    if (tick < climb_until_ && !escape_) {
        const Vec2 to{min(q.pos.x + yards(1.5), -yards(kPocketFloor)), q.pos.y};
        return Input::from_stick(steer_to(q.pos, to, Scalar(0.5)) * Scalar(0.6));
    }
    if (edge_behind && front_clear && t > Scalar(0.6)) {
        if (step_up_tick_ < 0) {
            step_up_tick_ = tick + static_cast<int>(std::lround((Scalar(0.25) - Scalar(0.15) * r) * kTicksPerSecond));
            eyes_drop(); // #184 item 81
            if (rng01() >= slide_right) {
                if (rng01() < Scalar(0.5)) {
                    step_up_tick_ += 18; // too small
                } else if (!escape_) {   // too big
                    escape_ = true;
                    escape_dir_ = Vec2{Scalar(0.3), q.pos.y >= 0 ? Scalar(1) : Scalar(-1)};
                    report_.escaped = true;
                }
            }
        }
        if (tick >= step_up_tick_) {
            const Vec2 to{min(q.pos.x + yards(1.5), -yards(kPocketFloor)), q.pos.y};
            return Input::from_stick(steer_to(q.pos, to, Scalar(0.5)) * Scalar(0.6));
        }
    } else {
        step_up_tick_ = -1;
    }
    return move;
}

// Throw it away (12 7.3): every 0.1 s with chance (0.06 + 0.15 x progressions) x the throw-away lean (#74), to the
// sideline past the receiver nearest it. #184 items 94, 95: intentional grounding is called when he throws it away
// under pressure (at his breaking point) with no eligible receiver within 10 yd of where it lands - not outside the
// tackle box with the ball reaching the line (the throw-away spot is 4 yd past it), and no pressure, no grounding.
// The scramble lane as he judges it (#184 item 79's misjudgment): nobody near the spot 5 yd on or halfway there.
bool PassPlay::lane_open(Vec2 spot, Vec2 mid) const
{
    for (const Body& b : w_.bodies())
        if (b.side == Side::Defense && !b.is_down() && (length(b.pos - spot) < yards(kScrambleLane) * lane_judge_ || length(b.pos - mid) < yards(kScrambleMid) * lane_judge_)) return false;
    return true;
}

bool PassPlay::away_would_ground() const
{
    int wide = 0;
    for (int i = 0; i < 5; ++i)
        if (abs(w_.body(receivers_[std::size_t(i)]).pos.y) > abs(w_.body(receivers_[std::size_t(wide)]).pos.y)) wide = i;
    const Vec2 spot{yards(4), (w_.body(receivers_[std::size_t(wide)]).pos.y >= 0 ? 1 : -1) * Scalar(27.4)};
    bool near = false;
    for (BodyId id : receivers_)
        if (length(w_.body(id).pos - spot) < yards(10)) near = true;
    const bool outside_box = abs(w_.body(qb_).pos.y) >= Scalar(2.8) || escape_;
    return !near && !outside_box && heat_panic();
}

bool PassPlay::maybe_throw_away(bool force)
{
    const Scalar r = unit(setup_.qb.pocket); // (#89 one owner, Rob 2026-12-02: pocket presence: throwing it away)
    // (T: rolled every 0.1 s, not every tick - per tick, a QB past his reads threw it away within a
    // few hundredths and sacks fell to 4.5%.) #184 item 93: the pressure pick forces it (no roll).
    if (!force && (w_.tick() % 6 != 0 || rng01() >= kThrowAway * (Scalar(0.06) + Scalar(0.15) * r) * (Scalar(0.6) + Scalar(0.8) * unit(setup_.qb.throw_away)) /* half the lean: evening the ends */)) return false;
    int wide = 0;
    for (int i = 0; i < 5; ++i)
        if (abs(w_.body(receivers_[std::size_t(i)]).pos.y) > abs(w_.body(receivers_[std::size_t(wide)]).pos.y)) wide = i;
    if (away_would_ground()) {
        report_.grounding = true;
        report_.grounding_back = max(Scalar(0), -w_.body(qb_).pos.x / kMetresPerYard);
    }
    throw_to(wide, ThrowType::Bullet, true);
    return true;
}

// At arm's reach (12 7.3): one roll per rusher to slip him, 0.05 + 0.20 x break sack (0.15 at the
// league-average 0.5), plus 0.6 x (pocket presence - 0.75) (#34 fix pass: he felt it coming and
// slid away), plus 0.8 x (break sack - 0.75) (#89 T2-24: he shook the hand off; at least 0.03); then he's free of
// that rusher for 0.5 s and escapes.
bool PassPlay::slips_sack(BodyId rusher)
{
    if (setup_.classic_qb) return false;
    const int tick = static_cast<int>(w_.tick());
    if (rusher == slipped_ && tick < slipped_until_) return true;
    if (sack_rolled_[rusher]) return false;
    sack_rolled_[rusher] = true;
    // #184 item 114 (break sack, Locked 2026-12-08; marked for tuning): 50 / 35 / 20 / 10% at 99 / 75 / 50 / 30 break sack,
    // continuous, x the rusher's top-heavy tackling (x0.40 / 1.0 / 1.3 / 1.6). (Pocket presence no longer adds: item 115,
    // it picks what he does after. #184 item 78: x0.6 for a rusher he didn't feel.)
    int tk = 75;
    for (std::size_t k = 0; k < 4; ++k)
        if (dl_[k] == rusher) tk = setup_.rush[k].tackle_r();
    for (std::size_t k = 0; k < 7; ++k)
        if (defenders_[k] == rusher) tk = setup_.defenders[k].tackling;
    const Scalar p_slip = rating_curve(setup_.qb.break_sack_r(), Scalar(0.5), Scalar(0.35), Scalar(0.2), Scalar(0.1)) * top_heavy(tk, Scalar(3.8), Scalar(1.05))
                          * (rusher < unfelt_.size() && unfelt_[rusher] == 2 ? Scalar(0.6) : Scalar(1)); // #184 item 78
    if (rng01() >= p_slip) return false;
    slipped_ = rusher;
    slipped_until_ = tick + 30;
    report_.sack_avoided = true;
    if (!escape_) {
        const Vec2 rel = w_.body(qb_).pos - w_.body(rusher).pos;
        escape_ = true;
        escape_dir_ = normalized_or(Vec2{Scalar(0.3), rel.y}, {0, 1});
        report_.escaped = true;
    }
    return true;
}

} // namespace fsim
