#include "scenarios.h"

#include <algorithm>
#include <cstdio>

#include "footballsim/drill.h"
#include "footballsim/physics.h"

namespace dv {

using namespace fsim;

namespace {

// Stick toward a point, easing off as it arrives.
Vec2 steer_to(Vec2 from, Vec2 to, Scalar slow_radius = 1.5)
{
    const Vec2 d = to - from;
    const Scalar dist = length(d);
    if (dist < Scalar(0.05)) return {};
    return d / dist * min(Scalar(1), dist / slow_radius);
}

BodyParams lineman(Scalar mass, Scalar force)
{
    BodyParams p;
    p.mass = mass;
    p.radius = 0.4;
    p.max_drive_force = force;
    p.traction = 0.9;
    p.max_speed = 5.5;
    p.sprint_speed = 6.5;
    return p;
}

BodyParams skill(Scalar mass, Scalar speed)
{
    BodyParams p;
    p.mass = mass;
    p.max_speed = speed - 1.2;
    p.sprint_speed = speed;
    p.max_drive_force = 700;
    return p;
}

// ---------------------------------------------------------------------------------------------
class OpenField final : public Scenario {
public:
    const char* name() const override { return "Open field"; }
    const char* blurb() const override
    {
        return "Carry it past three pursuers. Players on the ground are obstacles.";
    }

    void reset(std::uint64_t seed) override
    {
        w_ = World(seed);
        runner_ = w_.add_body(Side::Offense, skill(95, 9.2), {0, 0});
        const Vec2 starts[3] = {{18, -9}, {22, 0}, {18, 9}};
        for (int i = 0; i < 3; ++i) pursuers_[i] = w_.add_body(Side::Defense, skill(105, 8.8), starts[i], {-1, 0});
        BodyParams down = skill(100, 8);
        down.get_up_time = 1e6; // stays down: a pile to run around
        for (Vec2 at : {Vec2{7, 1.5}, Vec2{8, -1.5}, Vec2{12, 4}}) w_.knock_down(w_.add_body(Side::Defense, down, at));
    }

    const World& world() const override { return w_; }
    BodyId default_player() const override { return runner_; }

    void step(BodyId human, const Input& in) override
    {
        std::vector<BodyInput> f{{human, in}};
        const Body& r = w_.body(runner_);
        if (human != runner_) f.push_back({runner_, Input::from_stick({1, 0}, kButtonSprint)});
        for (BodyId p : pursuers_) {
            if (p == human) continue;
            const Body& me = w_.body(p);
            const Scalar dist = length(r.pos - me.pos);
            const Vec2 aim = r.pos + r.vel * clamp(dist / 9, 0, Scalar(1.2)); // lead the runner
            f.push_back({p, Input::from_stick(steer_to(me.pos, aim, 0.5), kButtonSprint)});
        }
        w_.step(f);
    }

private:
    World w_{0};
    BodyId runner_ = 0;
    BodyId pursuers_[3] = {};
};

// ---------------------------------------------------------------------------------------------
// One rusher vs one blocker, hands lock automatically when they meet. A taste of M4.
class HandFight final : public Scenario {
public:
    const char* name() const override { return "Hand fight"; }
    const char* blurb() const override
    {
        return "You rush, the blocker anchors between you and the QB spot. Hands lock on contact.";
    }

    void reset(std::uint64_t seed) override
    {
        w_ = World(seed);
        reengage_ticks_ = 0;
        blocker_ = w_.add_body(Side::Offense, lineman(140, 950), {-yards(1), 0});
        rusher_ = w_.add_body(Side::Defense, lineman(125, 1000), {yards(1), 0}, {-1, 0});
    }

    const World& world() const override { return w_; }
    BodyId default_player() const override { return rusher_; }
    std::vector<Vec2> markers() const override { return {qb_}; }

