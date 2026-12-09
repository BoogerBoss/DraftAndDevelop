#pragma once

#include <algorithm>

#include <array>
#include <cstdint>
#include <vector>

#include "footballsim/hash.h"
#include "footballsim/world.h"

namespace fsim {

// Ratings are 0..100.
struct CarrierRatings {
    int elusiveness = 75;   // makes tacklers miss (jukes, spins)
    int break_tackle = 75;  // shrugs off arm tackles, stiff-arm
    int ball_security = 75; // holds on through big hits
    int trucking = 75;      // wins the collision: the truck move, and driving the pile forward
    int balance = 75;       // stays up through a grip, falls forward instead of being spun down
    int reach_for_it = 50;  // tendency: stretches the ball out for the line to gain (fumble risk) <-> covers it up
    int seeks_contact = 50; // tendency (#74): lowers the shoulder, fights for yards <-> avoids the hit (jukes, steps out)
    // #89 T2-25: the three power moves apart. -1 = not supplied: as before (the stiff arm and the legs churning
    // through contact read break tackle; the pile, trucking).
    int stiff_arm = -1; // the stiff-arm move: the shove, and how much it keeps tacklers off him
    int leg_drive = -1; // the card's leg drive (was trucking): the truck move, legs churning through contact, the pile
    int stiff_r() const { return stiff_arm < 0 ? break_tackle : stiff_arm; }
    int churn_r() const { return leg_drive < 0 ? break_tackle : leg_drive; } // the reads break tackle had
    int pile_r() const { return leg_drive < 0 ? trucking : leg_drive; }      // the reads trucking had
    // #89 T3-32: the five jukes apart (the card's; elusiveness is their average). A move reads its own: the spin the
    // spin; a juke the one its situation calls for (ContactSystem::juke_rating). -1 = not supplied: elusiveness.
    int spin = -1, dead_leg = -1, jump_cut = -1, hurdle = -1, stop_go = -1;
    // #89 13-15: agility (rulebook 39; sent against his position's mean, 75 = average). The jump cut is the cut in the
    // hole, its home: once agility is sent the jump cut moves half his agility's way. -1 = not supplied: the jump cut.
    int agility = -1;
    int spin_r() const { return spin < 0 ? elusiveness : spin; }
    int dead_leg_r() const { return dead_leg < 0 ? elusiveness : dead_leg; }
    int jump_cut_r() const
    {
        const int j = jump_cut < 0 ? elusiveness : jump_cut;
        return agility < 0 ? j : std::clamp(j + (agility - 75) / 2, 0, 100);
    }
    int hurdle_r() const { return hurdle < 0 ? elusiveness : hurdle; }
    int stop_go_r() const { return stop_go < 0 ? elusiveness : stop_go; }
    // Rob 2026-12-05 (rulebook 18, "Moves are chosen"): the AI carrier picks his juke from what the tackler is doing;
    // vision is how often he reads it right (the wrong juke is a weaker one).
    int vision = 75;
    int strength = 75; // #184 items 126 and 130: the pile push and the stiff arm's shove
};

// #184 item 121 (vision, Locked 2026-12-08): the carrier's misjudgement of each defender this play (by body id): his spot
// across (m), his closing speed (seen dt s early or late), and a man from the side or behind not seen at all.
struct FieldMisread {
    std::array<Scalar, 32> dy{}, dt{};
    std::array<bool, 32> unseen{};
};

struct TacklerRatings {
    int tackling = 75;  // gets a solid wrap instead of an arm or a whiff
    int pursuit = 75;   // reads the carrier quickly, takes good angles
    int hit_power = 75; // how hard he arrives (big hits, fumbles; stopping the carrier's momentum)
    int willingness = 50; // tendency: takes him on head-on and square <-> tackles at the ankles
    int hustle = 75;      // effort (Rob 2026-11-20): how long he keeps sprinting after a carrier running away from him
    int hit_or_wrap = 50; // tendency (#74): the big hit <-> the wrap-up (0..100)
    int aggression = 50;  // tendency: comes in hot instead of breaking down (the chance to overrun; Rob 2026-12-05)
    int play_recognition = 75; // whether coming in hot costs him (he reads the carrier), and seeing a dive is his last chance
    int strength = 75;         // #184 item 126: holding the pile
};

// Ball-carrier moves: short committed windows (HANDOFF 4.2). The sim owns the outcome.
enum class CarrierMove : std::uint8_t { None, Juke, Spin, StiffArm, Truck, Dive };
const char* to_string(CarrierMove m);

enum class ContactKind : std::uint8_t { Miss, ArmTackle, Wrap };

// The juke a situation calls for (#89 T3-32, ContactSystem::juke_rating): over a tackler going low the hurdle, one
// from the side or behind the stop-and-go, in front the jump cut (slow) or the dead leg (at speed). Read only by the
// presentation (animation step 3: the hurdle is shown as a jump); the sim reads the rating it picks.
enum class JukeKind : std::uint8_t { DeadLeg, JumpCut, Hurdle, StopGo };

struct ContactStats {
    BodyId first_tackler = kNoBody; // who made the first attempt
    int attempts = 0;
    int misses = 0;       // whiffed: no hands on him
    int arm_tackles = 0;  // hands on, but a weak grip
    int wraps = 0;        // solid wrap
    int broken = 0;       // a grip he tore out of
    int big_hits = 0;
    int from_block = 0;   // attempts made reaching out of a block
    int moves = 0;
    int jukes = 0, wrong_jukes = 0; // AI jukes, and those that read the tackler wrong (vision)
    int juked_tries = 0;            // tackle attempts that met a live juke (its bonus applied)
    int chances = 0, chances_seen = 0; // a back's or receiver's juke chances (one man in front, nobody behind him), and those he saw
    int false_chances = 0;             // ... and the jukes a poor reader threw into a second man (vision)
    int attempts_space = 0, attempts_traffic = 0; // #184 item 125: one tackler with a run-up / two or more near or the ball just caught
    int tear_free = 0;                 // #184 items 122-123: grips he tore out of by break tackle
    int punch_tries = 0;               // #184 item 117: a second man going for the ball
    int hurdles = 0, air_tackles = 0;
    int dive_attempts = 0; // Part 4: dives whose hands reached him (a tackle attempt each)
    int dive_cut = 0, dive_cut_hits = 0; // Part 4: dives at a carrier who cut mid-flight, and those that got hands on him  // player capsules Part 3: hurdles over a body, tackle attempts on him in the air
    int hit_tries = 0;              // attempts that went for the big hit (hit or wrap picks the type)
    int dives = 0, dive_hits = 0;   // AI dives (rulebook 18), and those that got hands on him
    int early_dives = 0;            // ... of them misjudged: he was still gaining (poor recognition)
    bool fumbled = false;
    std::array<BodyId, 8> missed_by{}; // the first eight misses: who whiffed (#74 style stats)
    BodyId fumble_by = kNoBody;        // the tackler whose hit forced the fumble (none on a reach)
    // Who brought him down (per-player stats): the first two still holding him as he went down (the tackle and an
    // assist), else the last man to get hands on him. kNoBody: nobody (out of bounds, a touchdown, a slide).
    BodyId tackle_by = kNoBody, assist_by = kNoBody, last_grip = kNoBody;
    bool defense_recovered = false;
    Scalar first_contact_x = -1e9; // field x of the first hands-on contact
    Scalar first_attempt_y = 0;    // field y of the carrier at the first tackle attempt
    Scalar down_x = 0;
    Scalar driven_back = 0;        // m: how far behind his forward progress he went down (the spot gives it back)
    Scalar fall = 0;               // m: how far the ball goes forward past his hips as he goes down
    bool reached = false;          // he stretched the ball out for the line to gain or the goal line
    int pile = 0;                  // tacklers holding him when he went down (2+ with one in front: a gang tackle)
};

// Build stage 2: a ball carrier against tacklers in the open field.
//
// Tacklers pursue on an intercept angle (reaction lag set by pursuit), break down under
// control when close (good tacklers do; poor ones fly in), then attempt. The *quality* of the
// contact is rolled from ratings, angle, speed and the carrier's move: a miss, an arm tackle
// (weak spring between them) or a wrap (strong spring, legs wrapped). Everything after that is
// physics: the carrier keeps driving, the tackler pulls him back, his balance drains and he goes
// down, or he tears free; more tacklers arriving add more force. Big closing speed on a wrap is a
// hit: an extra shove that can knock him straight down, and sometimes the ball out.
class ContactSystem {
public:
    void rebind(World& w) { w_ = &w; } // a copied play's own World (PassPlay::clone, KickPlay::clone)
    ContactSystem(World& w, BodyId carrier, const CarrierRatings& carrier_ratings,
                  const std::vector<std::pair<BodyId, TacklerRatings>>& tacklers, Scalar goal_x, int secure_ticks = 0);

