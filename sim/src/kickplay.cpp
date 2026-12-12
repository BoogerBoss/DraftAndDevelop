// Live kicking plays (Rob 2026-11-19; docs/rulebook.md section 24; research
// docs/research/football-philosophy/07-special-teams.md 1, 2, 3, 4, 9).
//
//  Kickoff (the dynamic kickoff): ten coverers on the receivers' 40, nine blockers in the setup
//  zone (30-35) and a second man deep, the returner in the landing zone. Everyone but the returner
//  is frozen until the ball comes down or he touches it; then the coverage runs its lanes and
//  squeezes, each blocker takes his man by count (outside-in) and walls him off, the returner
//  catches it and runs it back downhill.
//  Punt (spread punt): the gunners go at the snap against a vise each; the other eight protect and
//  release at the kick; the return team holds up at the line, then blocks. The returner fields it,
//  fair-catches it with the coverage on him, or lets it go inside the 10; a ball he leaves rolls and
//  is downed.
//  Field goal: the ball's flight from the hold to the uprights.

#include "footballsim/kickplay.h"
#include "footballsim/curve.h"

#include <algorithm>
#include <cmath>

#include "footballsim/physics.h"
#include "footballsim/tackledrill.h"

namespace fsim {

namespace {

Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }

constexpr Scalar kSideline = Scalar(24.38); // half of 53 1/3 yards
constexpr Scalar kGoal100 = Scalar(91.44);  // the kicking team's goal line (100 yd)

Vec2 steer_to(Vec2 from, Vec2 to, Scalar slow_radius)
{
    const Vec2 d = to - from;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return {};
    return d / dist * min(Scalar(1), dist / slow_radius);
}

// Roughly normal, mean 0, sd 1 (four uniforms).
Scalar gaussian(Pcg32& r) { return (r.next_unit() + r.next_unit() + r.next_unit() + r.next_unit() - 2) * Scalar(1.7320508); }

TacklerRatings tackler_of(const SkillRatings& s) { return TacklerRatings{s.tackling, s.pursuit, s.hit_power, s.willingness, s.motor, s.hit_or_wrap, s.aggression, s.reading_offense, s.card.get(Rating::Strength, 75)}; }

// Special teams (backlog #48).
constexpr Scalar kStCoachEdge = Scalar(0.45); // the coordinators' share of a block's edge (overnight queue Q3: 0.8 made a 98 coordinator +1.6 a game, 0.35 +0.44; T)
constexpr int kKickoffHold = 70;             // a kickoff return's block holds this many ticks longer (T: returns of 20.6 yd, NFL 25.9)
constexpr Scalar kSecondLevel = Scalar(12);
// The long snap (#89 T3-30; kickplay.h long_snap_time()). A bad punt snap: smothered (as a block) one time in
// kBadSnapLost, else kicked kBadSnapDelay s late, kBadSnapShort yd shorter and 0.4 s lower. A bad field-goal snap:
// the hold never gets down one time in kBadHoldLost (no kick), else the kick's line error x kBadHoldWild.
constexpr Scalar kSnapBase = Scalar(0.8), kSnapSpread = Scalar(0.4), kSnapBlock = Scalar(2), kBadSnap = Scalar(0.03);
constexpr Scalar kBadSnapLost = Scalar(0.2), kBadSnapDelay = Scalar(0.7), kBadSnapShort = Scalar(6);
constexpr Scalar kBadHoldLost = Scalar(0.4), kBadHoldWild = Scalar(1.8);
// Returns (#89 T3-31): a returner misjudges how soon the coverage gets to the catch by a normal error of sd
// kMisjudge x (1 - returns) s, drawn once a punt (a 50 0.4 s, a 99 none).
constexpr Scalar kMisjudge = Scalar(0.8);
constexpr Scalar kCoffinShare = Scalar(0.35);  // pinned punts aimed for the coffin corner (overnight queue Q2; T)
constexpr Scalar kLetGoInside = Scalar(7);    // the returner lets a punt landing inside his 7 go (backlog #48, T: inside the 10 - 19% of punts were downed, NFL 11.5%)
constexpr Scalar kHumanTakeOver = Scalar(0.3); // your return: the stick past this takes the returner from the AI
constexpr Scalar kFairCatchWithin = Scalar(0.55); // he calls a fair catch with a coverer this close in time (s; backlog #48, T: 0.7 gave 38% fair catches with the placement, NFL 27%)
constexpr Scalar kSidelineYd = Scalar(26.67); // the sideline from the middle, yards  // the safeties trail the wave by this many yards
constexpr int kViseBase = 12, kViseRange = 30; // a vise's jam on a gunner: 0.2-0.7 s (#48 tried 0.4-1.0 s: fair catches fell to 19%, NFL 27%)
constexpr int kPuntBlockBase = 30, kPuntBlockRange = 60; // a punt return's block at the return: 0.37-1.2 s (T: 0.5-1.5 s left 10-19 yd returns at 6%)

} // namespace

const char* to_string(KickResult r)
{
    switch (r) {
    case KickResult::Touchback: return "touchback";
    case KickResult::Returned: return "returned";
    case KickResult::ReturnTD: return "return touchdown";
    case KickResult::FairCatch: return "fair catch";
    case KickResult::Downed: return "downed";
    case KickResult::OutOfBounds: return "out of bounds";
    case KickResult::Short: return "short / out of bounds (40)";
    case KickResult::MuffLost: return "muffed, recovered by the kicking team";
    case KickResult::Blocked: return "blocked";
    }
    return "?";
}

