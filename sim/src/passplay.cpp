#include "footballsim/passplay.h"

#include <algorithm>
#include <cmath>

#include "footballsim/hash.h"
#include "footballsim/physics.h"
#include "footballsim/tackledrill.h"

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

constexpr Scalar kSideline = Scalar(24.38); // half of 53 1/3 yards
constexpr Scalar kReach = Scalar(1.15);     // horizontal catch radius: arms, a lean, a dive
constexpr Scalar kMaxCatchHeight = Scalar(2.6);
constexpr Scalar kMinCatchHeight = Scalar(0.2);

bool settles(Route r) { return r == Route::Curl || r == Route::Hitch; }

// Route shape in yards: (downfield, outward), outward = toward the receiver's own sideline.
std::vector<Vec2> route_shape(Route r)
{
    switch (r) {
    case Route::Go: return {{40, 0}};
    case Route::Slant: return {{2, 0}, {10, -8}, {22, -20}};
    case Route::Out: return {{10, 0}, {10, 8}, {10, 25}};
    case Route::Dig: return {{12, 0}, {12, -14}, {12, -30}};
    case Route::Post: return {{12, 0}, {32, -12}};
    case Route::Corner: return {{12, 0}, {28, 10}};
    case Route::Curl: return {{12, 0}, {10, -1.5}};
    case Route::Hitch: return {{6, 0}, {5, 0}};
    case Route::Flat: return {{1, 4}, {3, 12}, {4, 25}};
    case Route::Seam: return {{40, -1.5}};
    case Route::Drag: return {{2, -1}, {4, -20}, {5, -35}};
    }
    return {{10, 0}};
}

// Pre-snap spots in yards (x = off the line, negative = backfield; y = left of centre).
const Vec2 kReceiverSpots[5] = {{-0.5, 19}, {-1, 9}, {-1, -9}, {-0.5, -19}, {-5, -1.5}};

} // namespace

// ---------------------------------------------------------------------------------------------
BodyParams skill_params(const SkillRatings& r)
{
    BodyParams p;
    p.mass = r.weight;
    p.radius = Scalar(0.33);
    p.sprint_speed = Scalar(7.8) + 2 * unit(r.speed);
    p.max_speed = p.sprint_speed - Scalar(1.5);
    p.max_drive_force = r.weight * (Scalar(6.5) + 3 * unit(r.speed));
    p.traction = Scalar(1.1);
    p.turn_rate = 10 + 6 * unit(r.route_running);
    return p;
}

BodyParams qb_params(const QbRatings& r)
{
    BodyParams p;
    p.mass = r.weight;
    p.radius = Scalar(0.35);
    p.sprint_speed = Scalar(7.8);
    p.max_speed = Scalar(5.5);
    p.max_drive_force = 650;
    p.traction = Scalar(1.1);
    return p;
}

const char* to_string(Route r)
{
    static const char* names[] = {"go", "slant", "out", "dig", "post", "corner", "curl", "hitch", "flat", "seam", "drag"};
    return names[static_cast<int>(r)];
}

const char* to_string(Coverage c)
{
    switch (c) {
    case Coverage::Cover1: return "cover 1 (man)";
    case Coverage::Cover2: return "cover 2 (zone)";
    case Coverage::Cover3: return "cover 3 (zone)";
    }
    return "?";
}

const char* to_string(PassOutcome o)
{
    switch (o) {
    case PassOutcome::InProgress: return "in progress";
    case PassOutcome::Complete: return "complete";
    case PassOutcome::Incomplete: return "incomplete";
    case PassOutcome::Interception: return "interception";
    case PassOutcome::Sack: return "coverage sack";
    }
    return "?";
}

const std::vector<PassConcept>& playbook()
{
    using R = Route;
    static const std::vector<PassConcept> book = {
        {"Four verticals", {R::Go, R::Seam, R::Seam, R::Go, R::Flat}, {1, 2, 0, 3, 4}},
        {"Slant-flat", {R::Slant, R::Flat, R::Flat, R::Slant, R::Hitch}, {0, 3, 1, 2, 4}},
        {"Smash", {R::Hitch, R::Corner, R::Corner, R::Hitch, R::Flat}, {1, 2, 0, 3, 4}},
        {"Dagger", {R::Dig, R::Seam, R::Drag, R::Curl, R::Flat}, {0, 1, 3, 2, 4}},
        {"Curl-flat", {R::Curl, R::Flat, R::Flat, R::Curl, R::Drag}, {0, 3, 1, 2, 4}},
        {"Mesh", {R::Post, R::Drag, R::Drag, R::Corner, R::Flat}, {1, 2, 3, 0, 4}},
    };
    return book;
}

