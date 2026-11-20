// Pass protection (docs/research/football-philosophy/13-deep-pa-protection-pressure.md 4.1-4.6;
// Phase A3): the pre-snap count, the Mike, the slide, and the half slide.
//
//  Jet       today's five-man protection: four man blocks on the down linemen, the centre free to
//            take the first inside blitzer, the back checking before he releases.
//  HalfSlide the centre and the slide-side guard and tackle zone toward the slide (the centre
//            takes the slide-side A gap - our tackle shading him - and the guard is the free zone
//            blocker for the slide-side A / B gaps), the man-side guard and tackle block man, and
//            the back scans the man side inside-out until 0.6 s, then releases.
//
// The declaration rolls on its own random stream (seeded from the play's seed) so a Jet play is the
// same play it was before protections existed.

#include "footballsim/passplay.h"

#include <algorithm>
#include <cmath>

namespace fsim {

namespace {

Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }

} // namespace

const char* to_string(Protection p)
{
    switch (p) {
    case Protection::Auto: return "auto";
    case Protection::Jet: return "jet";
    case Protection::HalfSlideL: return "half slide left";
    case Protection::HalfSlideR: return "half slide right";
    }
    return "?";
}

// Before the snap, on the shown alignment (13 4.2): who could rush, the Mike, the slide.
void PassPlay::declare_protection(bool run)
{
    struct Threat {
        int d;
        Vec2 p; // yards
    };
    std::vector<Threat> off;
    int side_count[2] = {2, 2}; // the four down linemen: two each side (left, right)
    for (int i = 0; i < 7; ++i) {
        const Vec2 p = w_.body(defenders_[std::size_t(i)]).pos / kMetresPerYard;
        const bool box = p.x <= 6 && abs(p.y) <= 6;
        const bool walked_up = p.x <= 2 && abs(p.y) > 6;
        if (!box && !walked_up) continue;
        off.push_back({i, p});
        ++side_count[p.y >= 0 ? 0 : 1];
    }
    // The line owns 5 - 4 down = one off-ball defender: the Mike, the lowest |y| + 0.3 x depth,
    // a yard better on the side with more threats.
    const int heavy = side_count[0] > side_count[1] ? 0 : side_count[1] > side_count[0] ? 1 : -1;
    auto score = [&](const Threat& t) { return abs(t.p.y) + Scalar(0.3) * t.p.x - ((t.p.y >= 0 ? 0 : 1) == heavy ? Scalar(1) : Scalar(0)); };
    std::stable_sort(off.begin(), off.end(), [&](const Threat& a, const Threat& b) { return score(a) < score(b); });
    int mike = off.empty() ? -1 : off[0].d;
    const int next_mike = off.size() > 1 ? off[1].d : -1;
    const Scalar mike_y = off.empty() ? Scalar(0) : off[0].p.y;
    // Slide toward the side with more threats; a tie goes to the Mike's side.
    int slide = side_count[0] > side_count[1] ? 1 : side_count[1] > side_count[0] ? -1 : (mike_y >= 0 ? 1 : -1);

    // Declaration error (13 4.2 step 7): 0.30 x (1 - the centre's pre-snap read) x the look's
    // difficulty - 0.5 against four down and one off-ball linebacker, 1.5 against a mug, three
    // threats off the ball on one side or a disguised shell, 1.0 otherwise. Anticipation stands in
    // for the pre-snap rating. A QB who reads it better re-rolls with his own; his call stands if
    // it's clean.
    int mugs = 0, per_side[2] = {0, 0};
    for (const Threat& t : off) {
        if (t.p.x <= 2 && abs(t.p.y) <= 3) ++mugs;
        ++per_side[t.p.y >= 0 ? 0 : 1];
    }
    Scalar look = Scalar(1);
    if (off.size() == 1) look = Scalar(0.5);
    if (mugs > 0 || per_side[0] >= 3 || per_side[1] >= 3 || disguised_) look = Scalar(1.5);
    Pcg32 decl(setup_.seed * 0x9E3779B97F4A7C15ULL + 0x5bd1e995ULL, 0x2545F4914F6CDD1DULL);
    auto unit_roll = [&]() { return static_cast<Scalar>(decl.next_u32()) / Scalar(4294967296.0); };
    const Scalar c = unit(setup_.line[2].anticipation), q = unit(setup_.qb.decisions);
    bool err = unit_roll() < Scalar(0.30) * (1 - c) * look;
    if (err && q > c) err = unit_roll() < Scalar(0.30) * (1 - q) * look;
    if (err) {
        if (next_mike >= 0 && unit_roll() < Scalar(0.5)) mike = next_mike;
        else slide = -slide;
    }
    mike_ = mike;
    slide_ = slide;
    report_.declared_mike = mike;
    report_.slide = slide;
    report_.declare_error = err;
    if (run) return; // a designed run blocks off the Mike (run_pickups); no protection, no hot

    // The call (13 4.5, 4.2 step 6): five linemen absorb five rushers (four down and the Mike), so
    // Jet unless the box shows a sixth (two or more off-ball threats) - and always for the quick
    // game; then a half slide toward the count's side, the back on a check-release. (T: the
    // research half-slides every dropback with a route for the back; against our even front that
    // cut the four-man rush's pressure from about 40% to 22%.)
    Protection p = setup_.protection;
    if (p == Protection::Auto)
        p = pass_concept().drop == Drop::Quick || off.size() <= 1 ? Protection::Jet : (slide > 0 ? Protection::HalfSlideL : Protection::HalfSlideR);
    if (p == Protection::HalfSlideL) slide_ = 1;
    if (p == Protection::HalfSlideR) slide_ = -1;
    prot_ = p;
    report_.protection = p;
    if (p == Protection::HalfSlideL) {
        pair_ol_ = {0, 2, 3, 4}; // the centre on the left tackle, the left guard free
        helper_ol_ = 1;
    } else if (p == Protection::HalfSlideR) {
        pair_ol_ = {0, 1, 2, 4};
        helper_ol_ = 3;
    }
    // A slide-side 3-technique (outside the guard: Over, Under, Wide 9; section 16, *Fronts*): the
    // guard has him and the centre is the free zone blocker (the uncovered man slides).
    if ((p == Protection::HalfSlideL && dl_start_y_[1] > Scalar(1.4)) || (p == Protection::HalfSlideR && dl_start_y_[2] < -Scalar(1.4))) {
        pair_ol_ = {0, 1, 3, 4};
        helper_ol_ = 2;
    }
    // The hot count (13 4.2 step 6, 5.1): the off-ball threats the protection doesn't absorb - in
    // Jet everyone past the Mike; in a half slide also the first slide-side threat inside 3.5 yd
    // (the free guard) and the first man-side one (the back). The first one left is the hot side;
    // its slot receiver is hot. The QB knows it with chance 0.55 + 0.4 x decisions.
    {
        std::vector<Threat> rest;
        for (const Threat& t : off)
            if (t.d != mike_) rest.push_back(t);
        if (p == Protection::HalfSlideL || p == Protection::HalfSlideR) {
            const Scalar sd = static_cast<Scalar>(p == Protection::HalfSlideL ? 1 : -1);
            for (std::size_t k = 0; k < rest.size(); ++k)
                if (rest[k].p.y * sd > -Scalar(0.5) && rest[k].p.y * sd < Scalar(3.5)) {
                    rest.erase(rest.begin() + std::ptrdiff_t(k));
                    break;
                }
            for (std::size_t k = 0; k < rest.size(); ++k)
                if (rest[k].p.y * sd <= Scalar(0.5)) {
                    rest.erase(rest.begin() + std::ptrdiff_t(k));
                    break;
                }
        }
        if (!rest.empty()) {
            hot_side_ = rest[0].p.y >= 0 ? 1 : -1;
            hot_rcv_ = hot_side_ > 0 ? 1 : 2;
            qb_knows_hot_ = unit_roll() < Scalar(0.55) + Scalar(0.4) * q;
            report_.hot_expected = qb_knows_hot_;
        }
    }
    if (p == Protection::HalfSlideL || p == Protection::HalfSlideR) {
        back_release_ = Scalar(0.6);
        // A zone blocker reads entry into his gap with his normal lag; he isn't late (13 4.3).
        helper_sees_ = 3 + static_cast<int>(std::lround(9 * (1 - unit(setup_.line[std::size_t(helper_ol_)].anticipation))));
    }
}