    // The carrier's input this tick. `human` drives him (left stick; right stick left/right juke
    // to his left/right, right stick up truck; A stiff-arm, B spin, X dive); otherwise he runs
    // `ai_stick` and picks moves himself.
    Input carrier_input(const Input* human, Vec2 ai_stick);
    // The tacklers' inputs this tick.
    void tackler_inputs(std::vector<BodyInput>& out);
    // After the world has stepped: tackle attempts, grips, hits, fumbles, down.
    void after_step();

    bool down() const { return down_; }
    // On the ground but not down: he went down untouched (a dive, a stumble) and nobody has touched him yet.
    bool grounded() const { return grounded_; }
    bool over() const { return down_ || stats_.fumbled; }
    // A tackler locked up with a blocker. He can't square up and tackle, but when the carrier
    // comes past within arm's reach he gets one roll to reach out of the block: an arm tackle at
    // best, likelier when the blocker has him poorly (`hold` 0..1) or the carrier passes on the
    // side away from the blocker (`blocker`, or kNoBody if unknown).
    void set_blocked(BodyId id, bool blocked, Scalar hold = 1, BodyId blocker = kNoBody);
    // The line to gain (field x): a carrier with the reach-for-it tendency stretches for it.
    void set_line_to_gain(Scalar x) { line_x_ = x; }
    // A tackler who can't try for him for this many ticks (he was fooled: a zone read's crashing end).
    void hold_off(BodyId id, int ticks)
    {
        for (Tackler& t : tacklers_)
            if (t.id == id && t.cooldown < ticks) t.cooldown = ticks;
    }
    // User defence (rulebook 38): a human tackler's dive. Within kDiveReach of the carrier he lays
    // out for him - an attempt like any other, from further out (the lunge costs, plus kDiveMiss);
    // missed, or out of reach, he's on the ground. True if he got hands on him.
    bool dive(BodyId id);
    // The human's tackler (the one he's playing now): he dives with the button, never on his own (the AI dive skips him).
    void set_human(BodyId id)
    {
        for (Tackler& t : tacklers_) t.human = t.id == id;
    }
    bool gripping(BodyId id) const;   // he has hands on the carrier
    bool recovering(BodyId id) const; // gathering himself after a whiff or being shed
    const ContactStats& stats() const { return stats_; }
    CarrierMove move() const { return move_; }
    // Presentation: how far through his current move he is (0..1 over windup, active and
    // recovery) and its side (+1 his left, -1 his right).
    Scalar move_progress() const;
    int move_side() const { return move_side_; }
    // The juke under way (move() == Juke): the situation it was picked for at its start. Presentation only.
    JukeKind juke_kind() const { return juke_kind_; }
    BodyId carrier() const { return carrier_; }
    // A back or receiver with the ball (Rob 2026-12-05): he jukes whenever he sees the chance (rulebook 18). Off: the QB, a
    // tight end, a fullback - the old random mix only.
    void set_juker(bool on) { juker_ = on; }
    // #184 item 143: a missed pick - no tackle from him for `ticks`; a failed break-up - his next attempt wraps x0.5 and
    // misses +0.10.
    void delay(BodyId id, int ticks);
    void weaken(BodyId id);
    int wrapped_by() const;