// ---------------------------------------------------------------------------------------------
PassPlay::PassPlay(const PassSetup& setup) : setup_(setup), w_(setup.seed)
{
    const PassConcept& c = pass_concept();
    qb_ = w_.add_body(Side::Offense, qb_params(setup.qb), {-yards(5), 0}, {1, 0});
    for (int i = 0; i < 5; ++i) {
        const Vec2 spot = kReceiverSpots[i] * kMetresPerYard;
        receivers_[std::size_t(i)] = w_.add_body(Side::Offense, skill_params(setup.receivers[std::size_t(i)]), spot, {1, 0});
        // Route waypoints in field metres.
        const Scalar outward = spot.y >= 0 ? 1 : -1;
        auto& path = paths_[std::size_t(i)];
        for (Vec2 p : route_shape(c.routes[i])) path.push_back(spot + Vec2{p.x, p.y * outward} * kMetresPerYard);
        for (Vec2& p : path) p.y = clamp(p.y, -kSideline + 1, kSideline - 1);
    }

    // Defence: two corners, two nickels, a linebacker, two safeties. Spots and jobs by coverage.
    const Coverage cov = setup.coverage;
    Vec2 spots[7] = {{6, 19}, {6, -19}, {5, 9}, {5, -9}, {5, 0}, {13, 5}, {13, -5}};
    auto zone = [](Scalar x, Scalar y, Scalar y0, Scalar y1, bool deep) {
        return Zone{Vec2{x, y} * kMetresPerYard, y0 * kMetresPerYard, y1 * kMetresPerYard, deep};
    };
    man_.fill(-1);
    if (cov == Coverage::Cover1) {
        man_ = {0, 3, 1, 2, 4, -1, -1};
        spots[5] = {14, 0};
        spots[6] = {8, -2};
        zones_[5] = zone(18, 0, -27, 27, true);  // free safety, deep middle
        zones_[6] = zone(9, 0, -8, 8, false);    // robber
    } else if (cov == Coverage::Cover3) {
        spots[6] = {9, -6};
        zones_[0] = zone(18, 17, 9, 27, true);
        zones_[1] = zone(18, -17, -27, -9, true);
        zones_[5] = zone(20, 0, -9, 9, true);
        zones_[2] = zone(8, 16, 8, 27, false);
        zones_[3] = zone(8, -16, -27, -8, false);
        zones_[4] = zone(9, 5, 0, 10, false);
        zones_[6] = zone(9, -5, -10, 0, false);
    } else {
        spots[5] = {13, 9};
        spots[6] = {13, -9};
        zones_[5] = zone(18, 10, 0, 27, true);
        zones_[6] = zone(18, -10, -27, 0, true);
        zones_[0] = zone(5, 18, 10, 27, false);
        zones_[1] = zone(5, -18, -27, -10, false);
        zones_[2] = zone(9, 8, 2, 14, false);
        zones_[3] = zone(9, -8, -14, -2, false);
        zones_[4] = zone(12, 0, -6, 6, false);
    }
    for (int i = 0; i < 7; ++i) {
        defenders_[std::size_t(i)] =
            w_.add_body(Side::Defense, skill_params(setup.defenders[std::size_t(i)]), spots[i] * kMetresPerYard, {-1, 0});
    }

    trail_.resize(w_.bodies().size());
    for (const Body& b : w_.bodies()) trail_[b.id].fill(b.pos);

    ball_.state = BallState::Held;
    ball_.holder = qb_;
    ball_.pos = {w_.body(qb_).pos, Scalar(1.2)};
}

const PassConcept& PassPlay::pass_concept() const
{
    const auto& book = playbook();
    return book[static_cast<std::size_t>(setup_.play) % book.size()];
}

BodyId PassPlay::human_body() const { return phase_ == PlayPhase::AfterCatch ? carrier_ : qb_; }

PassReport PassPlay::run()
{
    while (!over()) step(nullptr);
    return report_;
}

Scalar PassPlay::normal()
{
    Scalar s = 0;
    for (int i = 0; i < 4; ++i) s += rng01();
    return (s - 2) * Scalar(1.7320508);
}