KickPlay::KickPlay(const KickSetup& setup) : setup_(setup), w_(setup.seed)
{
    w_.set_step(setup.step_ticks, setup.substeps);
    w_.set_engage_arm(setup.engage_arm);
    w_.set_read_ahead(setup.read_ahead);
    w_.set_hold_scale(setup.hold_scale);
    man_.fill(-1);
    held_until_.fill(0);
    rolled_.fill(false);
    const Scalar s = setup.spot;
    KickerRatings kr = setup.kicker;
    SkillRatings ks;
    ks.speed = 55;
    ks.weight = kr.weight;
    const bool ko = setup.type == KickType::Kickoff;
    // The kicking team (Side::Defense: they tackle) and the return team (Side::Offense).
    kicker_ = w_.add_body(Side::Defense, skill_params(ks), {yards(ko ? s + 1 : s + 14), 0}, {-1, 0});
    for (int i = 0; i < 10; ++i) {
        Vec2 p;
        if (ko) {
            p = {yards(40), yards(-20 + Scalar(40) * Scalar(i) / 9)}; // across the receivers' 40, widest out
        } else if (i < 2) {
            p = {yards(s + 0.5), (i == 0 ? 1 : -1) * yards(22)}; // the gunners, split wide
        } else {
            const Scalar line[8][2] = {{0.5, 2}, {0.5, 1}, {0.5, 0}, {0.5, -1}, {0.5, -2}, {1.5, 3}, {1.5, -3}, {5, 0}}; // line, wings, the PP
            p = {yards(s + line[i - 2][0]), yards(line[i - 2][1])};
        }
        lane_[std::size_t(i)] = p.y;
        cover_[std::size_t(i)] = w_.add_body(Side::Defense, skill_params(setup.coverage[std::size_t(i)]), p, {-1, 0});
    }
    for (int i = 0; i < 10; ++i) {
        Vec2 p;
        if (ko) {
            const Scalar spots[10][2] = {{35, 16}, {35, 8}, {35, 0}, {35, -8}, {35, -16}, {30, 12}, {30, 4}, {30, -4}, {30, -12}, {18, 0}}; // the second man up at the 18
            p = {yards(spots[i][0]), yards(spots[i][1])};
        } else {
            const Scalar spots[10][2] = {{-1, 22}, {-1, -22}, {-1, 2}, {-1, 1}, {-1, 0}, {-1, -1}, {-1, -2}, {-1.5, 4}, {-1.5, -4}, {-12, 0}};
            p = {yards(s + spots[i][0]), yards(spots[i][1])};
        }
        block_[std::size_t(i)] = w_.add_body(Side::Offense, skill_params(setup.blockers[std::size_t(i)]), p, {1, 0});
    }
    const Vec2 rpos = ko ? Vec2{yards(3), 0} : Vec2{max(yards(5), yards(s - 45)), 0};
    returner_ = w_.add_body(Side::Offense, skill_params(setup.returner), rpos, {1, 0});
    // Who blocks whom, by count (outside-in on a kickoff: both sorted across the field). On a punt the
    // vises take the gunners and the rest the man across from them.
    std::array<int, 10> cv{}, bk{};
    for (int i = 0; i < 10; ++i) cv[std::size_t(i)] = bk[std::size_t(i)] = i;
    auto by_y = [&](const std::array<BodyId, 10>& ids) {
        return [&ids, this](int a, int b) { return w_.body(ids[std::size_t(a)]).pos.y < w_.body(ids[std::size_t(b)]).pos.y; };
    };
    if (ko) {
        std::stable_sort(cv.begin(), cv.end(), by_y(cover_));
        std::stable_sort(bk.begin(), bk.end(), by_y(block_));
    }
    for (int i = 0; i < 10; ++i) man_[std::size_t(bk[std::size_t(i)])] = cv[std::size_t(i)];
    if (ko) {
        kick_time_ = Scalar(0.3);
    } else {
        // The snap (0.8 s at long snap 75, #89 T3-30) and the get-off (1.25 s): kicked at 2.05 s.
        report_.snap_time = long_snap_time(setup.long_snap);
        kick_time_ = setup.long_snap < 0 ? Scalar(2.05) : report_.snap_time + Scalar(1.25);
    }
    ball_.state = BallState::Held;
    ball_.holder = kicker_;
    ball_.pos = {w_.body(kicker_).pos.x, 0, Scalar(0.3)};
    if (!ko && rng01() < setup.punt_block_rate * long_snap_block(setup.long_snap)) {
        report_.result = KickResult::Blocked;
        finish(KickResult::Blocked, s + 8); // recovered about 8 yd behind the line
    } else if (!ko) {
        // A bad snap (#89 T3-30): the punter chases it. One in kBadSnapLost is smothered before he gets it off
        // (as a block: recovered 8 yd behind the line); the rest are kicked kBadSnapDelay s late and hurried.
        const Scalar bad = long_snap_bad(setup.long_snap);
        if (bad > 0 && rng01() < bad) {
            report_.bad_snap = true;
            if (rng01() < kBadSnapLost) {
                finish(KickResult::Blocked, s + 8);
            } else {
                kick_time_ += kBadSnapDelay;
            }
        }
    }
    if (over_) log_events(); // blocked before it was kicked: the play ends here
}

