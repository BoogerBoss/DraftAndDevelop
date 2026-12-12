// Route conversions (docs/research/football-philosophy/12-deep-qb-reads.md 3.2-3.4; Phase A5):
// receivers read man or zone and the shell, and adjust - crossers and digs sit in zone windows,
// curls and hitches slide away from the nearest underneath defender, the seam splits the safeties,
// bends away from the post or sits under a cap - and on 3rd down the sit routes go to the sticks. The QB knows the
// conversion (they share the read), so his lead follows the new route.
//
// Only with the read engine: the classic QB (PassSetup::classic_qb) keeps the old fixed routes.

#include "footballsim/curve.h"
#include "footballsim/passplay.h"

#include <algorithm>
#include <cmath>

namespace fsim {

namespace {

Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }
Scalar sgn(Scalar v) { return v >= 0 ? Scalar(1) : Scalar(-1); }
constexpr Scalar kSideline = Scalar(24.38);

enum : std::uint8_t {
    kSat = 1,      // a sit / settle has been decided
    kShifted = 2,  // a curl / hitch has slid
    kSeamRead = 4, // the seam read is done
    kOption = 16,  // the option's break is decided
};

} // namespace

// 3rd and 4th down with 3+ to go (12 3.3): the sit routes' stems go to the sticks - hitch
// max(6, to go + 1) up to 9, curl max(12, to go + 2) up to 15, dig max(12, to go + 1).
// Not called (Rob 2026-12-05: no automatic stretch); kept for the per-route pre-play / pre-snap
// toggle that replaces it (QB Pre-snap Bible, #174, not built yet).
void PassPlay::routes_to_sticks()
{
    if (setup_.classic_qb || setup_.run >= 0 || setup_.down < 3 || setup_.to_go < 3) return;
    const Scalar tg = static_cast<Scalar>(setup_.to_go);
    for (int i = 0; i < 5; ++i) {
        auto& path = paths_[std::size_t(i)];
        const Vec2 st = start_[std::size_t(i)];
        const Scalar out = st.y >= 0 ? Scalar(1) : Scalar(-1);
        auto at = [&](Scalar x, Scalar y) {
            Vec2 p = st + Vec2{x, y * out} * kMetresPerYard;
            p.y = clamp(p.y, -kSideline + 3, kSideline - 3);
            p.x = min(p.x, yards(setup_.yards_to_goal + 9));
            return p;
        };
        switch (route_of(i)) {
        case Route::Hitch: {
            const Scalar stem = clamp(max(Scalar(6), tg + 1), Scalar(6), Scalar(9));
            path = {at(stem, 0), at(stem - 1, 0)};
            break;
        }
        case Route::Curl: {
            const Scalar stem = clamp(max(Scalar(12), tg + 2), Scalar(12), Scalar(15));
            path = {at(stem, 0), at(stem - 2, -1.5)};
            break;
        }
        case Route::Dig: {
            const Scalar stem = clamp(max(Scalar(12), tg + 1), Scalar(12), Scalar(15));
            path = {at(stem, 0), at(stem, -14), at(stem, -30)};
            break;
        }
        default: break;
        }
    }
}