Vec2 PassPlay::seen(BodyId id, int lag) const
{
    const int n = static_cast<int>(trail_[id].size());
    return trail_[id][static_cast<std::size_t>(((trail_pos_ - 1 - lag) % n + n) % n)];
}

int PassPlay::defender_lag(int i) const
{
    return 3 + static_cast<int>(std::lround(10 * (1 - unit(setup_.defenders[std::size_t(i)].awareness))));
}

// Nearest defender to where the receiver is heading over the next moment.
Scalar PassPlay::separation_of(int i) const
{
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const Vec2 soon = r.pos + r.vel * Scalar(0.3);
    Scalar best = 1e9;
    for (BodyId d : defenders_) best = min(best, length(w_.body(d).pos - soon));
    return best;
}

// Where receiver i will be after t seconds if he keeps running his route.
Vec2 PassPlay::predict_route(int i, Scalar t) const
{
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const auto& path = paths_[std::size_t(i)];
    Scalar budget = max(length(r.vel), Scalar(0.85) * r.params.sprint_speed) * t;
    Vec2 at = r.pos;
    for (std::size_t k = static_cast<std::size_t>(waypoint_[std::size_t(i)]); k < path.size(); ++k) {
        const Scalar seg = length(path[k] - at);
        if (seg >= budget) return at + normalized_or(path[k] - at, {1, 0}) * budget;
        budget -= seg;
        at = path[k];
    }
    return at; // settled at the end of the route
}

// ---------------------------------------------------------------------------------------------
void PassPlay::step(const Input* human)
{
    if (over()) return;
    std::vector<BodyInput> frame;

    // Quarterback.
    Input qb_in;
    if (phase_ == PlayPhase::Dropback) {
        if (human) {
            qb_in = Input::from_stick(human->move(), human->buttons & kButtonSprint);
            const std::uint16_t pressed = static_cast<std::uint16_t>(human->buttons & ~prev_buttons_);
            prev_buttons_ = human->buttons;
            for (int i = 0; i < 5; ++i) {
                if (pressed & kReceiverButtons[i]) {
                    const ThrowType type = human->held(kButtonSprint) ? ThrowType::Lob
                        : human->held(kButtonSixth)                        ? ThrowType::Touch
                                                                           : ThrowType::Bullet;
                    throw_to(i, type);
                    break;
                }
            }
        } else {
            qb_in = qb_ai();
        }
    }
    frame.push_back({qb_, qb_in});

    for (int i = 0; i < 5; ++i) {
        const BodyId id = receivers_[std::size_t(i)];
        Input in;
        if (id == carrier_ && contact_) {
            const std::vector<BodyId> defs(defenders_.begin(), defenders_.end());
            in = contact_->carrier_input(human, open_field_run(w_, carrier_, defs, contact_.get()));
        } else {
            in = receiver_ai(i);
        }
        frame.push_back({id, in});
    }
    if (contact_) contact_->tackler_inputs(frame);
    else for (int i = 0; i < 7; ++i) frame.push_back({defenders_[std::size_t(i)], defender_ai(i)});

    w_.step(frame);
    if (contact_) contact_->after_step();
    if (phase_ == PlayPhase::BallInAir) {
        step_ball(ball_);
        resolve_ball();
    }
    after_step();
}

Input PassPlay::qb_ai()
{
    const Body& q = w_.body(qb_);
    const Scalar t = w_.time();
    const Vec2 drop{-yards(7), 0};
    const Input move = Input::from_stick(steer_to(q.pos, drop, 1.0));
    if (t < Scalar(0.9)) return move;

    const Scalar d = unit(setup_.qb.decisions);
    const PassConcept& c = pass_concept();
    auto ready = [&](int i) { return route_ready(i); };

    // Windows look smaller as the play goes on; poor decision-makers misjudge them.
    const Scalar open_needed = clamp(Scalar(2.2) - Scalar(0.25) * (t - Scalar(0.9)), Scalar(1.2), Scalar(2.2))
        - Scalar(0.6) * (1 - d);
    const int look = c.progression[read_index_ % 5];
    if (ready(look) && separation_of(look) >= open_needed) {
        throw_to(look, ThrowType::Bullet);
        return move;
    }
    const int read_len = static_cast<int>(std::lround((Scalar(0.45) - Scalar(0.25) * d) * kTicksPerSecond));
    if (++read_ticks_ >= read_len) {
        read_ticks_ = 0;
        ++read_index_;
    }

    // Clock running out: best look, or throw it away.
    if (t >= setup_.pass_clock - Scalar(0.35)) {
        int best = -1;
        Scalar best_sep = 0;
        for (int i = 0; i < 5; ++i) {
            const Scalar s = separation_of(i);
            if (ready(i) && s > best_sep) {
                best_sep = s;
                best = i;
            }
        }
        if (best >= 0 && best_sep > Scalar(1.0)) throw_to(best, ThrowType::Bullet);
        else throw_to(c.progression[0], ThrowType::Bullet, true);
    }
    return move;
}