// The kick (research 07 1.4, 2.3-2.4; T): where it's aimed, how far and how long it hangs, and how
// far off the kicker's accuracy puts it.
void KickPlay::kick()
{
    kicked_ = true;
    Pcg32& r = w_.rng();
    const Scalar pw = unit(setup_.kicker.power), acc = unit(setup_.kicker.accuracy), hg = unit((setup_.kicker.power + setup_.kicker.accuracy + 1) / 2); // hang: power and accuracy together (F5)
    Scalar x, y, hang;
    const Scalar from = w_.body(kicker_).pos.x / kMetresPerYard;
    if (setup_.type == KickType::Kickoff) {
        if (setup_.deep) {
            x = -3 + 4 * r.next_unit() + gaussian(r) * (1 + 3 * (1 - pw)); // through the end zone in the air
            hang = Scalar(3.9) + Scalar(0.2) * gaussian(r);
        } else {
            x = 7 + gaussian(r) * (Scalar(2.5) + 5 * (1 - acc)); // a landing-zone kick, inside the 10
            hang = Scalar(3.7) + Scalar(0.3) * gaussian(r);
        }
        y = (r.next_unit() < Scalar(0.5) ? 1 : -1) * Scalar(6) + gaussian(r) * (3 + 6 * (1 - acc)); // toward a numbers
    } else {
        const Scalar los = setup_.spot;
        Scalar gross;
        if (setup_.pin) {
            gross = (los - 8) + gaussian(r) * (Scalar(3) + 5 * (1 - acc)); // inside the 10 from plus territory
            hang = Scalar(4.3) + Scalar(0.3) * gaussian(r);
        } else {
            gross = Scalar(43.5) + 5 * pw + gaussian(r) * (Scalar(3.5) + 3 * (1 - acc));
            hang = Scalar(0.075) * gross + Scalar(0.3) + Scalar(0.8) * hg + Scalar(0.2) * gaussian(r);
        }
        if (report_.bad_snap) { // hurried after a bad snap (#89 T3-30)
            gross -= kBadSnapShort;
            hang -= Scalar(0.4);
        }
        x = los - gross;
        y = (r.next_unit() < Scalar(0.5) ? 1 : -1) * Scalar(8) + gaussian(r) * (4 + 6 * (1 - acc)); // directional
        // Placement (backlog #48; overnight queue Q2): pinned, he aims for the coffin corner on
        // kCoffinShare of them - a sideline, 1 yd in (sd 1.5 + 3 x (1 - accuracy)); for distance, away
        // from a dangerous returner - the sideline 3 yd in (sd 3 + 5 x (1 - accuracy)) with chance
        // 0.05 + 0.4 x min(1, 4 x (his danger - 0.75)), danger = (speed + elusiveness + vision) / 300.
        const Scalar side = r.next_unit() < Scalar(0.5) ? Scalar(1) : Scalar(-1);
        const SkillRatings& rt = setup_.returner;
        const Scalar danger = Scalar(rt.speed + rt.elusiveness + rt.vision) / 300;
        if (setup_.pin && r.next_unit() < kCoffinShare) {
            y = side * (Scalar(kSidelineYd) - 1) + gaussian(r) * (Scalar(1.5) + 3 * (1 - acc));
        } else if (!setup_.pin && r.next_unit() < Scalar(0.05) + Scalar(0.4) * clamp(4 * (danger - Scalar(0.75)), Scalar(0), Scalar(1))) {
            y = side * (Scalar(kSidelineYd) - 3) + gaussian(r) * (3 + 5 * (1 - acc));
            aimed_away_ = true;
        }
        report_.gross = gross;
        if (setup_.returner.returns >= 0) misjudge_ = kMisjudge * (1 - unit(setup_.returner.returns)) * gaussian(r); // #89 T3-31
    }
    hang = clamp(hang, Scalar(2.8), Scalar(5.2));
    land_ = {yards(x), yards(y), 0};
    report_.hang = hang;
    report_.landed = x;
    const Vec3 at{w_.body(kicker_).pos.x - Scalar(0.5), 0, Scalar(setup_.type == KickType::Kickoff ? 0.1 : 1.0)};
    ball_.state = BallState::InFlight;
    ball_.holder = kNoBody;
    ball_.pos = at;
    ball_.vel = {(land_.x - at.x) / hang, (land_.y - at.y) / hang, (Scalar(0.5) * kGravity * hang * hang - at.z) / hang};
    (void)from;
}

void KickPlay::finish(KickResult r, Scalar spot)
{
    if (over_) return;
    over_ = true;
    // Your return: down in your own end zone with it (a knee, a tackle, out of bounds) is a touchback. (The AI never
    // takes it there; it lets a ball into the end zone go.)
    if (human_live_ && r == KickResult::Returned && spot < 0) {
        r = KickResult::Touchback;
        spot = setup_.type == KickType::Kickoff ? setup_.kickoff_touchback : setup_.punt_touchback;
    }
    report_.result = r;
    report_.spot = clamp(spot, Scalar(1), Scalar(100));
    if (r == KickResult::Returned || r == KickResult::ReturnTD) report_.return_yards = report_.spot - max(Scalar(0), report_.landed);
    report_.end_time = w_.time();
    if (contact_) report_.tackling = contact_->stats();
    ball_.state = BallState::Dead;
}

// The returner (research 07 1.7, 3.2). Before he has it: to where it comes down - unless it's
// going into the end zone in the air on a kickoff (he lets it go: the 35 beats a return to the
// ~29), or on a punt it'll land inside the 10 (he lets it bounce, hoping for the touchback), or
// out of bounds. On a punt he calls a fair catch when the nearest coverer will be within 5 yd of
// the catch as the ball gets there. Once he has it: downhill, away from the closest tacklers.
void KickPlay::returner_ai(std::vector<BodyInput>& frame)
{
    const Body& rb = w_.body(returner_);
    Input in;
    if (human_live_) {
        // Yours: as the carrier, the carrier's controls; before the catch, the stick (RT sprints). (A step with no
        // input once he's yours: the stick let go.)
        const Input none;
        const Input& h = human_ ? *human_ : none;
        in = contact_ ? contact_->carrier_input(&h, {1, 0}) : Input::from_stick(h.move(), h.held(kButtonSprint) ? kButtonSprint : kButtonNone);
    } else if (contact_) {
        // Downhill (research 07 1.6: straight ahead gained ~2 yd more than cutting): away from the
        // free coverers within 6 m in front of him, not the ones his blockers have (T: dodging
        // every coverer he drifted across the field into the free ones - kick returns to the 24).
        // The lane: the widest seam between the coverers in the next 15 yd (held or not), across the
        // field inside the numbers; he runs at its middle (T: straight downhill he ran into the backs
        // of his own blocks at the 30-35 - every return ended at the 24-26, none went 40+).
        // #184 item 120 (vision): each coverer's spot across misjudged once a play by the lane spread, so each seam's width is.
        if (!seam_drawn_) {
            seam_drawn_ = true;
            const Scalar sp = rating_curve(setup_.returner.vision, Scalar(0.35), Scalar(0.9), Scalar(1.5), Scalar(2.0));
            for (Scalar& e : seam_err_) {
                Scalar s = 0;
                for (int k = 0; k < 4; ++k) s += w_.rng().next_unit();
                e = (s - 2) * Scalar(1.7320508) * sp;
            }
        }
        std::vector<Scalar> ys{-yards(20), yards(20)};
        for (std::size_t i = 0; i < cover_.size(); ++i) {
            const Body& d = w_.body(cover_[i]);
            if (!d.is_down() && d.pos.x > rb.pos.x - 1 && d.pos.x < rb.pos.x + yards(15))
                ys.push_back(clamp(d.pos.y + (i < seam_err_.size() ? seam_err_[i] : Scalar(0)), -yards(20), yards(20)));
        }
        std::sort(ys.begin(), ys.end());
        Scalar lane = rb.pos.y, widest = -1;
        for (std::size_t k = 0; k + 1 < ys.size(); ++k) {
            const Scalar gap = ys[k + 1] - ys[k] - abs(Scalar(0.5) * (ys[k] + ys[k + 1]) - rb.pos.y) * Scalar(0.3); // a near seam beats a far one
            if (gap > widest) {
                widest = gap;
                lane = Scalar(0.5) * (ys[k] + ys[k + 1]);
            }
        }
        Vec2 dir = normalized_or(Vec2{yards(8), lane - rb.pos.y}, {1, 0});
        const int tick = static_cast<int>(w_.tick());
        for (int i = 0; i <= 10; ++i) {
            const BodyId id = i < 10 ? cover_[std::size_t(i)] : kicker_;
            if (i < 10 && held_until_[std::size_t(i)] > tick && rolled_[std::size_t(i)]) continue;
            const Body& d = w_.body(id);
            const Vec2 away = rb.pos - d.pos;
            const Scalar dist = length(away);
            if (d.is_down() || dist > 6 || dist < Scalar(0.01) || d.pos.x < rb.pos.x - 1) continue;
            dir += away / (dist * dist) * 3;
        }
        if (rb.pos.y > kSideline - 3) dir.y -= 1;
        if (rb.pos.y < -kSideline + 3) dir.y += 1;
        dir.x = max(dir.x, Scalar(0.5));
        in = contact_->carrier_input(nullptr, normalized_or(dir, {1, 0}));
    } else if (kicked_ && !let_go_) {
        Vec2 to = landing();
        if (ball_.state == BallState::InFlight) {
            Vec3 at;
            Scalar left = 0;
            if (ball_arrival(ball_, kCatchHeight, at, left)) to = {at.x, at.y};
        } else {
            to = {ball_.pos.x, ball_.pos.y}; // a ball on the ground: go and get it
        }
        // He gets there under control: no faster than he can stop in (4 m/s2; T: sprinting at it he
        // ran 3 yd past the spot and came back too late - 69% of punts left to roll).
        const Vec2 d = to - rb.pos;
        const Scalar dist = length(d);
        const Scalar want = std::sqrt(2 * Scalar(4) * dist);
        in = Input::from_stick(dist > Scalar(0.05) ? d / dist * min(Scalar(1), want / rb.params.sprint_speed) : Vec2{}, kButtonSprint);
    } else if (let_go_) {
        // Clear of it: a few yards upfield of where it'll come down.
        in = Input::from_stick(steer_to(rb.pos, Vec2{max(land_.x, Scalar(0)) + yards(6), rb.pos.y}, Scalar(0.6)));
    }
    frame.push_back({returner_, in});
}