// Each tick of the dropback: the receivers' reads and conversions.
void PassPlay::convert_routes()
{
    if (setup_.classic_qb || is_run() || phase_ != PlayPhase::Dropback) return;
    if (setup_.full_line) sight_routes();
    const Scalar t = w_.time();
    for (int i = 0; i < 5; ++i) {
        const std::size_t u = std::size_t(i);
        if (blocking(i)) continue;
        const Body& r = w_.body(receivers_[u]);
        // Man or zone (12 3.2): at 0.7 s or 5 yards, again at 1.2 s for match coverage (a match
        // defender locks on after the release). Wrong with chance 0.10 + 0.32 x (0.75 - coverage recognition), at
        // least 2% (#89 A: 0.21 at 40, 0.10 at 75 as before; was 0.25 - 0.20 x route running, which it plays as
        // until management sends it).
        // A man defender on him reads man; a match call's defender who has locked on by 1.2 s
        // reads man on the re-check (zone defenders matching inside their zone don't count).
        auto man_on_him = [&]() {
            for (int d = 0; d < 7; ++d)
                if (man_[std::size_t(d)] == i) return true;
            return false;
        };
        const Coverage cov = setup_.coverage;
        const bool match_call = cov == Coverage::Cover3Match || cov == Coverage::Cover4 || cov == Coverage::Palms || cov == Coverage::Cover6;
        // #184 item 55: his pre-snap read - right, he plays it from the snap (no hesitation, no read after); wrong, he
        // commits the wrong branch until his read after the snap (below) corrects it, or not.
        if (!rcv_mz_[u] && presnap_right_[u]) {
            rcv_mz_[u] = 1;
            rcv_man_[u] = man_on_him();
        } else if (!rcv_mz_[u] && !presnap_wrong_set_[u]) {
            presnap_wrong_set_[u] = true;
            rcv_man_[u] = !man_on_him();
        }
        if (!rcv_mz_[u] && (t >= Scalar(0.7) || r.pos.x - start_[u].x >= yards(5))) {
            rcv_mz_[u] = 1;
            // #184 item 73: wrong 5 / 10 / 20 / 32% (one curve with the QB's).
            bool now = man_on_him();
            if (rng01() < rating_curve(setup_.receivers[u].reading_defense_r(), Scalar(0.05), Scalar(0.10), Scalar(0.20), Scalar(0.32))) now = !now;
            // #184 item 76: off a wrong pre-snap branch, reading it right now, he switches to the right branch after 0.2 s.
            if (presnap_wrong_set_[u] && now != rcv_man_[u]) {
                switch_at_[u] = static_cast<int>(w_.tick()) + 12;
                switch_to_[u] = now;
            } else {
                rcv_man_[u] = now;
            }
        }
        if (switch_at_[u] >= 0 && static_cast<int>(w_.tick()) >= switch_at_[u]) {
            rcv_man_[u] = switch_to_[u];
            switch_at_[u] = -1;
        }
        if (rcv_mz_[u] == 1 && t >= Scalar(1.2)) {
            rcv_mz_[u] = 2;
            // the match-call recheck: only when the play draws it (F6)
            for (int d = 0; d < 7 && match_call && (drawn_of(i) & kDrawnRecheck) && !rcv_man_[u]; ++d)
                if (lock_[std::size_t(d)] == i) rcv_man_[u] = true;
        }
        if (!rcv_mz_[u] && !presnap_wrong_set_[u]) continue;

        auto& path = paths_[u];
        int& wp = waypoint_[u];
        std::uint8_t& done = converted_[u];
        const Route route = route_of(i);
        const Scalar out = start_[u].y >= 0 ? Scalar(1) : Scalar(-1);
        const int lag = defender_lag(4);
        // #89 A: how far he slides away from the nearest underneath defender when he settles against zone:
        // x(1 + 2 x (coverage recognition - 0.75)), at least 0: 0.3 at 40, 1.48 at 99.
        const Scalar slide = max(Scalar(0), 1 + 2 * (unit(setup_.receivers[u].reading_defense_r()) - Scalar(0.75)));
        auto nearest_under = [&](Vec2 p, Scalar& dist) {
            int best = -1;
            dist = 1e9;
            for (int d = 0; d < 7; ++d) {
                const Vec2 q = seen(defenders_[std::size_t(d)], lag);
                if (q.x < yards(1) || q.x > yards(12)) continue;
                const Scalar dd = length(q - p);
                if (dd < dist) {
                    dist = dd;
                    best = d;
                }
            }
            return best;
        };
        auto nobody_within = [&](Vec2 p, Scalar radius) {
            for (BodyId d : defenders_)
                if (length(seen(d, lag) - p) < radius) return false;
            return true;
        };
        // Settle where he can stop: his braking distance ahead (the route code brakes him into a
        // last waypoint), so the QB's lead and his feet agree.
        auto settle_here = [&]() {
            const Scalar v = length(r.vel);
            const Scalar decel = r.params.max_drive_force / r.params.mass * Scalar(0.8);
            path = {r.pos + normalized_or(r.vel, {1, 0}) * (Scalar(0.5) + v * v / (2 * decel))};
            wp = 0;
            done |= kSat;
        };

        switch (route) {
        case Route::Option:
            // The option (Y-option; Rob 2026-11-18; T): at 5 yards he breaks. Man: away from his
            // man's leverage - out if he's inside him, in if he's outside - flat across at 6
            // yards. Zone: he sits, sliding up to 2 yards away from the nearest underneath
            // defender, facing the QB.
            if (!(done & kOption) && r.pos.x - start_[u].x >= yards(5)) {
                done |= kOption;
                if (rcv_man_[u]) {
                    int m = -1;
                    for (int d = 0; d < 7; ++d)
                        if (man_[std::size_t(d)] == i) m = d;
                    Scalar dd = 0;
                    if (m < 0) m = nearest_under(r.pos, dd);
                    const Scalar inside = m >= 0 && (seen(defenders_[std::size_t(m)], lag).y - r.pos.y) * out < 0 ? Scalar(1) : Scalar(-1);
                    const Scalar dir = inside > 0 ? out : -out; // break away from him
                    const Scalar x = r.pos.x + yards(0.5);
                    path = {Vec2{x, r.pos.y + dir * yards(6)}, Vec2{x, clamp(r.pos.y + dir * yards(16), -kSideline + 3, kSideline - 3)}};
                    for (Vec2& q : path) q.y = clamp(q.y, -kSideline + 3, kSideline - 3);
                    wp = 0;
                } else {
                    Vec2 spot = r.pos + Vec2{yards(1), 0};
                    Scalar d = 0;
                    const int k = nearest_under(spot, d);
                    if (k >= 0 && d < yards(4)) {
                        const Scalar away = sgn(spot.y - seen(defenders_[std::size_t(k)], lag).y);
                        spot.y = clamp(spot.y + away * yards(2) * slide * (1 - d / yards(4) * Scalar(0.5)), -kSideline + 3, kSideline - 3);
                    }
                    path = {spot};
                    wp = 0;
                    done |= kSat;
                }
            }
            break;
        case Route::Drag:
            // Zone: settle in the first window once across the middle (a yard past it, at his depth -
            // 4+ yards downfield - nobody within 4 yards). Man: run through. Only when the play draws the sit (F6).
            if ((drawn_of(i) & kDrawnSit) && !rcv_man_[u] && !(done & kSat) && wp >= 1 && r.pos.x >= yards(4) && r.pos.y * out < -yards(1) && nobody_within(r.pos, yards(4)))
                settle_here();
            break;
        case Route::Dig:
        case Route::DeepDig:
            // Zone against two-high: sit in the hole past the hook, in front of the safety (3 yards
            // across his break, nobody within 4). One-high or man: run through. Only when the play draws the sit (F6).
            if ((drawn_of(i) & kDrawnSit) && !rcv_man_[u] && shell_read_ == Shell::Open && !(done & kSat) && wp >= 2 && (start_[u].y - r.pos.y) * out > yards(17) &&
                nobody_within(r.pos, yards(4)))
                settle_here();
            break;
        case Route::Curl:
        case Route::Hitch:
            // Zone: slide the settle point away from the nearest underneath defender (up to 2
            // yards on a curl, 1.5 on a hitch) as he comes out of the stem.
            if (!rcv_man_[u] && !(done & kShifted) && wp == 1 && path.size() == 2) {
                done |= kShifted;
                Scalar d = 0;
                const int k = nearest_under(path[1], d);
                if (k >= 0 && d < yards(4)) {
                    const Scalar away = sgn(path[1].y - seen(defenders_[std::size_t(k)], lag).y);
                    const Scalar most = route == Route::Curl ? yards(2) : yards(1.5);
                    path[1].y = clamp(path[1].y + away * most * slide * (1 - d / yards(4) * Scalar(0.5)), -kSideline + 3, kSideline - 3);
                }
            }
            break;
        case Route::Seam:
            // The seam read at 10 yards (12 3.4).
            if (!(done & kSeamRead) && r.pos.x >= yards(10)) {
                done |= kSeamRead;
                if (shell_read_ == Shell::Zero || rcv_man_[u]) break; // run through, stack the man
                int deep[2] = {-1, -1};
                int post = -1;
                for (int d = 0; d < 7; ++d) {
                    const Vec2 q = seen(defenders_[std::size_t(d)], lag);
                    if (q.x < yards(10)) continue;
                    if (abs(q.y) <= yards(8) && (post < 0 || q.x > seen(defenders_[std::size_t(post)], lag).x)) post = d;
                    const int s = q.y >= 0 ? 0 : 1;
                    if (deep[s] < 0 || q.x > seen(defenders_[std::size_t(deep[s])], lag).x) deep[s] = d;
                }
                if (shell_read_ == Shell::Closed) {
                    // The post safety has gone 3 yards to the other seam: bend to the post.
                    if (post >= 0 && seen(defenders_[std::size_t(post)], lag).y * out <= -yards(3)) {
                        Vec2 p = start_[u] + Vec2{yards(30), -out * yards(8)};
                        path = {p};
                        wp = 0;
                    }
                    break;
                }
                // Two-high: capped (a deep defender within 3 yards over the top and an underneath
                // one 3+ yards under) -> sit at 13 facing the QB; otherwise split the safeties.
                bool capped = false, under = false;
                for (int d = 0; d < 7; ++d) {
                    const Vec2 q = seen(defenders_[std::size_t(d)], lag);
                    if (q.x >= r.pos.x && length(q - r.pos) <= yards(3)) capped = true;
                    if (q.x < r.pos.x - yards(3) && abs(q.y - r.pos.y) <= yards(4)) under = true;
                }
                if (capped && under) {
                    path = {Vec2{yards(13), r.pos.y}};
                    wp = 0;
                    done |= kSat;
                } else if (deep[0] >= 0 && deep[1] >= 0) {
                    const Scalar mid = Scalar(0.5) * (seen(defenders_[std::size_t(deep[0])], lag).y + seen(defenders_[std::size_t(deep[1])], lag).y);
                    // Split: the half of the field between the safeties on his side.
                    const Scalar safety_y = seen(defenders_[std::size_t(deep[out > 0 ? 0 : 1])], lag).y;
                    path = {Vec2{yards(40), Scalar(0.5) * (mid + safety_y)}};
                    wp = 0;
                }
            }
            break;
        default: break;
        }
    }
}

// How long until receiver i is out of his break (for an anticipation throw), -1 if he's past it
// or runs a vertical with no break.
Scalar PassPlay::time_to_break(int i) const
{
    const auto& path = paths_[std::size_t(i)];
    const int wp = waypoint_[std::size_t(i)];
    if (wp != 0 || path.size() < 2) return -1;
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    return length(path[0] - r.pos) / max(length(r.vel), Scalar(3));
}

} // namespace fsim