void PassPlay::throw_to(int target, ThrowType type, bool throw_away)
{
    if (phase_ != PlayPhase::Dropback) return;
    const Body& q = w_.body(qb_);
    const Vec3 from{q.pos, kReleaseHeight};
    const Scalar arm = Scalar(16) + 10 * unit(setup_.qb.arm);

    // Under a defender in the throwing lane? Put air under it.
    if (type == ThrowType::Bullet && !throw_away) {
        const Vec2 r = w_.body(receivers_[std::size_t(target)]).pos;
        for (BodyId d : defenders_) {
            const Vec2 p = w_.body(d).pos;
            const Vec2 lane = r - q.pos;
            const Scalar along = dot(p - q.pos, lane) / max(Scalar(1e-6), length_sq(lane));
            if (along > Scalar(0.35) && along < Scalar(0.85) && abs(cross(normalized_or(lane, {1, 0}), p - q.pos)) < Scalar(1.5)) {
                type = ThrowType::Touch;
            }
        }
    }

    Vec2 aim;
    ThrowSolution sol;
    if (throw_away) {
        const Vec2 r = w_.body(receivers_[std::size_t(target)]).pos;
        aim = {yards(4), (r.y >= 0 ? 1 : -1) * (kSideline + 3)};
        sol = solve_throw(from, {aim, Scalar(1.0)}, arm, ThrowType::Bullet);
    } else {
        // Lead him: where will he be when it gets there? Iterate on the flight time.
        Scalar t = Scalar(0.8);
        for (int k = 0; k < 4; ++k) {
            aim = predict_route(target, t);
            sol = solve_throw(from, {aim, kCatchHeight}, arm, type);
            t = sol.time;
        }
        // Placement error: grows with distance, worse for poor accuracy and for air under it.
        const Scalar dist = length(aim - q.pos);
        const Scalar sigma = (Scalar(0.12) + (1 - unit(setup_.qb.accuracy))) * (Scalar(0.4) + dist / 30)
            * (type == ThrowType::Lob ? Scalar(1.2) : (type == ThrowType::Touch ? Scalar(1.1) : Scalar(1)));
        const Vec2 dir = normalized_or(aim - q.pos, {1, 0});
        aim += dir * (normal() * sigma) + perp(dir) * (normal() * sigma * Scalar(0.7));
        sol = solve_throw(from, {aim, kCatchHeight}, arm, type);
    }

    ball_.state = BallState::InFlight;
    ball_.holder = kNoBody;
    ball_.pos = from;
    ball_.vel = sol.velocity;
    Scalar arrive_t = 0;
    if (!ball_arrival(ball_, kCatchHeight, ball_target_, arrive_t)) ball_target_ = {aim, 0};
    phase_ = PlayPhase::BallInAir;
    throw_tick_ = static_cast<int>(w_.tick());
    report_.target = target;
    report_.time_to_throw = w_.time();
    report_.separation = separation_of(target);
    report_.thrown_away = throw_away;
}

