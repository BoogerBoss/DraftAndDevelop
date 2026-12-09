// #90 momentum (docs/design/proposals/90-momentum.md; rulebook section 43): one meter a game, pushed by each play's
// events (the play records), felt by the crowd, the score and the clock and the leader who made the play; its level
// moves the listed mental and technical ratings, softened by leadership, resilience and consistency.
#include <algorithm>
#include <cmath>
#include <string>

#include "footballsim/curve.h"
#include "footballsim/game.h"

namespace fsim {

namespace {

// The events' base points (the proposal's tables; placeholders).
constexpr Scalar kSuccess = 2, kFailed = 1, kThirdConv = 4, kFourthConv = 8, kBigPlay = 8, kHugePlay = 10;
constexpr Scalar kTouchdown = 10, kFieldGoal = 4, kTwoPoint = 5, kLongDrive = 6;
constexpr Scalar kSack = 5, kTackleLoss = 3, kStuffed = 2, kNotClose = 2, kBigHit = 5, kThirdBreakup = 3, kThreeOut = 6;
constexpr Scalar kTakeaway = 15, kDefTouchdown = 20, kSafety = 12, kFourthStop = 12, kGoalLineStand = 15;
constexpr Scalar kLongReturn = 8, kReturnTd = 15, kBlocked = 15, kOnside = 12, kFakeMade = 10, kLongFg = 6;
constexpr Scalar kDrop = 3, kDriveFoul = 5, kPresnapBig = 3, kMissedKick = 5;

int nudge(int v, int d) { return std::clamp(v + d, 1, 99); }

bool scrimmage(PlayKind k) { return k == PlayKind::Pass || k == PlayKind::Run || k == PlayKind::Scramble || k == PlayKind::Sack; }

} // namespace

int Game::momentum_level() const
{
    const MomentumRules& m = setup_.rules.momentum;
    const Scalar a = abs(meter_);
    int l = 0;
    for (int k = 0; k < 5; ++k)
        if (a >= m.cuts[std::size_t(k)]) l = k + 1;
    return meter_ >= 0 ? l : -l;
}

int Game::leadership_of(int team, int person) const
{
    const Team& tm = day_[std::size_t(team)];
    if (person == kPersonQB) return tm.qb.leadership;
    if (person == kPersonQB2) return tm.backup_qb.leadership;
    if (person >= kPersonLine && person < kPersonRush) return tm.line[std::size_t(person - kPersonLine)].leadership;
    if (person >= kPersonRush && person < kPersonDefender) return tm.rush[std::size_t(person - kPersonRush)].leadership;
    if (person == kPersonBenchOL) return tm.bench.ol.leadership;
    if (person == kPersonBenchEdge) return tm.bench.edge.leadership;
    if (person == kPersonBenchDT) return tm.bench.tackle.leadership;
    if (person < 0 || person >= kPeople) return 10; // the kicker, the punter, nobody
    return person_skill(team, person).leadership;
}

// Points to `side` (the side the play helps). A mistake is the other side's (a drop, a flag, a missed kick): the crowd
// reads it as theirs, and nobody leads it.
void Game::momentum_push(int side, Scalar points, bool mistake, int leader, int lead_before, int quarter, Scalar clock)
{
    const MomentumRules& m = setup_.rules.momentum;
    const Scalar c = setup_.neutral ? Scalar(0) : clamp(setup_.crowd, Scalar(0), Scalar(1));
    Scalar p = points * m.scale;
    const int maker = mistake ? 1 - side : side;
    if (!mistake) p *= maker == 0 ? 1 + m.home_good * c : 1 - m.away_good * c;
    else p *= maker == 0 ? 1 - m.home_bad * c : 1 + m.away_bad * c;
    if (quarter >= 4 && std::abs(lead_before) <= 8) {
        const Scalar prog = quarter >= 5 ? Scalar(1) : clamp(1 - clock / setup_.rules.quarter_seconds, Scalar(0), Scalar(1));
        p *= 1 + (m.close_late - 1) * prog;
    }
    if (std::abs(lead_before) >= 21) p *= m.blowout;
    if (!mistake && lead_before < 0) p *= m.trailing;
    if (!mistake && leader >= 0) {
        const Scalar l = clamp((Scalar(leadership_of(side, leader)) - 10) / 10, Scalar(0), Scalar(1)); // #184 item 62: from 10, full at 20
        p *= 1 + m.leader * l;
    }
    Scalar push = side == 0 ? p : -p;
    if ((push > 0) == (meter_ > 0) && meter_ != 0) push *= max(Scalar(0), 1 - m.outward * abs(meter_) / 100);
    meter_ = clamp(meter_ + push, Scalar(-100), Scalar(100));
}

void Game::momentum_update()
{
    const MomentumRules& m = setup_.rules.momentum;
    if (!m.on) {
        mom_seen_ = plays_.size();
        return;
    }
    const Scalar qs = setup_.rules.quarter_seconds; // (rulebook 45: a short quarter scales the drive's time)
    auto gtime = [qs](const PlayRecord& r) { return Scalar(std::min<int>(r.quarter, 5) - 1) * qs + (qs - Scalar(r.clock) / 10); };
    for (; mom_seen_ < plays_.size(); ++mom_seen_) {
        const PlayRecord& r = plays_[mom_seen_];
        const int O = r.offense, D = 1 - O;
        const int lead_o = int(r.score_off) - int(r.score_def);
        const Scalar clk = Scalar(r.clock) / 10;
        auto push = [&](int side, Scalar pts, int leader = -1, bool mistake = false) {
            momentum_push(side, pts, mistake, leader, side == O ? lead_o : -lead_o, r.quarter, clk);
        };
        if (r.quarter >= 3 && !mom_second_half_) { // halftime: halfway back
            meter_ *= Scalar(0.5);
            mom_second_half_ = true;
        }
        if (scrimmage(r.kind) || r.kind == PlayKind::Punt || r.kind == PlayKind::FieldGoal || r.kind == PlayKind::Fake) {
            if (O != drive_team_) {
                drive_team_ = O;
                drive_plays_ = 0;
                drive_start_ = gtime(r);
            }
        }
        if (scrimmage(r.kind)) {
            ++drive_plays_;
            ++level_snaps_[std::size_t(std::clamp(int(r.momentum), -5, 5) + 5)];
        }
        const bool flagged = r.foul_accepted && !r.counted;
        if (r.kind == PlayKind::NoPlay) {
            if (r.foul_team >= 0 && (r.down >= 3 || r.yardline >= 80)) push(1 - r.foul_team, kPresnapBig, -1, true);
        } else if (scrimmage(r.kind) && flagged) {
            // The defence's flag that gave a 3rd or 4th down a fresh set.
            if (r.foul_team == D && r.down >= 3 && r.next_offense == O && r.next_down == 1) push(O, kDriveFoul, -1, true);
        } else if (scrimmage(r.kind)) {
            const int gain = r.yards, dist = std::max<int>(1, r.distance), down = r.down;
            const bool run = r.kind == PlayKind::Run || r.kind == PlayKind::Scramble;
            const int maker = r.carrier >= 0 ? r.carrier : r.target;
            if (r.turnover) {
                push(D, kTakeaway, r.interceptor >= 0 ? r.interceptor : r.forced_fumble);
                if (r.touchdown) push(D, kDefTouchdown, r.interceptor >= 0 ? r.interceptor : r.forced_fumble);
            } else {
                const bool success = down == 1 ? gain >= Scalar(0.4) * dist : down == 2 ? gain >= Scalar(0.6) * dist : (r.first_down || r.touchdown);
                if (success) push(O, kSuccess, maker);
                else push(D, kFailed);
                if ((r.first_down || r.touchdown) && down == 3) push(O, kThirdConv, maker);
                if ((r.first_down || r.touchdown) && down == 4) push(O, kFourthConv, maker);
                if (gain >= 40) push(O, kHugePlay, maker);
                else if ((r.completed && gain >= 20) || (run && gain >= 15)) push(O, kBigPlay, maker);
                if (r.touchdown) {
                    push(O, kTouchdown, maker);
                    if (drive_plays_ >= 10 || gtime(r) - drive_start_ >= 360 * setup_.rules.time_scale()) push(O, kLongDrive);
                }
                if (r.kind == PlayKind::Sack) push(D, kSack, r.sacker);
                else if (run && gain < 0) push(D, kTackleLoss, r.tackler);
                else if (run && gain == 0) push(D, kStuffed, r.tackler);
                const int after = run ? r.after_contact : r.yac; // (tenths)
                if (dist >= 5 && (run || r.completed) && gain < Scalar(dist) / 4 && after <= 10) push(D, kNotClose, r.tackler);
                if (r.big_hit) push(D, kBigHit, r.tackler);
                if (down == 3 && r.breakup >= 0) push(D, kThirdBreakup, r.breakup);
                if (down == 4 && !r.first_down && !r.touchdown) push(D, r.yardline >= 95 ? kGoalLineStand : kFourthStop, r.tackler);
                if (r.dropped) push(D, kDrop, -1, true);
            }
            if (r.safety) push(D, kSafety, r.tackler);
        } else if (r.kind == PlayKind::TwoPoint) {
            if (r.made) push(O, kTwoPoint, r.carrier >= 0 ? r.carrier : r.target);
        } else if (r.kind == PlayKind::FieldGoal || r.kind == PlayKind::ExtraPoint) {
            const bool blocked = r.kick_result == std::uint8_t(KickResult::Blocked) || r.blocked;
            if (blocked) push(D, kBlocked);
            else if (!r.made) push(D, kMissedKick, -1, true);
            else if (r.kind == PlayKind::FieldGoal) {
                push(O, r.kick_distance >= 50 ? kLongFg : kFieldGoal, r.kicker);
                if (drive_plays_ >= 10 || gtime(r) - drive_start_ >= 360 * setup_.rules.time_scale()) push(O, kLongDrive);
            }
        } else if (r.kind == PlayKind::Punt || r.kind == PlayKind::Kickoff) {
            if (r.kind == PlayKind::Punt && (r.kick_result == std::uint8_t(KickResult::Blocked) || r.blocked)) push(D, kBlocked);
            if (r.touchdown && !r.turnover) push(D, kReturnTd, r.returner);
            else if (r.return_yards >= 40) push(D, kLongReturn, r.returner);
            if (r.kind == PlayKind::Punt && drive_team_ == O && drive_plays_ <= 3) push(D, kThreeOut);
        } else if (r.kind == PlayKind::Onside) {
            if (r.made) push(O, kOnside);
        } else if (r.kind == PlayKind::Fake) {
            if (r.first_down || r.made) push(O, kFakeMade);
        }
        if (scrimmage(r.kind)) { // the fade, a snap at a time
            const Scalar a = abs(meter_) / 100;
            meter_ *= 1 - (m.fade_mid + m.fade_top * a * a);
        }
    }
}

// Before a snap: the side it's against at level 3 or more may spend a timeout on it (never its last, never in a half's
// last two minutes); the meter goes back to the middle of the level below.
void Game::momentum_timeout()
{
    const MomentumRules& m = setup_.rules.momentum;
    if (!m.on) return;
    for (int t = 0; t < 2; ++t) {
        const int lvl = team_level(t);
        if (lvl > -3 || state_.timeouts[std::size_t(t)] < 2) continue;
        if ((state_.quarter == 2 || state_.quarter >= 4) && state_.clock < 120 * setup_.rules.time_scale()) continue;
        if (mom_rng_.next_unit() >= m.timeout_chance) continue;
        --state_.timeouts[std::size_t(t)];
        ++mom_timeouts_[std::size_t(t)];
        state_.clock_running = false;
        const int n = -lvl - 1; // the level it drops to (2..4)
        const Scalar mid = (m.cuts[std::size_t(n - 1)] + m.cuts[std::size_t(n)]) / 2;
        meter_ = meter_ > 0 ? mid : -mid;
        note(setup_.teams[std::size_t(t)].name + " timeout, to break the momentum");
    }
}

// A level L moves the listed ratings L points (#90 point 5), his share by point 6.
template <class R> void Game::momentum_shift(int team, R& r) const
{
    const MomentumRules& m = setup_.rules.momentum;
    const int lvl = team_level(team);
    if (lvl == 0) return;
    Scalar f = 1 - m.steady * (Scalar(std::clamp(r.consistency, 1, 20)) - 10) / 10;
    if (lvl < 0) {
        // #184 item 61: his dip x(1 - lead x (leadership - 10) / 10) - below 10 he dips more; resilience out of it.
        f *= 1 - m.lead * (Scalar(std::clamp(r.leadership, 1, 20)) - 10) / 10;
        f = max(f, m.floor);
    }
    const int d = static_cast<int>(std::lround(Scalar(lvl) * f));
    if (d == 0) return;
    card_nudge(r.card, -d); // (the card: his mental ratings, as the fields below)
    if constexpr (std::is_same_v<R, QbRatings>) {
        r.each_mental([&](int& v) { v = nudge(v, d); });
        r.pocket = nudge(r.pocket, d);
        if (r.under_pressure >= 0) r.under_pressure = nudge(r.under_pressure, d);
    } else if constexpr (std::is_same_v<R, LinemanRatings>) {
        for (int* v : {&r.hustle, &r.anticipation, &r.footwork, &r.technique, &r.power_moves}) *v = nudge(*v, d);
        r.scheme = nudge(r.scheme_r(), d);
        r.each_mental_split([&](int& v) { v = nudge(v, d); }); // (pre-snap, play recognition)
    } else {
        for (int* v : {&r.hustle, &r.play_recognition, &r.anticipation, &r.vision, &r.hands, &r.tackling}) *v = nudge(*v, d);
        r.scheme = nudge(r.scheme_r(), d);
        r.presnap = nudge(r.presnap_r(), d);
        r.each_mental_split([&](int& v) { v = nudge(v, d); });
    }
}

// This snap's ratings at the momentum (called after the lapses and the clutch).
void Game::momentum_snap(PassSetup& s, int o)
{
    if (!setup_.rules.momentum.on) return;
    const int d = 1 - o;
    momentum_shift(o, s.qb);
    for (auto& x : s.receivers) momentum_shift(o, x);
    for (auto& x : s.line) momentum_shift(o, x);
    momentum_shift(o, s.te_block);
    momentum_shift(o, s.fb_block);
    for (auto& x : s.defenders) momentum_shift(d, x);
    for (auto& x : s.backers) momentum_shift(d, x);
    for (auto& x : s.rush) momentum_shift(d, x);
}

// The kicker (point 5: kick accuracy), at the full level (no personality ratings on a kicker yet).
KickerRatings Game::kicker_now(int team) const
{
    KickerRatings k = setup_.teams[std::size_t(team)].kicker;
    if (setup_.rules.momentum.on) k.accuracy = nudge(k.accuracy, team_level(team));
    return k;
}

template void Game::momentum_shift<SkillRatings>(int, SkillRatings&) const;
template void Game::momentum_shift<LinemanRatings>(int, LinemanRatings&) const;
template void Game::momentum_shift<QbRatings>(int, QbRatings&) const;

} // namespace fsim
