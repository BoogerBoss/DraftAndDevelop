#include "footballmgmt/measurables.h"

#include <algorithm>
#include <cmath>
#include <cstdio>

namespace fmgmt {

namespace {

double rating_of(const World& w, const Player& p, const char* key) { return p.ratings[static_cast<std::size_t>(w.pd.rating(key))]; }
double eighth(double x) { return std::round(x * 8.0) / 8.0; }
double hundredth(double x) { return std::round(x * 100.0) / 100.0; }

} // namespace

double drill_from_rating(const PlayerDefs& d, const std::string& drill, double r)
{
    const Json& D = d.drills.at(drill);
    if (D.contains("at99")) return D.at("at99").get<double>() + (99.0 - r) * D.at("perPoint").get<double>();
    if (D.contains("per")) return (r - D.value("minus", 0.0)) * D.at("per").get<double>(); // vertical: (rating - 9) / 2
    return r - D.value("minus", 0.0);
}

Measurables measurables(const World& w, const Player& p, const std::string& viewer)
{
    const PlayerDefs& d = w.pd;
    const Json& D = d.drills;
    Measurables m;
    m.exact = !viewer.empty() && p.teamId == viewer;
    const std::string bg = p.body.group.empty() ? d.body_group(p.group, p.position) : p.body.group;
    const BodyDef& bd = d.body(bg);
    // the workout's reading: the same for every team (a public combine, a pro day's stopwatch), +/- the drill's wobble
    const KeyedNoise kn{w.seed ^ Rng::hash("workout/" + p.id)};
    auto wob = [&](const char* key, double size) { return m.exact ? 0.0 : (2.0 * kn.unit(key) - 1.0) * size; };
    m.heightIn = m.exact ? p.body.heightIn : std::round((p.body.heightIn + wob("h", D.value("height", 0.25))) * 4.0) / 4.0;
    m.weightLb = std::round(p.body.weightLb + wob("w", D.value("weight", 2.0)));
    m.armIn = eighth(p.body.armIn + wob("a", D.value("arm", 0.125)));
    m.handIn = eighth(p.body.handIn + wob("n", D.value("hand", 0.125)));
    m.leftHanded = p.body.leftHanded;
    auto timed = [&](const char* drill, const char* key) {
        return hundredth(drill_from_rating(d, drill, rating_of(w, p, D.at(drill).at("rating").get<std::string>().c_str())) + wob(key, D.at(drill).value("wobble", 0.0)));
    };
    m.forty = timed("forty", "40");
    m.split = timed("split", "10");
    m.shuttle = timed("shuttle", "ss");
    m.cone = timed("cone", "3c");
    // bench: strength - 56 reps, about a rep fewer an inch of arm over his body group's average
    const Json& B = D.at("bench");
    m.bench = std::max(0, static_cast<int>(std::lround(rating_of(w, p, "strength") - B.value("minus", 56.0) + B.value("perArmInch", -1.0) * (p.body.armIn - bd.arm.mean) +
                                                       wob("b", B.value("wobble", 1.0)))));
    m.vertical = std::round((drill_from_rating(d, "vertical", rating_of(w, p, "jumping")) + wob("v", D.at("vertical").value("wobble", 1.0))) * 2.0) / 2.0;
    const Json& Br = D.at("broad");
    m.broad = std::round(Br.value("base", 44.0) + Br.value("jumping", 0.6) * rating_of(w, p, "jumping") + Br.value("acceleration", 0.35) * rating_of(w, p, "acceleration") +
                         wob("bj", Br.value("wobble", 2.0)));
    m.mph = std::round(drill_from_rating(d, "radar", rating_of(w, p, "arm_strength")) + wob("mph", D.at("radar").value("wobble", 1.0)));
    return m;
}

std::string height_text(double inches)
{
    const int whole = static_cast<int>(std::lround(inches));
    char buf[48];
    if (std::fabs(inches - whole) < 1e-6) std::snprintf(buf, sizeof buf, "%d'%d\" (%d in)", whole / 12, whole % 12, whole);
    else std::snprintf(buf, sizeof buf, "%d'%s\" (%s in)", static_cast<int>(inches) / 12, eighths_text(std::fmod(inches, 12.0)).c_str(), eighths_text(inches).c_str());
    return buf;
}

std::string eighths_text(double inches)
{
    const int e = static_cast<int>(std::lround(inches * 8.0));
    const int whole = e / 8, frac = e % 8;
    static const char* f[8] = {"", "1/8", "1/4", "3/8", "1/2", "5/8", "3/4", "7/8"};
    if (frac == 0) return std::to_string(whole);
    return std::to_string(whole) + " " + f[frac];
}

std::string throws_text(bool leftHanded) { return leftHanded ? "Throws: L" : "Throws: R"; }

OJson body_json(const Body& b)
{
    return OJson{{"height", height_text(b.heightIn)}, {"heightIn", b.heightIn}, {"weightLb", b.weightLb}, {"arm", eighths_text(b.armIn) + " in"},
                {"hand", eighths_text(b.handIn) + " in"}, {"throws", throws_text(b.leftHanded)}};
}

OJson measurables_json(const World& w, const Player& p, const std::string& viewer)
{
    const Measurables m = measurables(w, p, viewer);
    char t[16];
    auto secs = [&](double v) { std::snprintf(t, sizeof t, "%.2f", v); return std::string(t); };
    return OJson{{"exact", m.exact}, {"height", height_text(m.heightIn)}, {"weightLb", m.weightLb}, {"arm", eighths_text(m.armIn) + " in"},
                {"hand", eighths_text(m.handIn) + " in"}, {"throws", throws_text(m.leftHanded)}, {"forty", secs(m.forty)}, {"split", secs(m.split)},
                {"shuttle", secs(m.shuttle)}, {"cone", secs(m.cone)}, {"bench", m.bench}, {"vertical", m.vertical}, {"broad", m.broad}, {"mph", m.mph}};
}

} // namespace fmgmt