Input PassPlay::receiver_ai(int i)
{
    const BodyId id = receivers_[std::size_t(i)];
    const Body& r = w_.body(id);
    const auto& path = paths_[std::size_t(i)];
    int& wp = waypoint_[std::size_t(i)];
    const Scalar rr = unit(setup_.receivers[std::size_t(i)].route_running);

    // Ball in the air near him: go get it (after a short read).
    if (phase_ == PlayPhase::BallInAir) {
        const int react = i == report_.target ? 3 : 3 + static_cast<int>(std::lround(8 * (1 - unit(setup_.receivers[std::size_t(i)].awareness))));
        const Vec2 spot{ball_target_.x, ball_target_.y};
        if (static_cast<int>(w_.tick()) - throw_tick_ >= react && length(spot - r.pos) < Scalar(8)) {
            w_.set_modifiers(id, 1, 0, 1);
            return Input::from_stick(steer_to(r.pos, spot, Scalar(0.6)), kButtonSprint);
        }
    }
    if (phase_ == PlayPhase::AfterCatch || phase_ == PlayPhase::Over) {
        w_.set_modifiers(id, 1, 0, 1);
        return Input::from_stick(r.vel * Scalar(0.05)); // ease up
    }

    while (wp < static_cast<int>(path.size()) && length(path[std::size_t(wp)] - r.pos) < Scalar(1.0)) ++wp;
    if (wp >= static_cast<int>(path.size())) {
        // Route done: settle and face the QB (curl, hitch) or keep running (extension).
        w_.set_modifiers(id, 1, 0, 1);
        return Input{};
    }
    const Vec2 to_wp = path[std::size_t(wp)] - r.pos;
    const Scalar dist = length(to_wp);
    const bool last = wp + 1 == static_cast<int>(path.size());

    // Speed allowed into the break: a gentle bend is taken at full speed, a curl or hitch
    // (turning back) needs the hips sunk first. Sharp route runners carry more speed in.
    Scalar turn_cos = 1;
    if (!last) {
        turn_cos = dot(normalized_or(to_wp, {1, 0}), normalized_or(path[std::size_t(wp) + 1] - path[std::size_t(wp)], {1, 0}));
    } else if (settles(pass_concept().routes[i])) {
        turn_cos = -1; // stop on the spot
    }
    const Scalar top = r.params.sprint_speed;
    const Scalar break_speed = top * clamp(Scalar(0.25) + Scalar(0.75) * turn_cos + Scalar(0.25) * rr, Scalar(0.1), Scalar(1));
    const Scalar decel = r.params.max_drive_force / r.params.mass * Scalar(0.8);
    const Scalar allowed = sqrt(break_speed * break_speed + 2 * decel * dist);

    // Plant and cut harder near the break.
    const bool cutting = !last && dist < Scalar(2.0);
    w_.set_modifiers(id, cutting ? 1 + Scalar(0.6) * rr : 1, 0, 1);
    const Vec2 dir = normalized_or(to_wp, {1, 0});
    return Input::from_stick(dir * min(Scalar(1), allowed / top), kButtonSprint);
}

// The QB counts a receiver as ready once he's out of his break (or deep on a vertical).
bool PassPlay::route_ready(int i) const
{
    const Body& r = w_.body(receivers_[std::size_t(i)]);
    const int wp = waypoint_[std::size_t(i)];
    const auto& path = paths_[std::size_t(i)];
    if (r.pos.x > yards(12)) return true;
    if (wp < 1) return false;
    if (wp >= static_cast<int>(path.size())) return true;
    const Scalar speed = length(r.vel);
    return speed < 2 || dot(r.vel / speed, normalized_or(path[std::size_t(wp)] - r.pos, {1, 0})) > Scalar(0.6);
}

