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

#include "footballsim/curve.h"
#include "footballsim/passplay.h"

#include <algorithm>
#include <cmath>

namespace fsim {

namespace {

Scalar unit(int rating) { return clamp(static_cast<Scalar>(rating) / 100, 0, 1); }

// The chip's window (T: from the gun spot the back reaches the end about 1 s after the snap - the
// research's 0.7 s is from a closer, under-centre set).
constexpr Scalar kChipWindow = Scalar(1.1);

} // namespace

// The chip's shove on an end on side s (+1 left): back upfield, off his rush, and a little wider
// (T: pushed inward - the research's "toward his inside" - it cut the end's corner for him: pressure
// 25.5% with every dropback chipped against 21.8% without).
Vec2 kChipShove(Scalar s) { return Vec2{Scalar(1400), s * Scalar(500)}; }

namespace {
constexpr Scalar kOlSpot[5] = {Scalar(2.8), Scalar(1.4), Scalar(0), Scalar(-1.4), Scalar(-2.8)}; // the line's spots across (m)

Vec2 steer_to(Vec2 from, Vec2 to, Scalar slow_radius)
{
    const Vec2 d = to - from;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return {};
    return d / dist * min(Scalar(1), dist / slow_radius);
}

} // namespace

const char* to_string(Protection p)
{
    switch (p) {
    case Protection::Auto: return "auto";
    case Protection::Jet: return "jet";
    case Protection::HalfSlideL: return "half slide left";
    case Protection::HalfSlideR: return "half slide right";
    case Protection::SlideL: return "slide left";
    case Protection::SlideR: return "slide right";
    case Protection::BOB: return "BOB";
    case Protection::SevenL: return "seven left";
    case Protection::SevenR: return "seven right";
    case Protection::MaxL: return "max left";
    case Protection::MaxR: return "max right";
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
        if (abs(p.y) > Scalar(0.5)) ++side_count[p.y > 0 ? 0 : 1]; // #34 round 3: dead centre counts for neither
    }
    // The line owns 5 - 4 down = one off-ball defender: the Mike, the lowest |y| + 0.3 x depth,
    // a yard better on the side with more threats.
    const int heavy = side_count[0] > side_count[1] ? 0 : side_count[1] > side_count[0] ? 1 : -1;
    auto score = [&](const Threat& t) { return abs(t.p.y) + Scalar(0.3) * t.p.x - ((t.p.y >= 0 ? 0 : 1) == heavy ? Scalar(1) : Scalar(0)); };
    std::stable_sort(off.begin(), off.end(), [&](const Threat& a, const Threat& b) { return score(a) < score(b); });
    int mike = off.empty() ? -1 : off[0].d;
    const int next_mike = off.size() > 1 ? off[1].d : -1;
    const Scalar mike_y = off.empty() ? Scalar(0) : off[0].p.y;
    // Slide toward the side with more threats; a tie goes to the Mike's side, and a Mike in the middle
    // sends it away from the back (he has the man side; #34 round 3 - ties went left, 57% of slides).
    const int back_away = w_.body(receivers_[4]).pos.y > 0 ? -1 : 1;
    int slide = side_count[0] > side_count[1] ? 1 : side_count[1] > side_count[0] ? -1 : (abs(mike_y) > Scalar(0.5) ? (mike_y > 0 ? 1 : -1) : back_away);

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
    const Scalar c = unit(setup_.line[2].presnap_r()), q = unit(setup_.qb.presnap_r()); // #89 C: the centre's pre-snap (was anticipation)
    // #184 item 59: wrong 1 / 8 / 15 / 22% against a hard look (x1.5 above), by pre-snap.
    auto wrong = [&](int r) { return rating_curve(r, Scalar(0.01), Scalar(0.08), Scalar(0.15), Scalar(0.22)) * look / Scalar(1.5); };
    bool err = unit_roll() < wrong(setup_.line[2].presnap_r());
    if (err && q > c) err = unit_roll() < wrong(setup_.qb.presnap_r());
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
    if (p == Protection::Auto && setup_.protection_menu) p = call_protection(int(off.size()), per_side, slide, unit_roll());
    if (p == Protection::Auto)
        p = pass_concept().drop == Drop::Quick || off.size() <= 1 ? Protection::Jet : (slide > 0 ? Protection::HalfSlideL : Protection::HalfSlideR);
    // Seven and Max need their extra blockers: no tight end, it's the half slide (Max without a
    // fullback or second tight end is Seven).
    if ((p == Protection::SevenL || p == Protection::SevenR || p == Protection::MaxL || p == Protection::MaxR) && te_ < 0)
        p = (p == Protection::SevenL || p == Protection::MaxL) ? Protection::HalfSlideL : Protection::HalfSlideR;
    if ((p == Protection::MaxL || p == Protection::MaxR) && fb_ < 0 && te2_ < 0) p = p == Protection::MaxL ? Protection::SevenL : Protection::SevenR;
    // A full slide needs the back to block the backside end: on a screen, the half slide.
    if ((p == Protection::SlideL || p == Protection::SlideR) && pass_concept().routes[4] == Route::Screen)
        p = p == Protection::SlideL ? Protection::HalfSlideL : Protection::HalfSlideR;
    if (p == Protection::HalfSlideL || p == Protection::SlideL || p == Protection::SevenL || p == Protection::MaxL) slide_ = 1;
    if (p == Protection::HalfSlideR || p == Protection::SlideR || p == Protection::SevenR || p == Protection::MaxR) slide_ = -1;
    prot_ = p;
    report_.protection = p;
    const bool half = half_slide();
    if (half && slide_ > 0) {
        pair_ol_ = {0, 2, 3, 4}; // the centre on the left tackle, the left guard free
        helper_ol_ = 1;
    } else if (half) {
        pair_ol_ = {0, 1, 2, 4};
        helper_ol_ = 3;
    }
    // A slide-side 3-technique (outside the guard: Over, Under, Wide 9; section 16, *Fronts*): the
    // guard has him and the centre is the free zone blocker (the uncovered man slides).
    if (half && ((slide_ > 0 && dl_start_y_[1] > Scalar(1.4)) || (slide_ < 0 && dl_start_y_[2] < -Scalar(1.4)))) {
        pair_ol_ = {0, 1, 3, 4};
        helper_ol_ = 2;
    }
    // A full slide (13 4.3): every lineman zones the gap on his slide-side shoulder and owns the first
    // down lineman in it (the slide side's first; a gap with two, the second goes to the next man
    // back); the backside end - outside the backside tackle - is the back's. The linemen left with
    // nobody are free zone blockers: they pick up blitzers into their gaps and help.
    if (full_slide()) {
        const Scalar s = static_cast<Scalar>(slide_);
        int order[4] = {0, 1, 2, 3};
        std::stable_sort(order, order + 4, [&](int a, int b) { return dl_start_y_[std::size_t(a)] * s > dl_start_y_[std::size_t(b)] * s; });
        bool taken[5] = {false, false, false, false, false};
        for (int k : order) {
            const Scalar ys = dl_start_y_[std::size_t(k)] * s;
            int own = -1; // the lineman whose slide-side gap he's in
            for (int o = 0; o < 5; ++o) {
                const Scalar lo = kOlSpot[o] * s;
                const bool widest = lo >= Scalar(2.7);
                if (ys >= lo && (widest || ys < lo + Scalar(1.4))) own = o;
            }
            // Walk back from his gap's owner to the first lineman free (none: the back).
            int o = own;
            while (o >= 0 && taken[o]) {
                int next = -1;
                for (int qq = 0; qq < 5; ++qq)
                    if (kOlSpot[qq] * s < kOlSpot[o] * s - Scalar(0.1) && (next < 0 || kOlSpot[qq] * s > kOlSpot[next] * s)) next = qq;
                o = next;
            }
            // The backside end with the backside tackle's gap empty: the tackle takes him and the back
            // has the backside edge instead (T: the back on an end gave up 20% sacks to a four-man rush).
            if (o < 0) {
                int bt = -1;
                for (int qq = 0; qq < 5; ++qq)
                    if (bt < 0 || kOlSpot[qq] * s < kOlSpot[bt] * s) bt = qq;
                if (!taken[bt]) o = bt;
            }
            if (o < 0) {
                pair_ol_[std::size_t(k)] = 6; // the back
                back_pair_ = k;
            } else {
                pair_ol_[std::size_t(k)] = o;
                taken[o] = true;
            }
        }
        // The free ones, slide side first: the first is the helper (as the half slide's guard).
        int n = 0;
        int ol_order[5] = {0, 1, 2, 3, 4};
        std::stable_sort(ol_order, ol_order + 5, [&](int a, int b) { return kOlSpot[a] * s > kOlSpot[b] * s; });
        for (int o : ol_order)
            if (!taken[o] && n < 2) free_ol_[std::size_t(n++)] = o;
        helper_ol_ = free_ol_[0] >= 0 ? free_ol_[0] : 2;
        if (back_pair_ >= 0) back_blocking_ = true;
    }
    // The tags (13 2.1, 4.4): scan - the back stays in looking until 0.9 s; chip - on his way out he
    // chips the edge rusher on the man side (the slide's other side; in Jet or BOB the better one).
    {
        const bool back_free = pass_concept().routes[4] != Route::Screen && !full_slide() && pass_concept().fake <= 0;
        const bool third_long = setup_.down >= 3 && setup_.to_go >= 7;
        const Scalar scan_p = third_long ? Scalar(0.30) : Scalar(0.15);
        const bool scan_roll = setup_.protection_menu && unit_roll() < scan_p;
        scan_ = back_free && p != Protection::Jet && (setup_.scan == 1 || (setup_.scan < 0 && scan_roll));
        report_.scan = scan_;
        // #34 step 4: the chip goes where the help is needed - the edge with the bigger mismatch over
        // his tackle (edge_need) - with chance 0.04 + 0.5 x min(1, (that need - the other side's) / 24):
        // a 99 end over a 75 tackle draws it half the time; a 99 tackle sends it to the other side. (It
        // was the better end, at 0.5 if his rating was 85+ whoever blocked him, else 0.04.)
        int cs = 0;
        const Scalar need_l = edge_need(0), need_r = edge_need(3);
        if (half_slide()) cs = -slide_;
        else cs = need_l >= need_r ? 1 : -1;
        const int de = cs > 0 ? 0 : 3;
        const Scalar gap = cs > 0 ? need_l - need_r : need_r - need_l;
        const Scalar chip_p = Scalar(0.04) + Scalar(0.5) * clamp(gap / 24, Scalar(0), Scalar(1));
        const bool chip_roll = setup_.protection_menu && unit_roll() < chip_p;
        if (back_free && !scan_ && pass_concept().drop != Drop::Quick && (setup_.chip == 1 || (setup_.chip < 0 && chip_roll))) {
            chip_side_ = cs;
            chip_de_ = de;
            report_.chip = true;
        }
    }
    // The hot count (13 4.2 step 6, 5.1): the off-ball threats the protection doesn't absorb - in
    // Jet everyone past the Mike; in a half slide also the first slide-side threat inside 3.5 yd
    // (the free guard) and the first man-side one (the back). The first one left is the hot side;
    // its slot receiver is hot. The QB knows it with chance 0.55 + 0.4 x pre-snap.
    {
        std::vector<Threat> rest;
        for (const Threat& t : off)
            if (t.d != mike_) rest.push_back(t);
        if (half_slide() || full_slide()) {
            const Scalar sd = static_cast<Scalar>(slide_);
            for (std::size_t k = 0; k < rest.size(); ++k)
                if (rest[k].p.y * sd > -Scalar(0.5) && rest[k].p.y * sd < Scalar(3.5)) {
                    rest.erase(rest.begin() + std::ptrdiff_t(k));
                    break;
                }
            // The back takes the first man-side one - not in a full slide (he has the end), where
            // the second free lineman takes the next slide-side one instead.
            if (!full_slide()) {
                for (std::size_t k = 0; k < rest.size(); ++k)
                    if (rest[k].p.y * sd <= Scalar(0.5)) {
                        rest.erase(rest.begin() + std::ptrdiff_t(k));
                        break;
                    }
            } else if (free_ol_[1] >= 0) {
                for (std::size_t k = 0; k < rest.size(); ++k)
                    if (rest[k].p.y * sd > -Scalar(2)) {
                        rest.erase(rest.begin() + std::ptrdiff_t(k));
                        break;
                    }
            }
        }
        if (p == Protection::BOB && !rest.empty()) rest.erase(rest.begin()); // the back: the next one, either side
        // Seven and Max: each extra blocker absorbs the first threat left on his side (the tight end
        // on his; Max's fullback or second tight end on his).
        // Each has that threat as his man (Rob 2026-11-20): he sets up on him from the snap and takes him
        // the moment he comes (stay_in_inputs); the back leaves him alone.
        auto absorb = [&](int rcv) {
            if (rcv < 0) return;
            const Scalar side = w_.body(receivers_[std::size_t(rcv)]).pos.y >= 0 ? Scalar(1) : Scalar(-1);
            for (std::size_t k = 0; k < rest.size(); ++k)
                if (rest[k].p.y * side > 0) {
                    stay_assign_[std::size_t(rcv)] = rest[k].d;
                    rest.erase(rest.begin() + std::ptrdiff_t(k));
                    return;
                }
        };
        const bool seven = p == Protection::SevenL || p == Protection::SevenR || p == Protection::MaxL || p == Protection::MaxR;
        if (seven) absorb(te_);
        if (p == Protection::MaxL || p == Protection::MaxR) absorb(fb_ >= 0 ? fb_ : te2_);
        if (!rest.empty()) {
            hot_side_ = rest[0].p.y >= 0 ? 1 : -1;
            hot_rcv_ = hot_side_ > 0 ? 1 : 2;
            qb_knows_hot_ = unit_roll() < rating_curve(setup_.qb.presnap_r(), Scalar(0.95), Scalar(0.85), Scalar(0.65), Scalar(0.45)); // #184 item 57
            (void)q;
            report_.hot_expected = qb_knows_hot_;
        }
    }
    if (p == Protection::BOB) {
        back_release_ = scan_ ? Scalar(0.9) : Scalar(0.6);
        helper_sees_ = 3 + reaction_lag(setup_.line[2].anticipation); // #184 item 41: the helper's timing is anticipation's
    }
    if (chip_side_ != 0) back_release_ = kChipWindow; // out by then, chip or no chip
    if (half_slide() || full_slide()) {
        back_release_ = scan_ ? Scalar(0.9) : chip_side_ != 0 ? kChipWindow : Scalar(0.6);
        // A zone blocker reads entry into his gap with his normal lag; he isn't late (13 4.3).
        helper_sees_ = reaction_lag(setup_.line[std::size_t(helper_ol_)].anticipation); // #184 item 41
    }
}

bool PassPlay::half_slide() const
{
    return prot_ == Protection::HalfSlideL || prot_ == Protection::HalfSlideR || prot_ == Protection::SevenL || prot_ == Protection::SevenR ||
           prot_ == Protection::MaxL || prot_ == Protection::MaxR;
}

// The offense's call from the whole menu (Rob 2026-11-20; 13 4.5, the weights T): the quick game,
// screens and play-action keep their protection (Jet, or the half slide); a dropback picks by the look
// and personnel - a half slide by default; Seven with a tight end on a deep drop, Max with a second
// back or tight end too; a full slide toward a side the count shows three or more threats on (or the
// better edge rusher); BOB against a balanced box. u: one uniform roll.
// How much help the edge rusher k (0 left, 3 right) needs blocked (#34 step 4): his rush ratings
// (speed, finesse, power, technique) over the pass-blocking ratings (strength, footwork, technique,
// anticipation) of the tackle across from him, in rating points.
Scalar PassPlay::edge_need(int k) const
{
    const LinemanRatings& r = setup_.rush[std::size_t(k)];
    const LinemanRatings& t = setup_.line[std::size_t(k == 0 ? 0 : 4)];
    return Scalar(r.speed + r.finesse_moves + r.power_moves + r.technique) / 4 - Scalar(t.strength + t.footwork + t.technique + t.anticipation) / 4;
}

Protection PassPlay::call_protection(int threats, const int per_side[2], int slide, Scalar u)
{
    const PassConcept& c = pass_concept();
    if (c.drop == Drop::Quick || threats <= 1 || c.fake > 0 || c.routes[4] == Route::Screen) return Protection::Auto;
    const bool deep = c.drop == Drop::Deep;
    const bool overload = per_side[0] >= 3 || per_side[1] >= 3;
    // The mismatch (13 4.5: x1.5; #34 step 4): a full slide toward the edge with the bigger mismatch over
    // his tackle, weight 0.08 + 0.3 x min(1, (that need - the other side's) / 24). (It was toward an end
    // rated 85+, weight 0.3, whoever blocked him.)
    const Scalar el = edge_need(0), er = edge_need(3);
    const Scalar mismatch = clamp(abs(el - er) / 24, Scalar(0), Scalar(1));
    const int toward = overload ? (per_side[0] >= 3 ? 1 : -1) : (mismatch > Scalar(0.2) ? (el >= er ? 1 : -1) : slide);
    // A zero look (nobody deep): keeping one man in only adds a rusher (his man green-dogs) - Seven
    // x0.2, the half slide and the hot instead. Max is the other answer (Rob 2026-11-20): everyone
    // blocked and the one-on-one thrown up - x2 on a deep drop. (T: before Max's read, 40% sacks
    // against Cover 0; with it, 8.5%.)
    bool zero = true;
    for (BodyId d : defenders_) zero = zero && w_.body(d).pos.x < yards(10.5);
    const Scalar keep = zero ? Scalar(0.2) : Scalar(1);
    const Scalar w[5] = {
        Scalar(1.0),                                                                           // half slide
        keep * (te_ >= 0 ? (deep ? Scalar(0.45) : Scalar(0.15)) : Scalar(0)),                           // seven
        (zero ? Scalar(2) : Scalar(1)) * (te_ >= 0 && (fb_ >= 0 || te2_ >= 0) && deep ? Scalar(0.2) : Scalar(0)), // max: shots only
        overload ? Scalar(0.6) : Scalar(0.08) + Scalar(0.3) * mismatch,                        // full slide
        !overload ? Scalar(0.25) : Scalar(0.05),                                               // BOB
    };
    Scalar total = 0;
    for (Scalar x : w) total += x;
    Scalar r = u * total;
    int pick = 4;
    for (int k = 0; k < 5; ++k) {
        if (r < w[k]) {
            pick = k;
            break;
        }
        r -= w[k];
    }
    const bool left = (pick == 3 ? toward : slide) > 0;
    switch (pick) {
    case 1: return left ? Protection::SevenL : Protection::SevenR;
    case 2: return left ? Protection::MaxL : Protection::MaxR;
    case 3: return left ? Protection::SlideL : Protection::SlideR;
    case 4: return Protection::BOB;
    default: return left ? Protection::HalfSlideL : Protection::HalfSlideR;
    }
}

// A full slide's free zone blockers (13 4.3, zone rule): each owns his slide-side gap and picks up the
// first blitzer into it (closest to the QB first) once he reads it; the back has the backside end.
// #92 (Rob 2026-12-02): how late a blocker sees a blitzer entering his gap - 4 ticks at play recognition 70 (a
// blocker's default; as before, when every blocker saw him 4 ticks late), 1 at 99, 8 at 40.
static int pickup_lag(const LinemanRatings& l) { return reaction_lag(l.anticipation); } // #184 item 41: anticipation's lag

void PassPlay::slide_pickups()
{
    const int tick = static_cast<int>(w_.tick());
    const Scalar s = static_cast<Scalar>(slide_);
    int order[7] = {0, 1, 2, 3, 4, 5, 6};
    const Vec2 qb = w_.body(qb_).pos;
    std::stable_sort(order, order + 7, [&](int a, int b) {
        return length(w_.body(defenders_[std::size_t(a)]).pos - qb) < length(w_.body(defenders_[std::size_t(b)]).pos - qb);
    });
    for (int i : order) {
        if (roles_[std::size_t(i)].job != Job::Blitz || picked_up_by(i) >= 0) continue;
        const Body& d = w_.body(defenders_[std::size_t(i)]);
        if (d.is_down()) continue;
        const Vec2 at = seen(defenders_[std::size_t(i)], 4);
        const Scalar ys = at.y * s; // (the back's read, below)
        bool taken = false;
        for (int f : free_ol_) {
            if (f < 0 || taken) continue;
            bool busy = false;
            for (const Pickup& pk : pickups_) busy = busy || pk.pair->blocker() == ol_[std::size_t(f)];
            if (busy) continue;
            // #184 item 41: whether he sees the blitzer is play recognition, read once a play (sees_blitz_); when is
            // anticipation's lag.
            if (!sees_blitz_[std::size_t(f)]) continue;
            const int sees = reaction_lag(setup_.line[std::size_t(f)].anticipation);
            const Vec2 at_f = seen(defenders_[std::size_t(i)], pickup_lag(setup_.line[std::size_t(f)])); // (#92: where he saw him)
            const Scalar ys_f = at_f.y * s;
            const Scalar lo = kOlSpot[f] * s - yards(0.5), hi = kOlSpot[f] * s + Scalar(1.4) + yards(0.5);
            const bool widest = kOlSpot[f] * s >= Scalar(2.7);
            if (ys_f > lo && (widest || ys_f < hi) && at_f.x < yards(3) && tick >= sees) {
                pick_up(ol_[std::size_t(f)], i, false);
                taken = true;
            }
        }
        if (taken) continue;
        // The back (when the backside tackle has the end): the first backside blitzer to declare,
        // until his release - the widest first (the order is by distance to the QB; the edge comes
        // from outside).
        if (back_pair_ < 0 && !back_blocking_ && screen_rcv_ != 4 && w_.time() >= Scalar(0.15) && w_.time() < back_release_ && ys < yards(0.5)) {
            const int back_lag = back_ids_ ? std::max(1, reaction_lag(setup_.receivers[4].anticipation) / 2) : reaction_lag(setup_.receivers[4].anticipation); // #184 item 56
            const Vec2 sb = seen(defenders_[std::size_t(i)], back_lag), sb2 = seen(defenders_[std::size_t(i)], back_lag + 6);
            const bool charging = sb.x < yards(4) && (sb.x - sb2.x) / (6 * kTickDt) < -2;
            if ((sb.x < yards(1.5) || charging) && !kept_in_edge(sb)) {
                pick_up(receivers_[4], i, true);
                continue;
            }
        }
        if (at.x < yards(1)) report_.unblocked = true;
    }
}

// BOB (13 4.3): the four down linemen man-blocked, the centre on the declared Mike if he comes (else,
// after his lag and 6 ticks more, any blitzer passing within 1.5 yd of him), the back scanning both
// sides - closest to the QB first - for the first one who declares, until his release.
void PassPlay::bob_pickups()
{
    const int tick = static_cast<int>(w_.tick());
    const Scalar t = w_.time();
    bool center_busy = false;
    for (const Pickup& pk : pickups_) center_busy = center_busy || pk.pair->blocker() == ol_[2];
    int order[7] = {0, 1, 2, 3, 4, 5, 6};
    const Vec2 qb = w_.body(qb_).pos;
    std::stable_sort(order, order + 7, [&](int a, int b) {
        return length(w_.body(defenders_[std::size_t(a)]).pos - qb) < length(w_.body(defenders_[std::size_t(b)]).pos - qb);
    });
    const bool mike_rushes = mike_ >= 0 && roles_[std::size_t(mike_)].job == Job::Blitz;
    const int back_lag = back_ids_ ? std::max(1, reaction_lag(setup_.receivers[4].anticipation) / 2) : reaction_lag(setup_.receivers[4].anticipation); // #184 item 56
    const Vec2 cpos = w_.body(ol_[2]).pos;
    for (int i : order) {
        if (roles_[std::size_t(i)].job != Job::Blitz || picked_up_by(i) >= 0) continue;
        const Body& d = w_.body(defenders_[std::size_t(i)]);
        if (d.is_down()) continue;
        const Vec2 at = seen(defenders_[std::size_t(i)], pickup_lag(setup_.line[2])); // (#92: the centre's read)
        const bool centre_man = mike_rushes ? i == mike_ : (tick >= helper_sees_ + 6 && length(at - cpos) < yards(1.5));
        if (!center_busy && centre_man && at.x < yards(3) && tick >= helper_sees_) {
            pick_up(ol_[2], i, false);
            center_busy = true;
            continue;
        }
        const Vec2 sb = seen(defenders_[std::size_t(i)], back_lag), sb2 = seen(defenders_[std::size_t(i)], back_lag + 6);
        const bool charging = sb.x < yards(4) && (sb.x - sb2.x) / (6 * kTickDt) < -2;
        if (!back_blocking_ && screen_rcv_ != 4 && t >= Scalar(0.15) && t < back_release_ && (sb.x < yards(1.5) || charging) &&
            (i != mike_ || center_busy)) {
            pick_up(receivers_[4], i, true);
            continue;
        }
        if (at.x < yards(1)) report_.unblocked = true;
    }
}

// The chip (13 4.4): on his way out the back aims at the edge rusher's outside hip; reaching him within
// 1.2 m before 1.1 s (kChipWindow) he knocks him off his rush - a shove back upfield (about 1500 N) for 6 ticks -
// then releases into his route. A blitzer declaring first: he blocks him instead (the scan comes
// first: half_slide_pickups, until his release).
void PassPlay::chip_inputs(std::vector<BodyInput>& frame)
{
    if (chip_side_ == 0 || chip_de_ < 0) return;
    const int tick = static_cast<int>(w_.tick());
    const BodyId de = dl_[std::size_t(chip_de_)];
    const Scalar s = static_cast<Scalar>(chip_side_);
    if (tick < chip_force_until_) w_.apply_force(de, kChipShove(s));
    if (chip_done_ || back_blocking_ || phase_ != PlayPhase::Dropback) return;
    const Scalar t = w_.time();
    if (t >= kChipWindow) {
        chip_done_ = true;
        return;
    }
    const Body& rb = w_.body(receivers_[4]);
    const Body& d = w_.body(de);
    if (t >= Scalar(0.1) && length(d.pos - rb.pos) < Scalar(1.2) && !d.is_down()) {
        chip_done_ = true;
        report_.chipped = true;
        chip_force_until_ = tick + 6;
        back_release_ = t; // out now, into his route from here
        return;
    }
    Vec2 hip = d.pos + Vec2{-yards(0.5), s * yards(0.6)};
    // Round the tackle, not through him: still inside him, he aims a yard outside his set first.
    const Body& tk = w_.body(ol_[chip_side_ > 0 ? 0 : 4]);
    if (rb.pos.y * s < tk.pos.y * s + Scalar(0.6) && rb.pos.x < tk.pos.x - Scalar(0.4)) hip = Vec2{min(tk.pos.x - Scalar(0.9), hip.x), tk.pos.y + s * Scalar(1.1)};
    const Input in = Input::from_stick(steer_to(rb.pos, hip, Scalar(0.3)), kButtonSprint);
    bool found = false;
    for (BodyInput& bi : frame)
        if (bi.id == receivers_[4]) {
            bi.input = in;
            found = true;
        }
    if (!found) frame.push_back({receivers_[4], in});
}

// A full slide's second free lineman (the first helps as the half slide's guard does): with nobody in
// his gap he sits on the inside shoulder of the nearest rusher to him (13 4.3: "looking for work").
void PassPlay::extra_free_inputs(std::vector<BodyInput>& frame)
{
    const int f = free_ol_[1];
    if (f < 0) return;
    const BodyId me = ol_[std::size_t(f)];
    for (const Pickup& pk : pickups_)
        if (pk.pair->blocker() == me) {
            frame.push_back({me, pk.pair->blocker_input(w_.body(qb_).pos)});
            return;
        }
    const Body& mb = w_.body(me);
    const Vec2 qb = w_.body(qb_).pos;
    Scalar best = 1e9;
    Vec2 threat = mb.pos + Vec2{yards(1), 0};
    for (BodyId d : dl_) {
        const Body& b = w_.body(d);
        if (b.is_down()) continue;
        const Scalar dd = length(b.pos - mb.pos);
        if (dd < best) {
            best = dd;
            threat = b.pos;
        }
    }
    const Vec2 to_t = threat - qb;
    const Vec2 spot = qb + normalized_or(to_t, {1, 0}) * max(yards(1.5), length(to_t) - Scalar(1.1));
    frame.push_back({me, Input::from_stick(steer_to(mb.pos, spot, Scalar(0.5)))});
}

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
    const int back_lag = back_ids_ ? std::max(1, reaction_lag(setup_.receivers[4].anticipation) / 2) : reaction_lag(setup_.receivers[4].anticipation); // #184 item 56
    for (int i : order) {
        if (roles_[std::size_t(i)].job != Job::Blitz || picked_up_by(i) >= 0) continue;
        const Body& d = w_.body(defenders_[std::size_t(i)]);
        if (d.is_down()) continue;
        const Vec2 hat = seen(defenders_[std::size_t(i)], pickup_lag(setup_.line[std::size_t(helper_ol_)])); // (#92: the helper's read)
        const Scalar hys = hat.y * s;
        const Vec2 at = seen(defenders_[std::size_t(i)], 4);
        const Scalar ys = at.y * s; // (the back's read, below)
        if (!helper_busy && hys > -yards(0.5) && hys < yards(3.5) && hat.x < yards(3) && tick >= helper_sees_) {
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
        if (!back_blocking_ && screen_rcv_ != 4 && t >= Scalar(0.15) && t < back_release_ && ys <= yards(0.5) && (seen_back.x < yards(1.5) || charging) &&
            !kept_in_edge(seen_back)) {
            pick_up(receivers_[4], i, true);
            continue;
        }
        if (at.x < yards(1)) report_.unblocked = true;
    }
}

// Double teams (Rob 2026-11-20): a spare blocker - the free guard or centre (and a full slide's
// second free man) with no man of his own, a tight end or fullback kept in with nobody coming by
// 0.6 s - doesn't stand and watch. Unless a blitzer nobody has is within 6 yd of him (then he stays
// ready for him), each tick he takes the most dangerous rusher near him (within 1.8 yd for a
// lineman - he doesn't leave his post - 2.5 for a kept-in man; closest to the QB, inside 7 yd of
// him, not already doubled) and sets on the QB's side of him. Within 1.3 m, with his teammate's
// hands on the rusher, it's a double team: that hand fight gets the second pair of hands (RushPair:
// +0.25 to the counter, the blocker's drive x 1.1 + 0.25 x the helper's strength, base x 1.25, the
// rusher's drive x 0.85). (T: a push on the rusher instead did nothing; letting the spare take over
// a rusher who'd beaten his man - a fresh hand fight - added sacks: Cover 1 4.6% -> 8.5%.)
void PassPlay::help_inputs(std::vector<BodyInput>& frame)
{
    const Vec2 qb = w_.body(qb_).pos;
    helping_.fill(-1);
    for (auto& p : pairs_) p->set_pass_help(false);
    for (Pickup& pk : pickups_) pk.pair->set_pass_help(false);
    auto busy = [&](BodyId b) {
        for (const Pickup& pk : pickups_)
            if (pk.pair->blocker() == b) return true;
        for (std::size_t k = 0; k < pairs_.size() && k < 4; ++k)
            if (!pairs_[k]->inactive() && pairs_[k]->blocker() == b && w_.link_between(b, dl_[k]) != kNoLink) return true;
        return false;
    };
    struct Spare {
        BodyId id;
        const LinemanRatings* r;
        int ol;  // lineman index, -1 a kept-in receiver
        int rcv; // receiver index, -1 a lineman
    };
    std::vector<Spare> spares;
    for (int f : {helper_ol_, free_ol_[1]}) {
        if (f < 0) continue;
        bool dup = false;
        for (const Spare& sp : spares) dup = dup || sp.ol == f;
        if (dup) continue;
        bool paired = false; // still has a man of his own on the line
        for (std::size_t k = 0; k < 4 && k < pairs_.size(); ++k)
            paired = paired || (!pairs_[k]->inactive() && pair_ol_[k] == f && !dropping(static_cast<int>(k)));
        if (paired) continue;
        spares.push_back({ol_[std::size_t(f)], &setup_.line[std::size_t(f)], f, -1});
    }
    for (int i = 0; i < 4; ++i)
        if (stay_in_[std::size_t(i)] && stay_pick_[std::size_t(i)] < 0 && w_.time() >= Scalar(0.6))
            spares.push_back({receivers_[std::size_t(i)], i == fb_ ? &setup_.fb_block : &setup_.te_block, -1, i});
    for (const Spare& sp : spares) {
        if (busy(sp.id)) continue;
        const Body& me = w_.body(sp.id);
        if (me.is_down()) continue;
        // A blitzer nobody has, coming within 6 yd of him: he stays ready for him (his pickup rules).
        bool threat = false;
        for (int i = 0; i < 7; ++i) {
            if (roles_[std::size_t(i)].job != Job::Blitz || picked_up_by(i) >= 0) continue;
            const Body& db = w_.body(defenders_[std::size_t(i)]);
            if (!db.is_down() && length(db.pos - me.pos) < yards(6)) threat = true;
        }
        if (threat) continue;
        const Scalar reach = sp.ol >= 0 ? yards(1.8) : yards(2.5); // a lineman doesn't leave his post
        // The rushers: the line (not a dropper) and the blitzers.
        int best = -1;
        Scalar best_d = 1e9;
        for (int r = 0; r < 11; ++r) {
            if (r < 4 && (dropping(r) || r >= static_cast<int>(dl_.size()))) continue;
            if (r >= 4 && roles_[std::size_t(r - 4)].job != Job::Blitz) continue;
            if (helping_[std::size_t(r)] >= 0) continue;
            const BodyId rid = r < 4 ? dl_[std::size_t(r)] : defenders_[std::size_t(r - 4)];
            const Body& rb = w_.body(rid);
            if (rb.is_down() || length(rb.pos - me.pos) > reach || length(rb.pos - qb) > yards(7)) continue;
            const Scalar dq = length(rb.pos - qb);
            if (dq < best_d) {
                best_d = dq;
                best = r;
            }
        }
        if (best < 0) continue;
        helping_[std::size_t(best)] = sp.ol >= 0 ? sp.ol : 5 + sp.rcv;
        const BodyId rid = best < 4 ? dl_[std::size_t(best)] : defenders_[std::size_t(best - 4)];
        const Body& rb = w_.body(rid);
        const Scalar gap = length(rb.pos - me.pos);
        if (held_by_blocker(rid) && gap < Scalar(1.3)) {
            // The double: his teammate's hand fight gets a second pair of hands (RushPair's pass help).
            const Scalar st = clamp(static_cast<Scalar>(sp.r->strength) / 100, 0, 1);
            for (std::size_t k = 0; k < 4 && k < pairs_.size(); ++k)
                if (dl_[k] == rid && w_.link_between(pairs_[k]->blocker(), rid) != kNoLink) pairs_[k]->set_pass_help(true, st);
            for (Pickup& pk : pickups_)
                if (pk.pair->rusher() == rid && w_.link_between(pk.pair->blocker(), rid) != kNoLink) pk.pair->set_pass_help(true, st);
            report_.doubles += w_.step_ticks();
        }
        // Set on the QB's side of him.
        const Vec2 spot = rb.pos + normalized_or(qb - rb.pos, {-1, 0}) * Scalar(0.9);
        const Input in = Input::from_stick(steer_to(me.pos, spot, Scalar(0.4)));
        bool found = false;
        for (BodyInput& bi : frame)
            if (bi.id == sp.id) {
                bi.input = in;
                found = true;
            }
        if (!found) frame.push_back({sp.id, in});
    }
}

} // namespace fsim