    void hash_into(Hasher& h) const;

private:
    struct Tackler {
        BodyId id = kNoBody;
        TacklerRatings r;
        bool breaks_down = true; // approaches under control (tackling; aggression comes in hot instead)
        bool goes_low = false;   // tackles at the ankles this play (willingness) - the hurdle's cue
        bool human = false;      // the user's tackler: no AI dive
        bool dive_rolled = false;  // had his last-chance look this time
        bool early_rolled = false; // had his chance to misjudge one this approach
        bool chance_rolled = false; // the carrier has had his look at juking this man this approach
        int cooldown = 0;        // recovering after a whiff or being shed
        int trailing = 0;        // ticks the carrier has been running away from him (hustle)
        bool eased = false;      // he's given up the sprint (hustle) until the play comes back to him
        LinkId link = kNoLink;
        bool arm = false;
        bool ankle = false;        // the grip is a dive's: an ankle tackle (trips him less often)
        int arm_ticks = 0;         // how long this arm tackle has held
        bool spin_checked = false; // already rolled to hold on through this spin
        bool blocked = false;      // engaged with a blocker
        Scalar hold = 1;           // how well the blocker has him, 0..1
        BodyId blocker = kNoBody;
        bool reach_rolled = false; // already had his chance to reach out on this pass
        int hit_ticks = 0; // (unused)
        Vec2 hit_dir;      // the line he hit on (rulebook 18, "The hit drives the pile"): he drives along it while he holds on
        bool flying = false; // in a dive's flight (Part 4): his hands decide it if they reach the carrier
        bool weakened = false; // #184 item 143: a failed break-up - his next attempt
        Vec2 launch_cvel;    // the carrier's velocity at the launch (a cut mid-dive, for the report's split)
    };
    // Part 4: the dive's launch - the aim (the AI turns at most 15 degrees toward the carrier; the user's own way) plus
    // the aim error, then 0.5 s of flight.
    void launch_dive(Tackler& t, bool user);
    bool carrier_cut(const Tackler& t) const;