Input PassPlay::defender_ai(int i)
{
    const BodyId id = defenders_[std::size_t(i)];
    const Body& d = w_.body(id);
    const int lag = defender_lag(i);

    if (phase_ == PlayPhase::AfterCatch) {
        // Pursue the carrier with a lead.
        const Body& c = w_.body(carrier_);
        const Scalar dist = length(c.pos - d.pos);
        const Vec2 aim = seen(carrier_, lag) + c.vel * min(Scalar(0.8), dist / 9);
        return Input::from_stick(steer_to(d.pos, aim, Scalar(0.3)), kButtonSprint);
    }
    if (phase_ == PlayPhase::Over) return Input{};

    // Break on the ball once he's seen the throw, if he can get there.
    if (phase_ == PlayPhase::BallInAir && static_cast<int>(w_.tick()) - throw_tick_ >= lag + 3) {
        const Vec2 spot{ball_target_.x, ball_target_.y};
        Vec3 at;
        Scalar left = 0;
        if (ball_arrival(ball_, kCatchHeight, at, left) && length(spot - d.pos) < d.params.sprint_speed * left + Scalar(4)) {
            return Input::from_stick(steer_to(d.pos, spot, Scalar(0.4)), kButtonSprint);
        }
    }

    Vec2 target;
    const int m = man_[std::size_t(i)];
    if (m >= 0) {
        // Man: what he saw of his man a moment ago, with a cushion that shrinks as the
        // receiver eats it up, shading inside.
        const BodyId rid = receivers_[std::size_t(m)];
        const Vec2 rp = seen(rid, lag);
        const Vec2 rv = (rp - seen(rid, lag + 4)) / (4 * kTickDt);
        const Scalar start_x = kReceiverSpots[m].x * kMetresPerYard;
        const Scalar cushion = clamp(yards(5) - Scalar(0.7) * (rp.x - start_x), Scalar(0.6), yards(5));
        const Scalar inside = rp.y >= 0 ? Scalar(-0.5) : Scalar(0.5);
        target = rp + rv * Scalar(0.25) + Vec2{cushion, inside};
    } else {
        // Zone: drop to the landmark, then sit on whoever threatens it.
        const Zone& z = zones_[std::size_t(i)];
        target = z.landmark;
        Scalar best = -1e9;
        for (int k = 0; k < 5; ++k) {
            const Vec2 rp = seen(receivers_[std::size_t(k)], lag);
            if (rp.y < z.y_min - yards(2) || rp.y > z.y_max + yards(2)) continue;
            if (z.deep) {
                if (rp.x > yards(9) && rp.x > best) {
                    best = rp.x;
                    target = {max(rp.x + yards(2), z.landmark.x - yards(4)), rp.y};
                }
            } else if (rp.x > -yards(2) && rp.x < yards(16)) {
                const Scalar score = -length(rp - z.landmark);
                if (score > best) {
                    best = score;
                    target = rp + normalized_or(w_.body(qb_).pos - rp, {-1, 0}) * Scalar(1.5);
                }
            }
        }
        target.y = clamp(target.y, z.y_min - yards(3), z.y_max + yards(3));
    }
    return Input::from_stick(steer_to(d.pos, target, Scalar(0.8)), kButtonSprint);
}

// ---------------------------------------------------------------------------------------------
// Who gets the ball? Everyone within reach gets one chance, nearest first: defenders can pick
// it or knock it away, receivers catch or drop (worse when contested and on hard throws).
void PassPlay::resolve_ball()
{
    if (ball_.pos.z <= 0) {
        end(PassOutcome::Incomplete);
        return;
    }
    if (ball_.pos.z < kMinCatchHeight || ball_.pos.z > kMaxCatchHeight) return;

    struct Chance {
        BodyId id;
        Scalar dist;
    };
    std::vector<Chance> chances;
    for (const Body& b : w_.bodies()) {
        if (b.id == qb_ || b.is_down() || tried_[b.id]) continue;
        const Scalar dh = length(Vec2{ball_.pos.x, ball_.pos.y} - b.pos);
        if (dh < kReach) chances.push_back({b.id, dh});
    }
    std::stable_sort(chances.begin(), chances.end(), [](const Chance& a, const Chance& b) { return a.dist < b.dist; });

    const Scalar ball_speed = length(ball_.vel);
    for (const Chance& ch : chances) {
        tried_[ch.id] = true;
        const Body& b = w_.body(ch.id);
        const Scalar q = 1 - ch.dist / kReach; // how well placed he is
        if (b.side == Side::Defense) {
            const auto di = static_cast<std::size_t>(std::find(defenders_.begin(), defenders_.end(), ch.id) - defenders_.begin());
            const Scalar bs = unit(setup_.defenders[di].ball_skills);
            const Scalar p_int = (Scalar(0.03) + Scalar(0.25) * bs) * q;
            const Scalar p_pbu = (Scalar(0.15) + Scalar(0.35) * bs) * q;
            const Scalar roll = rng01();
            if (roll < p_int) {
                end(PassOutcome::Interception);
                return;
            }
            if (roll < p_int + p_pbu) {
                report_.broken_up = true;
                end(PassOutcome::Incomplete);
                return;
            }
        } else {
            const auto ri = static_cast<std::size_t>(std::find(receivers_.begin(), receivers_.end(), ch.id) - receivers_.begin());
            Scalar best_bs = -1;
            for (std::size_t k = 0; k < 7; ++k) {
                const Body& d = w_.body(defenders_[k]);
                if (!d.is_down() && length(d.pos - b.pos) < Scalar(1.3)) best_bs = max(best_bs, unit(setup_.defenders[k].ball_skills));
            }
            const bool contested = best_bs >= 0;
            report_.contested = report_.contested || contested;
            const Scalar p = Scalar(0.86) + Scalar(0.12) * unit(setup_.receivers[ri].hands)
                - (contested ? Scalar(0.1) + Scalar(0.2) * best_bs : Scalar(0))
                - (ball_speed > 21 ? Scalar(0.03) : Scalar(0)) - Scalar(0.15) * (1 - q) * (1 - q);
            if (rng01() < p) {
                carrier_ = ch.id;
                ball_.state = BallState::Held;
                ball_.holder = ch.id;
                report_.air_yards = b.pos.x / kMetresPerYard;
                phase_ = PlayPhase::AfterCatch;
                const SkillRatings& rr = setup_.receivers[ri];
                std::vector<std::pair<BodyId, TacklerRatings>> tacklers;
                for (std::size_t k = 0; k < 7; ++k) {
                    const SkillRatings& dr = setup_.defenders[k];
                    tacklers.emplace_back(defenders_[k], TacklerRatings{dr.tackling, dr.awareness, dr.hit_power});
                }
                contact_ = std::make_unique<ContactSystem>(w_, carrier_, CarrierRatings{rr.elusiveness, rr.break_tackle, rr.ball_security},
                                                           tacklers, yards(setup_.yards_to_goal));
                return;
            }
            if (contested) report_.broken_up = true;
            else report_.dropped = true;
            end(PassOutcome::Incomplete);
            return;
        }
    }
}