// The coverage (research 07 1.5, 2.2): frozen on a kickoff until the release; on a punt the
// gunners go at the snap and the rest at the kick. Each runs his lane toward where the ball comes
// down - the lanes squeeze as they close (a run fit: keep leverage, don't open a seam) - stopping 4
// yd short if a fair catch is called. Once the returner has it, the tackling takes over.
void KickPlay::coverage_ai(std::vector<BodyInput>& frame)
{
    const Scalar t = w_.time();
    const bool ko = setup_.type == KickType::Kickoff;
    for (int i = 0; i < 10; ++i) {
        const BodyId id = cover_[std::size_t(i)];
        const Body& b = w_.body(id);
        Input in;
        const bool go = ko ? released_ : (i < 2 ? t > Scalar(0.8) : kicked_);
        if (go && !contact_) {
            // Before the kick (a punt's gunners): downfield in their lanes, 40 yd (T: chasing the ball in
            // the punter's hands they ran back toward him for 2.5 s).
            const Vec2 aim = !kicked_ ? Vec2{yards(setup_.spot - 40), lane_[std::size_t(i)] * Scalar(0.5)}
                             : ball_.state == BallState::InFlight ? landing() : Vec2{ball_.pos.x, ball_.pos.y};
            const Scalar dist = length(aim - b.pos);
            // (A punt's gunners go straight at the catch - T: holding their wide lanes they got there 13 yd
            // short and nobody fair-caught.)
            const Scalar squeeze = !ko && i < 2 ? Scalar(0) : clamp(dist / yards(25), Scalar(0), Scalar(1));
            Vec2 to{aim.x + (fair_catch_ ? yards(4) : 0), aim.y + (lane_[std::size_t(i)] - aim.y) * Scalar(0.5) * squeeze};
            // The second level (backlog #48; research 07 2.2): a punt's personal protector and one wing,
            // and a kickoff's coverer [4] as its safety, trail the wave by
            // kSecondLevel yards until the ball's caught. (T: one wave and the kicker - a returner who
            // beat it went the distance: 3.2% of punt returns were touchdowns, 6% went 10-19 yards.)
            if (!ko && i >= 8) {
                if (ball_.state == BallState::InFlight || !fielded_) to.x = aim.x + yards(kSecondLevel);
            }
            in = Input::from_stick(steer_to(b.pos, to, Scalar(0.5)), kButtonSprint);
        }
        frame.push_back({id, in});
    }
    // The kicker: the last line - he trails the play, 10 yd behind the ball.
    if (!contact_) {
        const Body& k = w_.body(kicker_);
        const Vec2 to = released_ || (!ko && kicked_) ? Vec2{landing().x + yards(12), landing().y * Scalar(0.5)} : k.pos;
        frame.push_back({kicker_, Input::from_stick(steer_to(k.pos, to, Scalar(0.5)))});
    }
}

