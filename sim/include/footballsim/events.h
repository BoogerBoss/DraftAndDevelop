#pragma once

// Play events (#110 layer A): the moments of one play, in tick order, for the presentation (commentary, crowd,
// cameras, the debug view) and tests. Recorded by the play itself on the step each moment happened; nothing in the
// sim reads them back, so they never change an outcome. Kept only in full mode (a fast-mode play records none:
// nobody watches it). Positions are the play's own field coordinates (m): a pass/run play's x is past the line of
// scrimmage and y across the field from its middle, + to the offense's left; a kick play's x is from the receiving
// team's goal line.

#include <array>
#include <cstdint>
#include <vector>

#include "footballsim/contact.h"
#include "footballsim/vec.h"
#include "footballsim/world.h"

namespace fsim {

enum class PlayEventKind : std::uint8_t {
    Snap,
    PlayFake,     // play action: the QB's fake to the back (actor QB, other the back)
    Handoff,      // actor QB, other the carrier
    Keep,         // the QB keeps it on a designed run (sneak, zone-read keep)
    Pressure,     // the first rusher within 2 yd of the QB (actor the rusher)
    Unblocked,    // a blitzer came through untouched
    Scramble,     // the QB took off past the line instead of throwing
    Throw,        // actor QB, other the target, at where it was aimed, value ThrowType
    Throwaway,    // thrown away (actor QB)
    Catch,        // actor the catcher, other the defender covering him, value 1 contested
    Incomplete,   // nobody caught it (actor the target, if any)
    Drop,         // actor the target
    BreakUp,      // actor the defender, other the target
    Tipped,       // tipped at the line (actor the lineman)
    Interception, // actor the defender, other the target
    Sack,         // actor the sacker, other the QB
    FirstContact, // the first hands-on contact (actor the tackler, other the carrier)
    MissedTackle, // actor the man who missed, other the carrier
    BrokenTackle, // the carrier tore out of a grip (actor the tackler who had him, if known)
    Move,         // the carrier's move (value CarrierMove)
    FirstDown,    // the carrier crossed the line to gain
    Midfield,     // ... crossed midfield into the other team's half
    RedZone,      // ... crossed the defence's 20
    Fumble,       // actor who forced it (if anyone), other the carrier
    Recovery,     // value 1 the defence recovered
    OutOfBounds,
    Slide,        // the QB gave himself up
    Tackle,       // actor the tackler, other the assist (either may be none)
    Touchdown,    // actor the scorer
    Flag,         // value Foul, side 0 on the offense / 1 on the defence (a kick play: the kicking / receiving team)
    Kick,         // a kickoff or punt leaves the foot (actor the kicker)
    Fielded,      // the returner has it (actor the returner)
    FairCatch,
    Muff,
    Touchback,
    Downed,
    Blocked,      // a punt blocked
    PlayOver,     // the whistle; value the play's gain in tenths of a yard (a kick: the spot in tenths)
};
constexpr int kPlayEventKinds = static_cast<int>(PlayEventKind::PlayOver) + 1;

inline const char* to_string(PlayEventKind k)
{
    static const char* const names[kPlayEventKinds] = {
        "snap", "play fake", "handoff", "keep", "pressure", "unblocked", "scramble", "throw", "throwaway", "catch",
        "incomplete", "drop", "breakup", "tipped", "interception", "sack", "first contact", "missed tackle",
        "broken tackle", "move", "first down", "midfield", "red zone", "fumble", "recovery", "out of bounds", "slide",
        "tackle", "touchdown", "flag", "kick", "fielded", "fair catch", "muff", "touchback", "downed", "blocked", "play over"};
    const int i = static_cast<int>(k);
    return i >= 0 && i < kPlayEventKinds ? names[i] : "?";
}

struct PlayEvent {
    std::int32_t tick = 0;          // the World tick of the step it happened on
    PlayEventKind kind = PlayEventKind::Snap;
    std::int8_t side = -1;          // Flag only: which team
    BodyId actor = kNoBody, other = kNoBody;
    Vec2 at{};                      // where (the ball, or the body it's about)
    std::int16_t value = 0;
};

// The tackling system's moments (missed and broken tackles, moves, first contact), from how its counts change
// step to step. Shared by the pass and kick plays. Also notes which of the carrier's moves won: one during which a
// tackler missed him or he tore out of a grip.
struct ContactWatch {
    int misses = 0, broken = 0, moves = 0;
    bool contact = false;
    int move_index = -1;                       // the move under way (an index into moves_kind), -1 none
    std::array<std::int8_t, 3> move_kind{-1, -1, -1};
    std::array<bool, 3> move_won{};

    void step(const ContactSystem& c, const World& w, std::vector<PlayEvent>* out)
    {
        const ContactStats& s = c.stats();
        const BodyId car = c.carrier();
        const Vec2 at = car != kNoBody ? w.body(car).pos : Vec2{};
        const auto tick = static_cast<std::int32_t>(w.tick());
        auto add = [&](PlayEventKind k, BodyId a, BodyId o, int v) {
            if (out) out->push_back({tick, k, -1, a, o, at, static_cast<std::int16_t>(v)});
        };
        if (s.moves > moves && c.move() != CarrierMove::None) {
            if (moves < 3) {
                move_index = moves;
                move_kind[std::size_t(moves)] = static_cast<std::int8_t>(c.move());
            }
            add(PlayEventKind::Move, car, kNoBody, static_cast<int>(c.move()));
        }
        if (c.move() == CarrierMove::None) move_index = -1;
        moves = s.moves;
        if (!contact && s.first_contact_x > Scalar(-1e8)) {
            contact = true;
            add(PlayEventKind::FirstContact, s.first_tackler, car, 0);
        }
        for (int m = misses; m < s.misses; ++m) add(PlayEventKind::MissedTackle, m < 8 ? s.missed_by[std::size_t(m)] : kNoBody, car, 0);
        for (int b = broken; b < s.broken; ++b) add(PlayEventKind::BrokenTackle, s.last_grip, car, 0);
        if ((s.misses > misses || s.broken > broken) && move_index >= 0) move_won[std::size_t(move_index)] = true;
        misses = s.misses;
        broken = s.broken;
    }
};

} // namespace fsim