    void start_move(CarrierMove m, int side);
    int juke_rating(const Tackler* t) const; // #89 T3-32
    JukeKind juke_kind_for(const Tackler* t) const;
    int juke_rating(JukeKind k) const;
    void attempt(Tackler& t, bool from_block = false);
    Vec2 seen_carrier(int lag) const;
    Vec2 forward() const;
    bool move_active() const;
    Scalar rng01() { return w_->rng().next_unit(); }

    World* w_; // (a pointer, so a copied play can re-point it: rebind)
    BodyId carrier_;
    CarrierRatings cr_;
    std::vector<Tackler> tacklers_;
    Scalar goal_x_;

    CarrierMove move_ = CarrierMove::None;
    int move_tick_ = 0;
    int move_side_ = 1;
    int juke_r_ = 75; // the juke under way reads this rating (#89 T3-32)
    bool juke_right_ = true; // ... and it was the one the tackler called for (vision; Rob 2026-12-05)
    bool want_dive(Tackler& t, Scalar gap); // the AI dive (rulebook 18)
    bool early_ = false; // want_dive's answer was a misjudged early one
    bool juker_ = false; // set_juker
    void dive_at(Tackler& t);
    JukeKind juke_kind_ = JukeKind::DeadLeg; // ... picked for this situation (presentation: animation step 3)
    int move_cooldown_ = 0;
    int dive_ticks_ = 0;
    int stall_ticks_ = 0;  // wrapped up and not moving: forward progress stopped
    bool stalled_ = false; // ... and downed for it
    // The hit drives the pile (rulebook 18): a hard hit takes his legs for a moment - his drive x (1 - the shock), the
    // shock easing to nothing over kShockTime; and the furthest he got while held is his forward progress.
    Scalar shock_ = 0;
    int shock_ticks_ = 0;
    Scalar progress_x_ = -1e9;
    // Down by contact (rulebook 7, "Down by contact"): on the ground untouched he isn't down - he's down when a defender
    // touches him there, or he gets up and plays on.
    bool grounded_ = false;   // on the ground, not down (nobody touched him)
    int since_touch_ = 1 << 20; // ticks since a defender last had hold of him
    BodyId touching(Scalar reach) const; // a defender within `reach` m of him (gap between bodies), else kNoBody
    // The collision (falling forward): the pile's forward momentum and mass since the first grip.
    Scalar pile_p_ = 0, pile_m_ = 0;
    std::uint64_t born_tick_ = 0; // when he got the ball (#184 item 124: time with the ball)
    // #184 item 124: tearing free x (0.25 + 0.75 x min(1, speed / (0.55 x top))) x (0.4 + 0.6 x min(1, time with ball / 0.6 s))
    Scalar break_k() const;
    // #184 items 122-123: the chance he tears out of this grip by break tackle (an arm tackle or a wrap)
    Scalar tear_free(const Tackler& t, int others, bool arm) const;
    void fumble_now(BodyId by); // the ball's out here: whoever's closest recovers
    Scalar grip_stop_ = 0; // how well the grips stop his fall (0 = an ankle tackle, 1 = a square wrap)
    Scalar last_vx_ = 0;   // his forward speed on his feet, last tick
    // The pile as it is each tick he's on his feet (Rob 2026-11-19): its speed downfield (momentum
    // / weight of him and everyone holding him), how many hold him, and how many of those aren't
    // behind him pushing him on.
    Scalar live_v_ = 0;
    int live_n_ = 0, live_front_ = 0;
    Scalar line_x_ = 1e9;
    void finish_fall();
    int secure_ticks_ = 0; // just caught it: tucking the ball, not yet at full drive
    bool first_input_ = true;
    std::uint16_t prev_buttons_ = 0;
    std::array<Vec2, 32> trail_{};
    int trail_pos_ = 0;

    bool down_ = false;
    bool diving_ = false; // the attempt under way is a dive (the user's or the AI's)
    ContactStats stats_;
};

inline constexpr Scalar kDiveReach = Scalar(2.0); // m beyond touching: a dive's reach (rulebook 38)
inline constexpr Scalar kDiveMiss = Scalar(0.05); // (gone: player capsules Part 4 - the aim error replaces it)
// Player capsules Part 4 (starting values; Ball Carrying and Tackling rules them): the flight's length (s), the AI's turn
// toward the carrier at launch (at most, radians: 15 degrees), the aim error (sd, radians) at 75 tackling.
inline constexpr Scalar kDiveFlightTime = Scalar(0.5), kDiveTurn = Scalar(0.2618), kDiveAim = Scalar(0.12);

} // namespace fsim