// The return blocks: on a kickoff frozen until the release, then each to his man. On a punt the
// vises are on the gunners from the snap and the rest hold up the man across from them until the
// kick; then each rides his man down the field, working between him and the returner, and blocks
// him again as he closes on the catch (walls(); research 07 3.1). A blocker works between his man
// and the returner. (T: peeling back to a wall 8-20 yd in front of the catch, blockers who started
// shoulder to shoulder with the coverage never got ahead of it - the wall never formed.)
void KickPlay::blocker_ai(std::vector<BodyInput>& frame)
{
    const bool ko = setup_.type == KickType::Kickoff;
    const Vec2 ret = w_.body(returner_).pos;
    for (int i = 0; i < 10; ++i) {
        const BodyId id = block_[std::size_t(i)];
        const Body& b = w_.body(id);
        Input in;
        const bool go = ko ? released_ : true;
        // The kickoff's second man deep leads the returner: onto the nearest coverer nobody has (T: by
        // count he drew a man 30 yd away, and the free one ran the returner down at the 22-26).
        if (ko && i == 9 && go && !rolled_[std::size_t(std::max(0, man_[9]))]) {
            int best = -1;
            Scalar bd = 1e9;
            for (int c = 0; c < 10; ++c) {
                bool taken = false;
                for (int o = 0; o < 9; ++o) taken = taken || (man_[std::size_t(o)] == c && rolled_[std::size_t(c)]);
                if (taken) continue;
                const Scalar dd = length(w_.body(cover_[std::size_t(c)]).pos - ret);
                if (dd < bd) {
                    bd = dd;
                    best = c;
                }
            }
            if (best >= 0) man_[9] = best;
        }
        const int m = man_[std::size_t(i)];
        if (go && m >= 0) {
            const Body& man = w_.body(cover_[std::size_t(m)]);
            const Vec2 spot = man.pos + normalized_or(ret - man.pos, {-1, 0}) * Scalar(0.9);
            in = Input::from_stick(steer_to(b.pos, spot, Scalar(0.4)), kButtonSprint);
        }
        frame.push_back({id, in});
    }
}

// The blocks in space: a blocker within 1.5 m of his man, not behind him, gets his hands on him -
// a hands link, as the line's (stiffness 12000 N/m, torn free beyond 2200 + 1500 x edge N, edge =
// his blocking - the coverer's block shedding) - held for 1.0-2.5 s plus 0.7 s per point of edge,
// never let go with chance 0.06 + 0.1 x edge. While held the coverer drives at 40% and can only
// reach out for an arm tackle as the returner goes by. (T: as a wall that held only while the blocker
// was square in front, a coverer at full speed slid off him in a tick - 230 of 290 kickoff returns
// were first hit by a coverer who'd been blocked; kick returns ended at the 24 whatever the holds.)
void KickPlay::walls()
{
    const int tick = static_cast<int>(w_.tick());
    const Vec2 ret = w_.body(returner_).pos;
    for (int i = 0; i < 10; ++i) {
        const int m = man_[std::size_t(i)];
        if (m < 0) continue;
        const BodyId cid = cover_[std::size_t(m)], bid = block_[std::size_t(i)];
        const Body& c = w_.body(cid);
        const Body& b = w_.body(bid);
        // On a kickoff the front blockers are on their men as the release comes (the lines start 5 yd
        // apart: they meet within a step) - within 6 yd of him then, he has him.
        const bool at_release = setup_.type == KickType::Kickoff && released_ && !rolled_[std::size_t(m)] && length(b.pos - c.pos) < yards(6);
        const bool on = at_release || (!b.is_down() && !c.is_down() && length(b.pos - c.pos) < Scalar(2) && dot(normalized_or(ret - c.pos, {-1, 0}), b.pos - c.pos) > -Scalar(0.3));
        // A punt's second block: after the jam the blocker rides his man down the field and blocks
        // him again as he closes on the returner (within 12 yd of him, 0.5 s after the jam came off).
        // (T: one block a coverer, the jam used it up - the blockers ran beside the coverage to the
        // catch and never touched it again: 2.6 yd a return.)
        const bool reblock = setup_.type == KickType::Punt && m < 8 && kicked_ && engaged_[std::size_t(m)] == 1 && hands_[std::size_t(m)] == kNoLink &&
                             tick > freed_at_[std::size_t(m)] + 30 && length(c.pos - ret) < yards(12);
        if (on && (!rolled_[std::size_t(m)] || reblock)) {
            rolled_[std::size_t(m)] = true;
            ++engaged_[std::size_t(m)];
            ++report_.blocks;
            // The coordinators (backlog #48): the return scheme against the coverage's - kStCoachEdge x
            // (return coach - cover coach), 0..1 each (a 100 against a 0: +0.3, as 30 rating points).
            const Scalar edge = unit(setup_.blockers[std::size_t(i)].blocking) - unit(setup_.coverage[std::size_t(m)].block_shedding)
                + kStCoachEdge * (setup_.return_coach - setup_.cover_coach);
            held_until_[std::size_t(m)] = rng01() < Scalar(0.06) + Scalar(0.1) * edge
                                               ? tick + 900
                                               : tick + std::max(10, 60 + (setup_.type == KickType::Kickoff ? kKickoffHold : 0) +
                                                                                static_cast<int>(std::lround(rng01() * 90 + edge * 42)));
            // A punt's jams: the hold-up at the line lasts to the kick and 0.3 s more, a vise's on a
            // gunner 0.2-0.7 s (research 07 3.1; T: held as long as a return block, or 0.5-1.5 s, the coverage got to
            // the catch 13 yd short - no fair catches).
            // The block at the return is a running one, from the side: 0.5-1.5 s (T: held as long as a
            // kickoff's, 1 punt in 37 went back for a touchdown).
            if (setup_.type == KickType::Punt && engaged_[std::size_t(m)] == 2)
                held_until_[std::size_t(m)] = tick + std::max(8, kPuntBlockBase + static_cast<int>(std::lround(rng01() * kPuntBlockRange + edge * 42)));
            if (setup_.type == KickType::Punt && engaged_[std::size_t(m)] == 1) {
                const int jam = i < 2 ? tick + kViseBase + static_cast<int>(std::lround(rng01() * kViseRange + edge * 30))
                                      : static_cast<int>(std::lround((kick_time_ + Scalar(0.3)) * kTicksPerSecond));
                held_until_[std::size_t(m)] = std::min(held_until_[std::size_t(m)], jam);
            }
            LinkParams lp;
            lp.rest_length = max(Scalar(0.8), length(b.pos - c.pos));
            lp.stiffness = 12000;
            lp.damping = 600;
            lp.break_force = max(Scalar(1200), 2200 + 1500 * edge);
            hands_[std::size_t(m)] = w_.add_link(bid, cid, lp);
        }
        LinkId& l = hands_[std::size_t(m)];
        if (l != kNoLink && (!w_.find_link(l) || tick >= held_until_[std::size_t(m)])) {
            if (w_.find_link(l)) w_.remove_link(l);
            l = kNoLink;
            freed_at_[std::size_t(m)] = tick;
        }
        const bool held = l != kNoLink;
        if (contact_) contact_->set_blocked(cid, held, Scalar(0.45), bid);
        if (held) {
            report_.held_ticks += w_.step_ticks();
            w_.set_modifiers(cid, Scalar(0.4), 0, 1);
        } else if (rolled_[std::size_t(m)]) {
            w_.set_modifiers(cid, 1, 0, 1);
        }
    }
}