    void step(BodyId human, const Input& in) override
    {
        const Body& r = w_.body(rusher_);
        const Body& b = w_.body(blocker_);
        std::vector<BodyInput> f{{human, in}};
        if (human != blocker_) {
            // Stay on the line from the QB to the rusher, an arm's length in front of the rusher.
            const Vec2 to_rusher = r.pos - qb_;
            const Vec2 spot = qb_ + normalized_or(to_rusher, {1, 0}) * max(Scalar(0), length(to_rusher) - Scalar(0.95));
            f.push_back({blocker_, Input::from_stick(steer_to(b.pos, spot, 0.6))});
        }
        if (human != rusher_) f.push_back({rusher_, Input::from_stick(steer_to(r.pos, qb_, 0.3), kButtonSprint)});
        w_.step(f);

        for (const Event& e : w_.events()) {
            if (e.type == EventType::LinkBroken) reengage_ticks_ = kTicksPerSecond;
        }
        if (reengage_ticks_ > 0) --reengage_ticks_;
        if (w_.links().empty() && reengage_ticks_ == 0 && !r.is_down() && !b.is_down()
            && length(r.pos - b.pos) < Scalar(1.0)) {
            w_.add_link(blocker_, rusher_);
        }
    }

    std::vector<std::string> status() const override
    {
        const Scalar d = length(w_.body(rusher_).pos - qb_);
        std::vector<std::string> s;
        s.push_back(w_.links().empty() ? (reengage_ticks_ > 0 ? "Hands broken - free!" : "Not engaged")
                                       : "Engaged (hands locked)");
        if (d < 0.8) s.push_back("SACK");
        else if (d < yards(1.5)) s.push_back("PRESSURE");
        return s;
    }

    std::uint64_t hash() const override { return w_.state_hash() ^ static_cast<std::uint64_t>(reengage_ticks_); }

private:
    World w_{0};
    BodyId blocker_ = 0;
    BodyId rusher_ = 0;
    Vec2 qb_{-yards(7), 0};
    int reengage_ticks_ = 0;
};

// ---------------------------------------------------------------------------------------------
// The M2 showcase: four lanes at once. You drive the runner in the bottom lane.
class FourLanes final : public Scenario {
public:
    const char* name() const override { return "Four lanes"; }
    const char* blurb() const override
    {
        return "Stalemate, power rush, head-on hit, and a pile. You drive the bottom-lane runner.";
    }

    void reset(std::uint64_t seed) override
    {
        w_ = World(seed);
        const BodyParams ol = lineman(140, 900);
        BodyParams dl = lineman(130, 900);
        BodyParams bull = lineman(130, 1500);
        bull.pad_level = 0.2;
        bull.traction = 1.1;
        bull.max_speed = 1.5;
        const BodyParams back = skill(100, 9);
        BodyParams pile = back;
        pile.get_up_time = 3;

        ids_[0] = w_.add_body(Side::Offense, ol, {0, 12});
        ids_[1] = w_.add_body(Side::Defense, dl, {0.9, 12}, {-1, 0});
        w_.add_link(ids_[0], ids_[1]);
        ids_[2] = w_.add_body(Side::Offense, ol, {0, 4});
        ids_[3] = w_.add_body(Side::Defense, bull, {0.9, 4}, {-1, 0});
        w_.add_link(ids_[2], ids_[3]);
        ids_[4] = w_.add_body(Side::Offense, back, {-14, -4});
        ids_[5] = w_.add_body(Side::Defense, back, {16, -4}, {-1, 0});
        ids_[6] = w_.add_body(Side::Offense, back, {-7, -11.5});
        ids_[7] = w_.add_body(Side::Defense, pile, {0, -12});
        w_.knock_down(ids_[7]);
    }

    const World& world() const override { return w_; }
    BodyId default_player() const override { return ids_[6]; }

    void step(BodyId human, const Input& in) override
    {
        const Input scripted[8] = {
            Input::from_stick({1, 0}), Input::from_stick({-1, 0}),
            Input::from_stick({1, 0}), Input::from_stick({-1, 0}),
            Input::from_stick({1, 0}, kButtonSprint), Input::from_stick({-1, 0}, kButtonSprint),
            Input::from_stick({1, 0}), Input{},
        };
        std::vector<BodyInput> f;
        for (int i = 0; i < 8; ++i) f.push_back({ids_[i], ids_[i] == human ? in : scripted[i]});
        w_.step(f);
    }

private:
    World w_{0};
    BodyId ids_[8] = {};
};

// ---------------------------------------------------------------------------------------------
// M4: the 1v1 pass-rush drill. You're the edge rusher (or watch AI vs AI). Reps run back to
// back; each new rep's seed follows from the scenario seed, so replays stay exact.
class PassRush final : public Scenario {
public:
    PassRush(const char* name, int blocker_rating, bool watch) : name_(name), blocker_rating_(blocker_rating), watch_(watch) {}