bool PassPlay::half_slide() const { return prot_ == Protection::HalfSlideL || prot_ == Protection::HalfSlideR; }

// After the snap, the half slide's pickups (13 4.3): the free slide-side guard takes the first
// blitzer into the slide-side A / B gaps; the back takes the first man-side threat that declares
// (inside 1.5 yd of the line) before his release; anyone else coming is unaccounted (the QB's).
void PassPlay::half_slide_pickups()
{
    const int tick = static_cast<int>(w_.tick());
    const Scalar t = w_.time();
    const Scalar s = static_cast<Scalar>(slide_);
    bool helper_busy = false;
    for (const Pickup& pk : pickups_) helper_busy = helper_busy || pk.pair->blocker() == ol_[std::size_t(helper_ol_)];
    int order[7] = {0, 1, 2, 3, 4, 5, 6};
    const Vec2 qb = w_.body(qb_).pos;
    std::stable_sort(order, order + 7, [&](int a, int b) {
        return length(w_.body(defenders_[std::size_t(a)]).pos - qb) < length(w_.body(defenders_[std::size_t(b)]).pos - qb);
    });
    const int back_lag = 3 + static_cast<int>(std::lround(10 * (1 - unit(setup_.receivers[4].anticipation))));
    for (int i : order) {
        if (roles_[std::size_t(i)].job != Job::Blitz || picked_up_by(i) >= 0) continue;
        const Body& d = w_.body(defenders_[std::size_t(i)]);
        if (d.is_down()) continue;
        const Vec2 at = seen(defenders_[std::size_t(i)], 4);
        const Scalar ys = at.y * s;
        if (!helper_busy && ys > -yards(0.5) && ys < yards(3.5) && at.x < yards(3) && tick >= helper_sees_) {
            pick_up(ol_[std::size_t(helper_ol_)], i, false);
            helper_busy = true;
            continue;
        }
        const Vec2 seen_back = seen(defenders_[std::size_t(i)], back_lag);
        // He's coming: at the line, or charging it (inside 4 yd, closing faster than 2 m/s) as the
        // back sees him (13 4.4: a threat that has shown by the release keeps him in; T: the
        // research's at-the-line trigger let the Cover 0 edge blitzer, 5 yd deep at the snap, come
        // after the back had left on his route).
        const Vec2 seen_back2 = seen(defenders_[std::size_t(i)], back_lag + 6);
        const bool charging = seen_back.x < yards(4) && (seen_back.x - seen_back2.x) / (6 * kTickDt) < -2;
        if (!back_blocking_ && screen_rcv_ != 4 && t >= Scalar(0.15) && t < back_release_ && ys <= yards(0.5) && (seen_back.x < yards(1.5) || charging)) {
            pick_up(receivers_[4], i, true);
            continue;
        }
        if (at.x < yards(1)) report_.unblocked = true;
    }
}

} // namespace fsim