// The ball: the catch (a muff with chance 0.01 + 0.03 x (1 - returns; hands until #89 T3-31 sends it) on the fly, twice that on a
// bouncing ball), or it comes down. On a kickoff that's the release; where it comes down decides
// the touchback (in the air into the end zone: the 35), the short kick (beyond the landing zone or
// out of bounds: the 40). A punt that comes down untouched rolls on and is downed (or a touchback).
void KickPlay::catch_or_land()
{
    const bool ko = setup_.type == KickType::Kickoff;
    const Body& rb = w_.body(returner_);
    auto possess = [&](bool bouncing) {
        const Scalar hands = unit(setup_.returner.returns_r()); // #89 T3-31: returns (hands when not sent)
        const Scalar muff = (Scalar(0.01) + Scalar(0.03) * (1 - hands)) * (bouncing ? 2 : 1);
        if (rng01() < muff) {
            // A muff: the nearer team gets it (the kicking team if a coverer is within 3 yd).
            Scalar near = 1e9;
            for (BodyId c : cover_) near = min(near, length(w_.body(c).pos - rb.pos));
            if (near < yards(3)) {
                finish(KickResult::MuffLost, rb.pos.x / kMetresPerYard);
                return;
            }
        }
        fielded_ = true;
        ball_.state = BallState::Held;
        ball_.holder = returner_;
        released_ = true;
        if (fair_catch_) {
            finish(KickResult::FairCatch, rb.pos.x / kMetresPerYard);
            return;
        }
        SkillRatings& rr = setup_.returner;
        const CarrierRatings cr{rr.elusiveness, rr.break_tackle, rr.ball_security, rr.leg_drive, rr.balance, rr.reach_for_it, rr.seeks_contact, rr.stiff_arm,
                                rr.spin, rr.dead_leg, rr.jump_cut, rr.hurdle, rr.stop_go, rr.quickness, rr.vision, rr.card.get(Rating::Strength, 75)};
        std::vector<std::pair<BodyId, TacklerRatings>> t;
        for (int i = 0; i < 10; ++i) t.emplace_back(cover_[std::size_t(i)], tackler_of(setup_.coverage[std::size_t(i)]));
        t.emplace_back(kicker_, TacklerRatings{45, 50, 40, 40});
        contact_ = std::make_unique<ContactSystem>(w_, returner_, cr, t, kGoal100, kTicksPerSecond * 2 / 10);
        // Not a juker yet (Rob 2026-12-05): with the juke chance kickoffs started at the 36 (the 27 without) - coverage
        // arrives flat out, every man a chance against one out of control. The old move mix until returns are tuned.
        contact_->set_juker(false);
        report_.return_yards = 0;
    };
    // (Fast mode: the ball still moves a tick at a time, so the catch isn't stepped over.)
    for (int k = 0; k < w_.step_ticks() && ball_.state == BallState::InFlight; ++k) {
        if (!let_go_ && ball_.pos.z < Scalar(2.2) && length(Vec2{ball_.pos.x, ball_.pos.y} - rb.pos) < Scalar(1.2)) {
            possess(false);
            return;
        }
        if (step_ball(ball_)) continue;
        {
            landed_ = true;
            released_ = true;
            ball_.state = BallState::Dead; // on the ground (rolling until it stops or is touched)
            ball_.pos.z = 0;
            const Scalar x = ball_.pos.x / kMetresPerYard;
            const bool out = std::abs(ball_.pos.y) > kSideline;
            if (ko) {
                if (x < 0) finish(KickResult::Touchback, setup_.kickoff_touchback);
                else if (out || x > 20) finish(KickResult::Short, setup_.kickoff_short_spot);
                else ball_.vel = {-Scalar(3), 0, 0}; // a bouncer in the landing zone, rolling back
            } else {
                if (x < 0) finish(KickResult::Touchback, setup_.punt_touchback);
                else if (out) finish(KickResult::OutOfBounds, x);
                else {
                    // It bounces on (backlog #48): a distance punt U(2, 10) m/s on, a pinned one U(0.5, 6)
                    // (backspin), with a bounce to one side up to 30% of it. (It was 4.5 / 1.5 m/s straight:
                    // 1% touchbacks, no punt ever rolled out of bounds; NFL 7.7% / 10.7%.)
                    Pcg32& rr = w_.rng();
                    const Scalar on = setup_.pin ? Scalar(0.5) + Scalar(5.5) * rr.next_unit() : Scalar(2) + Scalar(8) * rr.next_unit();
                    ball_.vel = {-on, on * Scalar(0.3) * (2 * rr.next_unit() - 1), 0};
                }
            }
        }
        return;
    }
    if (ball_.state == BallState::InFlight) return;
    // On the ground, rolling.
    if (ball_.state != BallState::Dead || over_) return;
    const Scalar sp = length(Vec2{ball_.vel.x, ball_.vel.y});
    if (sp > 0) {
        const Scalar ns = max(Scalar(0), sp - Scalar(3.5) * w_.dt());
        ball_.vel = {ball_.vel.x * ns / sp, ball_.vel.y * ns / sp, 0};
        ball_.pos = {ball_.pos.x + ball_.vel.x * w_.dt(), ball_.pos.y + ball_.vel.y * w_.dt(), 0};
    }
    const Scalar x = ball_.pos.x / kMetresPerYard;
    if (ko) {
        if (x < 0) {
            finish(KickResult::Touchback, 20); // it rolled into the end zone and he downed it
            return;
        }
        if (length(Vec2{ball_.pos.x, ball_.pos.y} - rb.pos) < Scalar(1)) possess(true);
        return;
    }
    if (x < 0) {
        finish(KickResult::Touchback, setup_.punt_touchback);
        return;
    }
    if (std::abs(ball_.pos.y) > kSideline) { // it rolled out of bounds (backlog #48)
        finish(KickResult::OutOfBounds, x);
        return;
    }
    // A punt left alone: downed where it stops, or where a coverer gets to it.
    Scalar near = 1e9;
    for (BodyId c : cover_) near = min(near, length(w_.body(c).pos - Vec2{ball_.pos.x, ball_.pos.y}));
    if (near < Scalar(1) || length(Vec2{ball_.vel.x, ball_.vel.y}) < Scalar(0.05)) finish(KickResult::Downed, x);
}

