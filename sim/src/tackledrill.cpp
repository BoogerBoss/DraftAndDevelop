#include "footballsim/tackledrill.h"

#include "footballsim/passplay.h"

namespace fsim {

namespace {
constexpr Scalar kSideline = Scalar(24.38);
}

const char* to_string(TackleLayout l)
{
    switch (l) {
    case TackleLayout::HeadOn: return "head-on";
    case TackleLayout::Angle: return "angle";
    case TackleLayout::Pursuit: return "pursuit";
    }
    return "?";
}

const char* to_string(TackleOutcome o)
{
    switch (o) {
    case TackleOutcome::InProgress: return "in progress";
    case TackleOutcome::Down: return "tackled";
    case TackleOutcome::Touchdown: return "touchdown";
    case TackleOutcome::OutOfBounds: return "out of bounds";
    case TackleOutcome::Fumble: return "fumble";
    case TackleOutcome::Timeout: return "time";
    }
    return "?";
}

Vec2 open_field_run(const World& w, BodyId carrier, const std::vector<BodyId>& tacklers, const ContactSystem* contact, const FieldMisread* mis)
{
    const Body& c = w.body(carrier);
    Vec2 dir{1, 0};
    for (BodyId id : tacklers) {
        const Body& d = w.body(id);
        if (d.is_down()) continue;
        if (contact && w.link_between(id, carrier) != kNoLink) continue;
        Vec2 seen = d.pos;
        if (mis && id < 32) {
            if (mis->unseen[id] && d.pos.x < c.pos.x + 1) continue; // from the side or behind, missed (#184 item 121)
            seen += Vec2{0, mis->dy[id]} + d.vel * mis->dt[id];
        }
        const Vec2 away = c.pos - seen;
        const Scalar dist = length(away);
        if (dist < 7 && dist > Scalar(0.01) && seen.x > c.pos.x - 2) dir += away / (dist * dist) * 3;
    }
    // Player capsules Part 3: a body stack ahead is a wall to go around (a single body he crosses: a slow patch).
    for (const Body& o : w.bodies()) {
        if (o.id == carrier || !o.lying() || o.pos.x < c.pos.x - Scalar(0.5)) continue;
        const Vec2 away = c.pos - o.pos;
        const Scalar dist = length(away);
        if (dist < 4 && dist > Scalar(0.01) && w.stack_top_at(o.pos) > c.params.step_height) dir += away / (dist * dist) * 2;
    }
    if (c.pos.y > kSideline - 3) dir.y -= 1;
    if (c.pos.y < -kSideline + 3) dir.y += 1;
    dir.x = max(dir.x, Scalar(0.3));
    return normalized_or(dir, {1, 0});
}

TackleDrill::TackleDrill(const TackleDrillSetup& setup) : setup_(setup), w_(setup.seed)
{
    SkillRatings cr;
    cr.speed = setup.carrier_speed;
    cr.weight = setup.carrier_weight;
    carrier_ = w_.add_body(Side::Offense, skill_params(cr), {0, 0}, {1, 0});

    // Spots in yards (downfield, across), a little jitter so reps differ.
    const Vec2 head_on{12, 0}, angle_l{9, 9}, angle_r{13, -8}, chase_l{1, 7}, chase_r{3, -9};
    std::vector<Vec2> spots;
    switch (setup.layout) {
    case TackleLayout::HeadOn: spots = {head_on, angle_l, angle_r}; break;
    case TackleLayout::Angle: spots = {angle_l, angle_r, head_on}; break;
    case TackleLayout::Pursuit: spots = {chase_l, chase_r, head_on}; break;
    }
    std::vector<std::pair<BodyId, TacklerRatings>> list;
    for (std::size_t i = 0; i < setup.tacklers.size() && i < 3; ++i) {
        SkillRatings tr;
        tr.speed = setup.tackler_speed;
        tr.weight = setup.tackler_weight;
        const Vec2 jitter{w_.rng().next_range(-1, 1), w_.rng().next_range(-1.5, 1.5)};
        const BodyId id = w_.add_body(Side::Defense, skill_params(tr), (spots[i] + jitter) * kMetresPerYard, {-1, 0});
        tacklers_.push_back(id);
        list.emplace_back(id, setup.tacklers[i]);
    }
    contact_ = std::make_unique<ContactSystem>(w_, carrier_, setup.carrier, list, goal_x());
    contact_->set_juker(setup.juker);
}

Scalar TackleDrill::goal_x() const { return yards(setup_.goal_yards); }

TackleReport TackleDrill::run()
{
    while (!over()) step(nullptr);
    return report_;
}

Vec2 TackleDrill::carrier_ai() const { return open_field_run(w_, carrier_, tacklers_, contact_.get()); }

void TackleDrill::step(const Input* human)
{
    if (over()) return;
    std::vector<BodyInput> frame;
    frame.push_back({carrier_, contact_->carrier_input(human, carrier_ai())});
    contact_->tackler_inputs(frame);
    w_.step(frame);
    contact_->after_step();

    const Body& c = w_.body(carrier_);
    if (contact_->stats().fumbled) finish(TackleOutcome::Fumble);
    else if (contact_->down()) finish(TackleOutcome::Down);
    else if (c.pos.x >= goal_x()) finish(TackleOutcome::Touchdown);
    else if (abs(c.pos.y) > kSideline) finish(TackleOutcome::OutOfBounds);
    else if (w_.time() >= setup_.time_limit) finish(TackleOutcome::Timeout);
}

std::unique_ptr<TackleDrill> TackleDrill::clone() const
{
    auto c = std::make_unique<TackleDrill>(*this);
    if (c->contact_) c->contact_->rebind(c->w_);
    return c;
}

void TackleDrill::finish(TackleOutcome o)
{
    report_.outcome = o;
    report_.end_time = w_.time();
    report_.contact = contact_->stats();
    const Scalar end_x = min(w_.body(carrier_).pos.x, goal_x());
    report_.yards = end_x / kMetresPerYard;
    if (report_.contact.first_contact_x > -1e8) report_.yards_after_contact = (end_x - report_.contact.first_contact_x) / kMetresPerYard;
}

std::uint64_t TackleDrill::hash() const
{
    Hasher h;
    h.add_u64(w_.state_hash());
    contact_->hash_into(h);
    h.add_u8(static_cast<std::uint8_t>(report_.outcome));
    return h.value();
}

} // namespace fsim
