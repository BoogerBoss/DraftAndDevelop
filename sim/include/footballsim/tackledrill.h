#pragma once

#include <cstdint>
#include <memory>
#include <vector>

#include "footballsim/contact.h"
#include "footballsim/owned.h"
#include "footballsim/world.h"

namespace fsim {

enum class TackleLayout : std::uint8_t {
    HeadOn,  // one tackler straight ahead
    Angle,   // tacklers coming from the sides
    Pursuit, // chased from behind and to the side
};
const char* to_string(TackleLayout l);

struct TackleDrillSetup {
    CarrierRatings carrier;
    int carrier_speed = 80;
    Scalar carrier_weight = 95;
    std::vector<TacklerRatings> tacklers{TacklerRatings{}};
    int tackler_speed = 78;
    Scalar tackler_weight = 100;
    TackleLayout layout = TackleLayout::HeadOn;
    std::uint64_t seed = 1;
    Scalar goal_yards = 30;
    Scalar time_limit = 8;
    bool juker = false; // a back or receiver: jukes whenever he sees the chance (rulebook 18)
};

enum class TackleOutcome : std::uint8_t { InProgress, Down, Touchdown, OutOfBounds, Fumble, Timeout };
const char* to_string(TackleOutcome o);

struct TackleReport {
    TackleOutcome outcome = TackleOutcome::InProgress;
    Scalar yards = 0;
    Scalar yards_after_contact = 0;
    ContactStats contact;
    Scalar end_time = 0;
};

// Build stage 2's contact slice: a ball carrier (AI or human) in the open field against one to
// three tacklers, until he's down, scores, steps out or fumbles.
class TackleDrill {
public:
    explicit TackleDrill(const TackleDrillSetup& setup);

    void step(const Input* human = nullptr);
    TackleReport run();

    bool over() const { return report_.outcome != TackleOutcome::InProgress; }
    const TackleReport& report() const { return report_; }
    const World& world() const { return w_; }
    BodyId carrier() const { return carrier_; }
    const ContactSystem& contact() const { return *contact_; }
    Scalar goal_x() const;

    std::uint64_t hash() const;
    std::unique_ptr<TackleDrill> clone() const; // a copy as it stands (the presentation's look-ahead; PassPlay::clone)

private:
    Vec2 carrier_ai() const;
    void finish(TackleOutcome o);

    TackleDrillSetup setup_;
    World w_;
    BodyId carrier_ = 0;
    std::vector<BodyId> tacklers_;
    Owned<ContactSystem> contact_;
    TackleReport report_;
};

// Steer a ball carrier upfield (+x) away from free tacklers and inside the sidelines.
Vec2 open_field_run(const World& w, BodyId carrier, const std::vector<BodyId>& tacklers, const ContactSystem* contact,
                    const FieldMisread* mis = nullptr);

} // namespace fsim