void KickPlay::step(const Input* human)
{
    if (over_) return;
    human_ = human;
    if (human_ && !human_live_ && length(human_->move()) > kHumanTakeOver) {
        human_live_ = true;
        let_go_ = false; // your call now: catch it or stay away from it
    }
    advance();
    human_ = nullptr;
    log_events();
}

// Play events (#110 layer A): each new moment since the last step, from the play's own state. Full mode only.
void KickPlay::log_events()
{
    if (w_.step_ticks() > 1) return; // fast mode: nobody watches
    const auto tick = static_cast<std::int32_t>(w_.tick());
    auto add = [&](PlayEventKind k, BodyId a, BodyId o, Vec2 at, int v = 0) {
        events_.push_back({tick, k, -1, a, o, at, static_cast<std::int16_t>(v)});
    };
    if (!seen_kick_ && kicked_) {
        seen_kick_ = true;
        add(PlayEventKind::Kick, kicker_, kNoBody, w_.body(kicker_).pos);
    }
    if (!seen_fielded_ && fielded_ && !fair_catch_) {
        seen_fielded_ = true;
        add(PlayEventKind::Fielded, returner_, kNoBody, w_.body(returner_).pos);
    }
    if (contact_) seen_contact_.step(*contact_, w_, &events_);
    if (!over_ || seen_over_) return;
    seen_over_ = true;
    const Vec2 rp = w_.body(returner_).pos;
    const ContactStats& st = report_.tackling;
    switch (report_.result) {
    case KickResult::Touchback: add(PlayEventKind::Touchback, kNoBody, kNoBody, {land_.x, land_.y}); break;
    case KickResult::ReturnTD: add(PlayEventKind::Touchdown, returner_, kNoBody, rp); break;
    case KickResult::FairCatch: add(PlayEventKind::FairCatch, returner_, kNoBody, rp); break;
    case KickResult::Downed: add(PlayEventKind::Downed, kNoBody, kNoBody, {ball_.pos.x, ball_.pos.y}); break;
    case KickResult::OutOfBounds: add(PlayEventKind::OutOfBounds, kNoBody, kNoBody, {ball_.pos.x, ball_.pos.y}); break;
    case KickResult::Blocked: add(PlayEventKind::Blocked, kNoBody, kicker_, w_.body(kicker_).pos); break;
    case KickResult::MuffLost:
        if (report_.fumble_lost) add(PlayEventKind::Fumble, st.fumble_by, returner_, rp);
        else add(PlayEventKind::Muff, returner_, kNoBody, rp);
        add(PlayEventKind::Recovery, kNoBody, kNoBody, rp, 1);
        break;
    case KickResult::Returned:
        if (st.fumbled) {
            add(PlayEventKind::Fumble, st.fumble_by, returner_, rp);
            add(PlayEventKind::Recovery, kNoBody, kNoBody, rp, 0);
        }
        if (report_.return_end == 1) add(PlayEventKind::OutOfBounds, returner_, kNoBody, rp);
        else add(PlayEventKind::Tackle, st.tackle_by, st.assist_by, rp);
        break;
    default: break; // Short: a kickoff that came down short (the spot says where)
    }
    add(PlayEventKind::PlayOver, kNoBody, kNoBody, {ball_.pos.x, ball_.pos.y}, static_cast<int>(std::lround(report_.spot * 10)));
}

void KickPlay::advance()
{
    const Scalar t = w_.time();
    if (!kicked_ && t >= kick_time_) {
        kick();
        // The returner's decisions as the ball goes up.
        if (setup_.type == KickType::Kickoff) let_go_ = land_.x < 0;
        else let_go_ = land_.x < yards(kLetGoInside) || std::abs(land_.y) > kSideline;
        if (human_live_) let_go_ = false;
    }
    // Your return: Y on a punt in the air calls the fair catch.
    if (human_ && human_->held(kButtonFourth) && kicked_ && !fielded_ && !fair_catch_ && setup_.type == KickType::Punt &&
        ball_.state == BallState::InFlight)
        fair_catch_ = true;
    // ... and X with the ball in your own end zone takes a knee: a touchback.
    if (human_ && human_->held(kButtonTertiary) && fielded_ && contact_ && w_.body(returner_).pos.x < 0) {
        finish(KickResult::Touchback, setup_.type == KickType::Kickoff ? setup_.kickoff_touchback : setup_.punt_touchback);
        return;
    }
    // A punt's fair catch, decided as it comes down (inside a second): the nearest coverer would be
    // on him within 0.7 s of the catch (at 8.5 m/s) - research 07 3.2's "within 5 yards when you look".
    // (T: as distance less 7 m/s x the time left under 5 yd, he never called one.)
    if (kicked_ && !let_go_ && !fair_catch_ && !human_live_ && setup_.type == KickType::Punt && ball_.state == BallState::InFlight) {
        Vec3 at;
        Scalar left = 0;
        if (ball_arrival(ball_, kCatchHeight, at, left) && left < Scalar(1)) {
            Scalar soonest = 1e9;
            for (BodyId c : cover_) soonest = min(soonest, length(w_.body(c).pos - Vec2{at.x, at.y}) / Scalar(8.5));
            // Fair catch (#74): the returner's tendency moves how close a coverer may be - x the lean (0.11 s
            // at 1, 0.99 s at 20); his vision and ball security show in what he does with the ones he returns.
            // His returns (#89 T3-31): how well he judges it - misjudge_ shifts what he sees.
            if (soonest - left + misjudge_ < kFairCatchWithin * tendency_lean(setup_.returner.fair_catch)) fair_catch_ = true;
        }
    }
    std::vector<BodyInput> frame;
    returner_ai(frame);
    coverage_ai(frame);
    blocker_ai(frame);
    if (contact_) contact_->tackler_inputs(frame);
    walls();
    w_.step(frame);
    if (contact_) contact_->after_step();
    if (kicked_ && !fielded_) catch_or_land();
    if (over_) return;
    if (contact_) {
        const Body& c = w_.body(returner_);
        if (c.pos.x >= kGoal100) {
            finish(KickResult::ReturnTD, 100);
            return;
        }
        auto nearest = [&]() {
            Scalar best = 1e9;
            for (int i = 0; i < 10; ++i) {
                const Scalar dd = length(w_.body(cover_[std::size_t(i)]).pos - c.pos);
                if (dd < best) { best = dd; report_.end_by = i; }
            }
            if (length(w_.body(kicker_).pos - c.pos) < best) report_.end_by = 10;
            report_.end_behind = w_.body(report_.end_by == 10 ? kicker_ : cover_[std::size_t(report_.end_by)]).pos.x < c.pos.x;
        };
        if (std::abs(c.pos.y) > kSideline) {
            report_.return_end = 1;
            nearest();
            finish(KickResult::Returned, c.spot().x / kMetresPerYard);
            return;
        }
        if (contact_->over()) {
            nearest();
            const ContactStats& st = contact_->stats();
            if (st.fumbled && st.defense_recovered) {
                report_.fumble_lost = true;
                finish(KickResult::MuffLost, st.down_x / kMetresPerYard);
            } else {
                finish(KickResult::Returned, (c.spot().x + st.fall) / kMetresPerYard);
            }
            return;
        }
    }
    if (w_.time() > 25) {
        report_.return_end = 2;
        finish(KickResult::Returned, w_.body(returner_).spot().x / kMetresPerYard);
    }
}