    const char* name() const override { return name_; }
    const char* blurb() const override
    {
        return watch_ ? "AI rusher vs AI blocker, rep after rep. Watch the moves and counters."
                      : "A bull/long arm(+RT)  B swim (stick inside = inside)  X spin. Beat him to the QB.";
    }

    void reset(std::uint64_t seed) override
    {
        seed_ = seed;
        rep_ = 0;
        wins_ = losses_ = 0;
        new_rep();
    }

    const World& world() const override { return drill_->world(); }
    BodyId default_player() const override { return drill_->rusher(); }
    std::vector<Vec2> markers() const override { return {drill_->qb()}; }

    void step(BodyId human, const Input& in) override
    {
        if (drill_->over()) {
            if (++pause_ticks_ >= kTicksPerSecond * 3 / 2) {
                ++rep_;
                new_rep();
            }
            return;
        }
        const bool human_rushes = !watch_ && human == drill_->rusher();
        drill_->step(human_rushes ? &in : nullptr);
        if (drill_->over()) {
            (rusher_won(drill_->report().outcome) ? wins_ : losses_)++;
            pause_ticks_ = 0;
        }
    }

    std::vector<std::string> status() const override
    {
        std::vector<std::string> s;
        const DrillReport& r = drill_->report();
        char buf[160];
        std::snprintf(buf, sizeof buf, "Rep %d   rusher %d - %d blocker   (blocker rated %d)", rep_ + 1, wins_, losses_,
                      blocker_rating_);
        s.emplace_back(buf);
        if (drill_->over()) {
            std::snprintf(buf, sizeof buf, "%s: %s%s%s", rusher_won(r.outcome) ? "RUSHER WINS" : "BLOCKER WINS",
                          to_string(r.outcome), r.winning_move != RushMove::None ? " - " : "",
                          r.winning_move != RushMove::None ? to_string(r.winning_move) : "");
            s.emplace_back(buf);
            return s;
        }
        const MoveState& m = drill_->move();
        if (m.move != RushMove::None) {
            std::snprintf(buf, sizeof buf, "%s%s", to_string(m.move),
                          m.counter != Counter::None ? (std::string("  countered: ") + to_string(m.counter)).c_str() : "");
            s.emplace_back(buf);
        } else if (drill_->active_counter() != Counter::None) {
            s.emplace_back(std::string("blocker: ") + to_string(drill_->active_counter()));
        }
        std::string cues;
        if (drill_->engaged()) {
            if (drill_->blocker_hands_out()) cues += "HANDS OUT - swim now!   ";
            if (drill_->blocker_lean() > 0.6) cues += "HE'S LEANING - spin!";
        }
        if (!cues.empty()) s.push_back(cues);
        return s;
    }

    std::uint64_t hash() const override
    {
        return drill_->hash() ^ (static_cast<std::uint64_t>(rep_) << 40) ^ (static_cast<std::uint64_t>(pause_ticks_) << 20);
    }

private:
    void new_rep()
    {
        DrillSetup s;
        s.blocker = LinemanRatings::overall(blocker_rating_, 145);
        s.rusher = LinemanRatings::overall(78, 120);
        s.rusher.speed = 84;
        s.style = RushStyle::Balanced;
        s.seed = seed_ * 1000003ULL + static_cast<std::uint64_t>(rep_);
        drill_ = std::make_unique<PassRushDrill>(s);
        pause_ticks_ = 0;
    }

    const char* name_;
    int blocker_rating_;
    bool watch_;
    std::uint64_t seed_ = 0;
    int rep_ = 0;
    int wins_ = 0;
    int losses_ = 0;
    int pause_ticks_ = 0;
    std::unique_ptr<PassRushDrill> drill_;
};

} // namespace

std::vector<std::unique_ptr<Scenario>> make_scenarios()
{
    std::vector<std::unique_ptr<Scenario>> s;
    s.push_back(std::make_unique<PassRush>("Pass rush drill (you rush)", 78, false));
    s.push_back(std::make_unique<PassRush>("Pass rush drill (watch AI vs AI)", 78, true));
    s.push_back(std::make_unique<OpenField>());
    s.push_back(std::make_unique<HandFight>());
    s.push_back(std::make_unique<FourLanes>());
    return s;
}

} // namespace dv