void PassPlay::after_step()
{
    for (const Body& b : w_.bodies()) trail_[b.id][static_cast<std::size_t>(trail_pos_)] = b.pos;
    trail_pos_ = (trail_pos_ + 1) % 32;

    if (phase_ == PlayPhase::Dropback) {
        ball_.pos = {w_.body(qb_).pos, Scalar(1.2)};
        if (w_.time() >= setup_.pass_clock) end(PassOutcome::Sack);
        return;
    }
    if (phase_ != PlayPhase::AfterCatch) return;

    const Body& c = w_.body(carrier_);
    ball_.pos = {c.pos, Scalar(1.1)};
    if (c.pos.x >= yards(setup_.yards_to_goal)) {
        report_.touchdown = true;
        end(PassOutcome::Complete);
        return;
    }
    if (abs(c.pos.y) > kSideline) {
        end(PassOutcome::Complete);
        return;
    }
    if (contact_ && contact_->over()) {
        report_.fumbled = contact_->stats().fumbled;
        report_.defense_recovered = contact_->stats().defense_recovered;
        end(PassOutcome::Complete); // tackled (or fumbled)
        return;
    }
    if (w_.time() > 15) end(PassOutcome::Complete);
}

void PassPlay::end(PassOutcome o)
{
    report_.outcome = o;
    report_.end_time = w_.time();
    if (o == PassOutcome::Complete) report_.yards = min(w_.body(carrier_).pos.x / kMetresPerYard, setup_.yards_to_goal);
    if (contact_) report_.tackling = contact_->stats();
    if (o == PassOutcome::Sack) report_.yards = w_.body(qb_).pos.x / kMetresPerYard;
    if (o != PassOutcome::Complete) ball_.state = BallState::Dead;
    phase_ = PlayPhase::Over;
}

std::uint64_t PassPlay::hash() const
{
    Hasher h;
    h.add_u64(w_.state_hash());
    h.add_u8(static_cast<std::uint8_t>(ball_.state));
    h.add_u16(ball_.holder);
    h.add(ball_.pos);
    h.add(ball_.vel);
    h.add(ball_target_);
    h.add_u8(static_cast<std::uint8_t>(phase_));
    h.add_u16(carrier_);
    h.add_u32(static_cast<std::uint32_t>(throw_tick_ + 1));
    h.add_u32(static_cast<std::uint32_t>(read_index_));
    h.add_u32(static_cast<std::uint32_t>(read_ticks_));
    h.add_u16(prev_buttons_);
    for (int wp : waypoint_) h.add_u32(static_cast<std::uint32_t>(wp));
    for (bool t : tried_) h.add_u8(t ? 1 : 0);
    for (const auto& tr : trail_) {
        for (Vec2 p : tr) h.add(p);
    }
    h.add_u32(static_cast<std::uint32_t>(trail_pos_));
    h.add_u8(static_cast<std::uint8_t>(report_.outcome));
    h.add(report_.yards);
    if (contact_) contact_->hash_into(h);
    return h.value();
}

} // namespace fsim