std::unique_ptr<KickPlay> KickPlay::clone() const
{
    auto c = std::make_unique<KickPlay>(*this);
    if (c->contact_) c->contact_->rebind(c->w_);
    return c;
}

KickReport KickPlay::run()
{
    while (!over_) step();
    return report_;
}

std::uint64_t KickPlay::hash() const
{
    Hasher h;
    h.add_u64(w_.state_hash());
    h.add(ball_.pos);
    h.add(ball_.vel);
    h.add_u8(static_cast<std::uint8_t>(report_.result));
    h.add(report_.spot);
    for (int v : held_until_) h.add_u32(static_cast<std::uint32_t>(v));
    h.add_u8(static_cast<std::uint8_t>((kicked_ ? 1 : 0) | (released_ ? 2 : 0) | (fielded_ ? 4 : 0) | (fair_catch_ ? 8 : 0) | (let_go_ ? 16 : 0) | (human_live_ ? 32 : 0)));
    if (contact_) contact_->hash_into(h);
    return h.value();
}

// The field goal (research 07 4.3; T): launched from the hold 7 yd behind the line at 36 degrees
// and 21.8 + 4 x power m/s (+-0.6; an average kicker clears the bar to about 60 yd), aimed at the
// middle of the uprights from the hash with a line error of (1.25 + 1.6 x (1 - accuracy)) x (0.5 +
// distance / 40 m) degrees, x (1 + hash offset / 20 yd). Good if it crosses the goal
// line at the back of the end zone (the uprights, 18.5 ft apart, 10 ft crossbar) between them and
// above the bar. Blocked first with chance block_rate x the kick's length: x0.5 under 35 yd (every extra point; a
// short kick gets up fast - Rob 2026-12-02, NFL extra points blocked about 0.7%), x1.5 over 45 yd (a lower ball).
Scalar long_snap_time(int r) { return r < 0 ? kSnapBase : kSnapBase + kSnapSpread * (Scalar(0.75) - unit(r)); }
Scalar long_snap_block(int r) { return r < 0 ? Scalar(1) : clamp(1 + kSnapBlock * (Scalar(0.75) - unit(r)), Scalar(0.5), Scalar(2)); }
Scalar long_snap_bad(int r) { return r < 0 ? Scalar(0) : kBadSnap * max(Scalar(0), Scalar(0.75) - unit(r)); }

FieldGoalResult kick_field_goal(const KickerRatings& k, Scalar distance_yards, Scalar hash_y, Scalar block_rate, Pcg32& rng, int long_snap)
{
    FieldGoalResult r;
    const Scalar pw = unit(k.power), acc = unit(k.accuracy);
    const Scalar by_length = distance_yards > 45 ? Scalar(1.5) : distance_yards < 35 ? Scalar(0.5) : Scalar(1);
    if (rng.next_unit() < block_rate * by_length * long_snap_block(long_snap)) {
        r.blocked = true;
        return r;
    }
    // A bad snap (#89 T3-30): the hold never gets down (no kick), or a bobbled hold sprays the kick.
    if (const Scalar bad = long_snap_bad(long_snap); bad > 0 && rng.next_unit() < bad) {
        r.bad_snap = true;
        if (rng.next_unit() < kBadHoldLost) {
            r.no_kick = true;
            return r;
        }
    }
    const Scalar d = yards(distance_yards);               // to the uprights
    const Scalar speed = Scalar(21.8) + 4 * pw + Scalar(0.6) * gaussian(rng);
    const Scalar angle = Scalar(36) * Scalar(3.14159265) / 180;
    const Scalar vx = speed * std::cos(angle), vz = speed * std::sin(angle);
    const Scalar t = d / vx;
    const Scalar z = Scalar(0.2) + vz * t - Scalar(0.5) * kGravity * t * t;
    const Scalar sigma = (Scalar(1.25) + Scalar(1.6) * (1 - acc)) * (Scalar(0.5) + d / 40) * (Scalar(1) + std::abs(hash_y) / yards(20)) * Scalar(3.14159265) / 180 * (r.bad_snap ? kBadHoldWild : Scalar(1));
    const Scalar aim = std::atan2(-hash_y, d);                // from the hash to the middle
    const Scalar line = aim + sigma * gaussian(rng);
    const Scalar y = hash_y + d * std::tan(line);
    r.launch_vel = {vx, vx * std::tan(line), vz};
    const Scalar half = Scalar(5.64) / 2;
    r.short_ = z < Scalar(3.05);
    r.miss_by = max(Scalar(0), std::abs(y) - half);
    r.good = !r.short_ && r.miss_by == 0;
    return r;
}

} // namespace fsim
