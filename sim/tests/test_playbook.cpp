// The play library as data (#138; rulebook 44): the loaded library equals the C++ tables it replaced, field by field,
// and the playbook checker passes it and catches broken plays.
#include <doctest/doctest.h>

#include <cstring>
#include <fstream>
#include <sstream>
#include <string>

#include "footballsim/playbook.h"

using namespace fsim;

namespace {

// The C++ tables as they were before #138 (passplay.cpp at 2dfebac), kept verbatim as the port's reference.
const std::vector<PassConcept>& legacy_playbook()
{
    using R = Route;
    using T = ReadType;
    using K = ReadKey;
    // One read step: type, key, receivers a / b (slots: 0 #1 on the read's side, 1 #2 there, 2 #2
    // away, 3 #1 away, 4 the back), earliest throw to a / b, commit (take the default), close (s).
    auto st = [](T type, K key, int a, int b, Scalar open_a, Scalar open_b, Scalar commit, Scalar close, int def = -1, int key_side = 1,
 int branch = 3) {
        ReadStep s;
        s.type = type;
        s.key = key;
        s.a = a;
        s.b = b;
        s.open_a = open_a;
        s.open_b = open_b;
        s.commit = commit;
        s.close = close;
        s.default_to = def;
        s.key_side = key_side;
        s.branch = branch;
        return s;
    };
    auto steps = [](PassConcept& c, std::initializer_list<ReadStep> l) {
        c.step_count = 0;
        for (const ReadStep& s : l) c.steps[std::size_t(c.step_count++)] = s;
    };
    static const std::vector<PassConcept> book = [&] {
        std::vector<PassConcept> b = {
            {"Four verticals", {R::Go, R::Seam, R::Seam, R::Go, R::Swing}, {1, 2, 0, 3, 4}, 1.5}, // (the back: a swing, QB realism Q6)
            {"Slant-flat", {R::Slant, R::Flat, R::Flat, R::Slant, R::Hitch}, {0, 3, 1, 2, 4}, 0.9},
            {"Smash", {R::Hitch, R::Corner, R::Corner, R::Hitch, R::Swing}, {1, 2, 0, 3, 4}, 1.3},
            {"Dagger", {R::DeepDig, R::Seam, R::Drag, R::Curl, R::Swing}, {0, 2, 1, 3, 4}, 1.6}, // (#167: dig, drag, seam, curl)
            {"Curl-flat", {R::Curl, R::Flat, R::Flat, R::Curl, R::Drag}, {0, 3, 1, 2, 4}, 1.2},
            {"Mesh", {R::Post, R::Drag, R::Drag, R::Corner, R::Swing}, {1, 2, 3, 0, 4}, 1.2},
            // Tight-end concepts (routes by his side: #1 there, the Y, #2 away, #1 away, the back).
            {"Y-option", {R::Go, R::Option, R::Drag, R::Dig, R::Swing}, {1, 3, 0, 2, 4}, 1.3},
            {"Stick-nod", {R::Hitch, R::StickNod, R::Seam, R::Post, R::Swing}, {1, 3, 0, 4, 2}, 1.6},
            {"PA cross", {R::Post, R::Dig, R::Drag, R::Go, R::Flat}, {1, 0, 4, 2, 3}, 2.0},
            {"Boot", {R::DeepDig, R::Drag, R::Flat, R::Go, R::Flat}, {0, 2, 1, 4, 3}, 2.0},
            {"Bubble", {R::Stalk, R::Bubble, R::Bubble, R::Stalk, R::Stalk}, {1, 2, 4, 0, 3}, 0.4}, // the back blocks (T: in the flat he ran under the throw and caught it 4 yd deep)
            {"RB screen", {R::Go, R::Seam, R::Seam, R::Go, R::Screen}, {4, 1, 2, 0, 3}, 1.4},
            {"Outs", {R::Out, R::Seam, R::Seam, R::Out, R::Flat}, {0, 3, 1, 2, 4}, 1.3},
        };
        // The read engine (12 6). Four verticals: the seams off the safeties, then the go routes.
        b[0].pref = SidePref::Verticals;
        b[0].drop = Drop::Deep;
        b[1].drop = Drop::Quick;
        b[2].drop = Drop::Rhythm;
        b[3].drop = Drop::Rhythm; // (#167: was deep)
        b[4].drop = Drop::Rhythm;
        b[5].drop = Drop::Rhythm;
        // (#34 step 2b: the go step opens at 2.0 s, was 2.2, and stays to 3.0, was 2.7; the checkdown
        // from 2.8, was 2.5. T: the outside go routes were thrown 2% of the time each.)
        steps(b[0], {st(T::Vertical, K::Post, 1, 2, 1.7, 1.7, 9, 2.1), st(T::GoRoute, K::None, 0, 3, 2.0, 2.0, 2.3, 3.0)});
        b[0].checkdown = {4, -1};
        b[0].checkdown_from = 2.8;
        b[0].read_text = "seams off the safeties, then the go routes";
        // Slant-flat: out-in on the flat defender, then the other side.
        steps(b[1], {st(T::OutIn, K::Flat, 1, 0, 0.95, 0.95, 9, 1.7)
, st(T::OutIn, K::Flat, 2, 3, 1.6, 1.6, 9, 2.0, -1, -1)});
        b[1].checkdown = {4, -1};
        b[1].checkdown_from = 1.8; // (#172: the 4.5-yd slant stem; was 1.45 / 1.4-1.8 / 1.6)

        b[1].read_text = "flat or slant off the flat defender";
        // From 11 personnel the tight end's flat would come open too late for the quick game: he
        // runs the stick (6 yards, settling at 5; T: as a flat from in-line he was thrown to on
        // 0.2% of slant-flats, the slot's flat 18%).
        b[1].te_route = static_cast<int>(R::Hitch);
        // Smash: high-low the flat defender (corner over hitch), then the other hitch.
        b[2].pref = SidePref::Smash;
        steps(b[2], {st(T::HighLow, K::Flat, 1, 0, 1.75, 1.05, 1.5, 2.4, 0), st(T::Progression, K::None, 3, -1, 1.6, 1.6, 9, 2.0)});
        b[2].checkdown = {4, -1};
        b[2].checkdown_from = 2.0;
        b[2].read_text = "corner or hitch off the flat defender";
        // Dagger (designed left; #167, Rob 2026-12-04): the dig or the drag off the hook, the seam if the safety has left it, the curl.
        b[3].side = 1;
        steps(b[3], {st(T::HighLow, K::Hook, 0, 2, 1.9, 1.7, 2.4, 2.6, 2), st(T::Seam, K::None, 1, -1, 2.0, 2.0, 9, 2.8),
     st(T::Progression, K::None, 3, -1, 2.4, 2.4, 9, 3.1)});
        b[3].checkdown = {4, -1};
        b[3].checkdown_from = 2.7; // T: the research's 2.4, plus the 0.3 s our 15-yard dig breaks later than its estimate
        b[3].read_text = "the dig or the drag off the hook, the seam if the safety's left it, then the curl";
        // Curl-flat: high-low the curl defender, then the other side.
        b[4].pref = SidePref::CurlFlat;
        // (#34 step 2b: the curls open at 1.4 s, were 1.6; the back's drag from 2.3 s. T: the curls were
        // thrown 2% / 11%, the back 42%.)
        steps(b[4], {st(T::HighLow, K::Curl, 0, 1, 1.4, 1.0, 2.2, 2.5, 1), st(T::HighLow, K::Curl, 3, 2, 1.4, 1.0, 2.4, 2.7, 2, -1)});
        b[4].checkdown = {4, -1};
        b[4].checkdown_from = 2.3;
        b[4].read_text = "curl or flat off the curl defender";
        b[4].te_route = static_cast<int>(R::Hitch); // the stick under the curl (as slant-flat)
        // Mesh (designed to the corner side, right): vs zone corner-flat, then the crossers
        // sitting, then the post; vs man the crossers out of the mesh, then the corner.
        b[5].side = -1;
        // (#34 step 2b: vs zone the corner opens at 1.7 s and the back's flat at 2.0, both were 1.8. T:
        // the back was 48% of mesh's targets.)
        steps(b[5], {st(T::HighLow, K::Flat, 0, 4, 1.7, 2.0, 9, 2.3, -1, 1, 1), st(T::Iso, K::None, 1, 2, 1.4, 1.4, 9, 1.9, -1, 1, 2),
     st(T::Iso, K::None, 1, 2, 1.6, 1.6, 9, 2.4, -1, 1, 1), st(T::Progression, K::None, 0, -1, 1.9, 1.9, 9, 2.4, -1, 1, 2),
     st(T::Seam, K::None, 3, -1, 2.0, 2.0, 9, 2.8, -1, 1, 1)});
        b[5].checkdown = {4, -1};
        b[5].checkdown_from = 2.2;
        b[5].read_text = "vs man the crossers; vs zone corner-flat, then the crossers";
        // Y-option (Rob 2026-11-18): the Y's option first (away from his man's leverage, or sitting
        // in the zone window), then the dig away, then the go; the back and the drag underneath.
        b[6].te_concept = true;
        b[6].drop = Drop::Rhythm;
        steps(b[6], {st(T::Progression, K::None, 1, -1, 1.45, 1.45, 9, 2.1), st(T::Progression, K::None, 3, -1, 2.0, 2.0, 9, 2.7),
     st(T::Progression, K::None, 0, -1, 2.3, 2.3, 9, 2.9)});
        b[6].checkdown = {4, 2};
        b[6].checkdown_from = 2.4;
        b[6].read_text = "the Y's option, then the dig away, then the go";
        // Stick-nod (a shot): the Y sells the stick and goes up the seam - read like a seam (open
        // two-high: nobody under or over him; one-high: the post safety away); then the post away;
        // the back's flat and the hitch outside underneath.
        b[7].te_concept = true;
        b[7].drop = Drop::Deep;
        steps(b[7], {st(T::Seam, K::None, 1, -1, 2.0, 2.0, 9, 2.7), st(T::Progression, K::None, 3, -1, 2.3, 2.3, 9, 3.0)});
        b[7].checkdown = {4, 0};
        b[7].checkdown_from = 2.6;
        b[7].read_text = "the Y's nod up the seam, then the post away";
        // PA cross (Rob 2026-11-18): fake the inside zone away from the tight end (0.55 s); he runs
        // the cross at 12 yards behind the linebackers who bit, under the post on his side; the drag
        // and the go away, the back leaks to the flat after the fake. (T: as a 15-yard deep dig he
        // broke at 2.6 s and was thrown to before it, into the hook: 13% caught.)
        b[8].te_concept = true;
        b[8].drop = Drop::Rhythm;
        b[8].fake = Scalar(0.55);
        // (#34 step 2b: the post from 2.5 s, was 2.6, and the go away as a last read. T: the outside
        // receivers were 0.8% of PA cross's targets.)
        steps(b[8], {st(T::Progression, K::None, 1, -1, 2.4, 2.4, 9, 3.1), st(T::Progression, K::None, 0, -1, 2.5, 2.5, 9, 3.3),
     st(T::Progression, K::None, 2, -1, 2.8, 2.8, 9, 3.4), st(T::Progression, K::None, 3, -1, 3.0, 3.0, 9, 3.6)});
        b[8].checkdown = {4, -1};
        b[8].checkdown_from = 3.0;
        b[8].read_text = "play-action: the Y's deep cross, then the post, then the drag";
        // Boot (Rob 2026-11-19; routes by the tight end's side): fake the outside zone toward the
        // tight end, the QB boots the other way. The flood to the boot side: #1 there clears deep
        // (go), #2 there runs the flat, the tight end drags across under it; #1 on his side runs
        // the deep over (the 15-yard dig across the field). Read high to low on the boot side: the
        // over, then the flat, then the drag.
        b[9].te_concept = true;
        b[9].drop = Drop::Rhythm;
        b[9].fake = Scalar(0.55);
        b[9].boot = true;
        steps(b[9], {st(T::Progression, K::None, 2, -1, 1.7, 1.7, 9, 2.4), st(T::Progression, K::None, 0, -1, 2.3, 2.3, 9, 3.0),
     st(T::Progression, K::None, 1, -1, 2.2, 2.2, 9, 3.4)});
        b[9].checkdown = {4, -1};
        b[9].checkdown_from = 3.0;
        b[9].read_text = "bootleg: the over, then the flat, then the drag";
        // Bubble (Rob 2026-11-19): both slots bubble, both #1s stalk the man over them; the QB picks
        // the side with the numbers (fewer underneath defenders) and throws it at once. A tight end
        // stalks (the QB goes away from him).
        b[10].drop = Drop::Quick;
        b[10].set_time = Scalar(0.4); // the shotgun snap reaches him at 0.3 s: catch and throw
        steps(b[10], {st(T::Progression, K::None, 1, -1, 0.3, 0.3, 9, 1.2)});
        b[10].read_text = "bubble to the side with the numbers";
        b[10].te_route = static_cast<int>(R::Stalk);
        // RB screen (Rob 2026-11-19): the receivers clear out deep, the line pass-sets and then
        // releases to lead it, the back slips out behind his tackle; the QB drops and dumps it.
        b[11].drop = Drop::Deep;
        b[11].set_time = Scalar(1.1); // he sells the deep drop, then dumps it (T: at the drop's 1.35 s the rushers let go got there first: 7.7% sacks)
        steps(b[11], {st(T::Progression, K::None, 4, -1, 1.15, 1.15, 9, 2.6)});
        b[11].read_text = "the back's slip screen";
        // Outs (#34 step 2b): both #1s run 10-yard outs, the #2s run the seams to hold the safeties,
        // the back the flat. The out his side, then the seam his side, then the out away; the back
        // from 2.4 s. (The playbook had no concept with an outside receiver's intermediate route as
        // its first read; real offences give outside receivers ~36% of targets.)
        b[12].drop = Drop::Rhythm;
        steps(b[12], {st(T::Progression, K::None, 0, -1, 1.2, 1.2, 9, 1.9), st(T::Seam, K::None, 1, -1, 1.8, 1.8, 9, 2.4),
      st(T::Progression, K::None, 3, -1, 1.7, 1.7, 9, 2.5)});
        b[12].checkdown = {4, -1};
        b[12].checkdown_from = 2.4;
        b[12].read_text = "the out, then the seam, then the out away";
        return b;
    }();
    return book;
}

const std::vector<RunConcept>& legacy_run_book()
{
    using S = RunScheme;
    // Call mix (11 8.11 adapted to one back and no tight end): zone 60%, gap runs 40%.
    static const std::vector<RunConcept> book = {
        {"Inside zone left", 1.5, 0.35, S::InsideZone, 0.15},
        {"Inside zone right", -1.5, 0.35, S::InsideZone, 0.15},
        {"Outside zone left", 4.0, 0.4, S::OutsideZone, 0.10},
        {"Outside zone right", -4.0, 0.4, S::OutsideZone, 0.10},
        {"Dive", -0.8, 0.3, S::Dive, 0.10},
        {"Power left", 2.5, 0.45, S::Power, 0.075},
        {"Power right", -2.5, 0.45, S::Power, 0.075},
        {"Counter left", 3.0, 0.5, S::Counter, 0.075},
        {"Counter right", -3.0, 0.5, S::Counter, 0.075},
        {"Trap left", 0.5, 0.25, S::Trap, 0.05},
        {"Trap right", -0.5, 0.25, S::Trap, 0.05},
    };
    return book;
}


std::string read_text_file(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    REQUIRE(in.good());
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

std::string formations_text() { return read_text_file(play_data_dir() + "/plays/formations.json"); }
std::string library_text() { return read_text_file(play_data_dir() + "/plays/library.json"); }

// The library text with one piece replaced (the first occurrence of from).
std::string with(const std::string& text, const std::string& from, const std::string& to)
{
    const auto at = text.find(from);
    REQUIRE(at != std::string::npos);
    std::string s = text;
    s.replace(at, from.size(), to);
    return s;
}

bool any_has(const std::vector<std::string>& list, const std::string& part)
{
    for (const std::string& s : list)
        if (s.find(part) != std::string::npos) return true;
    return false;
}

std::string all(const std::vector<std::string>& list)
{
    std::string s;
    for (const std::string& x : list) s += x + "\n";
    return s;
}

} // namespace

TEST_CASE("the play library: every pass concept equals the old table, field by field")
{
    const auto& old = legacy_playbook();
    const auto& now = playbook();
    REQUIRE(now.size() == old.size());
    for (std::size_t i = 0; i < old.size(); ++i) {
        const PassConcept& o = old[i];
        const PassConcept& n = now[i];
        CAPTURE(o.name);
        CHECK(std::strcmp(o.name, n.name) == 0);
        for (int s = 0; s < 5; ++s) {
            CHECK(o.routes[s] == n.routes[s]);
            CHECK(o.progression[s] == n.progression[s]);
        }
        CHECK(o.read_at == n.read_at);
        CHECK(o.side == n.side);
        CHECK(o.pref == n.pref);
        CHECK(o.drop == n.drop);
        CHECK(o.step_count == n.step_count);
        for (std::size_t k = 0; k < o.steps.size(); ++k) { // all six, the unused ones too
            const ReadStep& a = o.steps[k];
            const ReadStep& b = n.steps[k];
            CAPTURE(k);
            CHECK(a.type == b.type);
            CHECK(a.key == b.key);
            CHECK(a.a == b.a);
            CHECK(a.b == b.b);
            CHECK(a.open_a == b.open_a);
            CHECK(a.open_b == b.open_b);
            CHECK(a.commit == b.commit);
            CHECK(a.close == b.close);
            CHECK(a.default_to == b.default_to);
            CHECK(a.key_side == b.key_side);
            CHECK(a.branch == b.branch);
        }
        CHECK(o.checkdown == n.checkdown);
        CHECK(o.checkdown_from == n.checkdown_from);
        CHECK(std::strcmp(o.read_text, n.read_text) == 0);
        CHECK(o.te_route == n.te_route);
        CHECK(o.te_concept == n.te_concept);
        CHECK(o.fake == n.fake);
        CHECK(o.boot == n.boot);
        CHECK(o.set_time == n.set_time);
    }
}

TEST_CASE("the play library: every run equals the old run book, and the run picks match")
{
    const auto& old = legacy_run_book();
    const auto& now = run_book();
    REQUIRE(now.size() == old.size());
    for (std::size_t i = 0; i < old.size(); ++i) {
        CAPTURE(old[i].name);
        CHECK(std::strcmp(old[i].name, now[i].name) == 0);
        CHECK(old[i].hole_y == now[i].hole_y);
        CHECK(old[i].mesh_time == now[i].mesh_time);
        CHECK(old[i].scheme == now[i].scheme);
        CHECK(old[i].weight == now[i].weight);
    }
    for (int k = 0; k < 1000; ++k) {
        const Scalar u = Scalar(k) / 1000;
        Scalar total = 0, acc = 0;
        for (const RunConcept& r : old) total += r.weight;
        int want = int(old.size()) - 1;
        for (std::size_t i = 0; i < old.size(); ++i) {
            acc += old[i].weight / total;
            if (u < acc) {
                want = int(i);
                break;
            }
        }
        CHECK(pick_run(u) == want);
    }
}

TEST_CASE("the play library: the formation's spots are the old receiver spots")
{
    const Formation& f = play_library().formation_of_pass(0);
    const Vec2 old[5] = {{-0.5, 19}, {-1, 9}, {-1, -9}, {-0.5, -19}, {-5, -1.5}};
    for (int i = 0; i < 5; ++i) {
        CHECK(f.spots[std::size_t(i)].x == old[i].x);
        CHECK(f.spots[std::size_t(i)].y == old[i].y);
    }
    CHECK(f.inline_te.x == Scalar(-0.5));
    CHECK(f.inline_te.y == Scalar(4.4));
    CHECK(f.second_te.y == Scalar(-4.4));
    CHECK(f.fullback.x == Scalar(-2.5));
    CHECK(f.fullback.y == Scalar(-2.0));
    CHECK(f.wing.x == Scalar(-1.0));
    CHECK(f.wing.y == Scalar(5.8));
    for (std::size_t r = 0; r < run_book().size(); ++r) CHECK(&play_library().formation_of_run(int(r)) == &f);
}

TEST_CASE("the playbook checker passes the library")
{
    const PlayCheck c = check_play_library(play_library());
    INFO(all(c.errors));
    CHECK(c.errors.empty());
    // Today's notes: the routes the read engine never looks at (decoys and clear-outs), e.g. smash's corner away.
    CHECK(any_has(c.notes, "smash"));
}

TEST_CASE("the play loader reports every problem in a broken file")
{
    const std::string f = formations_text();
    const std::string l = library_text();
    REQUIRE_NOTHROW(parse_play_library(f, l));
    auto problems = [&](const std::string& lib_text) {
        try {
            parse_play_library(f, lib_text);
        } catch (const PlayDataError& e) {
            return std::string(e.what());
        }
        return std::string();
    };
    CHECK(problems(with(l, "\"route\": \"go\"", "\"route\": \"goo\"")).find("unknown \"goo\"") != std::string::npos);
    CHECK(problems(with(l, "\"drop\": \"deep\"", "\"drop\": \"deeep\"")).find("drop") != std::string::npos);
    CHECK(problems(with(l, "\"read_at\": 1.5", "\"read_at\": 1.5, \"raed_at\": 2")).find("raed_at: unknown field") != std::string::npos);
    CHECK(problems(with(l, "\"formation\": \"spread\"", "\"formation\": \"trips\"")).find("unknown \"trips\"") != std::string::npos);
    CHECK(problems(with(l, "\"hole\": 1.5", "\"hole\": \"left\"")).find("hole: should be a number") != std::string::npos);
    CHECK(problems(with(l, "\"pass\": [", "\"pass\": [ ,")).find("does not parse") != std::string::npos);
    // Two at once: both listed.
    const std::string two = problems(with(with(l, "\"route\": \"slant\"", "\"route\": \"slnt\""), "\"key\": \"hook\"", "\"key\": \"hok\""));
    CHECK(two.find("slnt") != std::string::npos);
    CHECK(two.find("hok") != std::string::npos);
}

TEST_CASE("the playbook checker catches plays that can't be run")
{
    const std::string f = formations_text();
    const std::string l = library_text();
    auto errors = [&](const std::string& lib_text) { return check_play_library(*parse_play_library(f, lib_text)).errors; };
    // An eligible without a route.
    CHECK(any_has(errors(with(l, "\"outside_away\": { \"route\": \"go\" },", "")), "outside_away has no route"));
    // A read order naming a receiver twice.
    CHECK(any_has(errors(with(l, "\"progression\": [\"slot\", \"slot_away\", \"outside\", \"outside_away\", \"back\"]",
                                 "\"progression\": [\"slot\", \"slot\", \"outside\", \"outside_away\", \"back\"]")),
                  "slot_away missing"));
    // A two-receiver read with one receiver; a step whose receiver opens after it closes.
    CHECK(any_has(errors(with(l, "\"b\": \"slot_away\", \"open_b\": 1.7, ", "")), "b is missing"));
    CHECK(any_has(errors(with(l, "\"open_a\": 0.3, \"close\": 1.2", "\"open_a\": 1.3, \"close\": 1.2")), "opens after the step closes"));
    // Reading a blocker.
    CHECK(any_has(errors(with(l, "{ \"type\": \"progression\", \"a\": \"slot\", \"open_a\": 0.3", "{ \"type\": \"progression\", \"a\": \"outside\", \"open_a\": 0.3")),
                  "is blocking"));
    // The back's routes on a receiver; a bootleg without its fake; duplicate ids; a second play that isn't there.
    CHECK(any_has(errors(with(l, "\"outside\": { \"route\": \"go\" }", "\"outside\": { \"route\": \"swing\" }")), "only the back"));
    CHECK(any_has(errors(with(l, "\"fake\": 0.55, \"boot\": true", "\"fake\": 0, \"boot\": true")), "needs its fake"));
    CHECK(any_has(errors(with(l, "\"id\": \"outs\"", "\"id\": \"smash\"")), "used twice"));
    CHECK(any_has(errors(with(l, "\"tags\": { \"situations\": [], \"false_keys\": [] }",
                                 "\"second_play\": { \"play\": \"nothing\", \"trigger\": \"two_high\" }, \"tags\": { \"situations\": [], \"false_keys\": [] }")),
                  "not in the library"));
    // The caller's places: moving a play breaks them.
    // A play the sim names by id, gone (and, until the play caller names its plays by id, its place checked too).
    CHECK(any_has(errors(with(l, "\"id\": \"smash\"", "\"id\": \"smash2\"")), "names pass play \"smash\""));
    CHECK(any_has(errors(with(l, "\"id\": \"smash\"", "\"id\": \"smash2\"")), "must be \"smash\""));
    // A run without a side.
    CHECK(any_has(errors(with(l, "\"hole\": -0.8", "\"hole\": 0")), "to one side"));
    // Play-set depths (Routes Bible): a route with none to set, the back's (not built), a variant or a drawn option
    // (not built yet); a depth outside the usual range is only a note.
    const std::string drag5 = "\"slot_away\": { \"route\": \"drag\", \"depth\": 5 }";
    CHECK(any_has(errors(with(l, "\"outside\": { \"route\": \"go\" }", "\"outside\": { \"route\": \"go\", \"depth\": 10 }")), "which has none to set"));
    CHECK(any_has(errors(with(l, "\"back\": { \"route\": \"hitch\" }", "\"back\": { \"route\": \"hitch\", \"depth\": 4 }")), "the back's depth"));
    CHECK(any_has(errors(with(l, drag5, "\"slot_away\": { \"route\": \"drag\", \"variant\": \"deep\" }")), "isn't built yet"));
    CHECK(any_has(errors(with(l, drag5, "\"slot_away\": { \"route\": \"drag\", \"option\": [\"stop\"] }")), "isn't built yet"));
    // Built drawn options (audit F6): "sit" on a drag / dig, "recheck" on any route; a sit on a go isn't
    CHECK(errors(with(l, drag5, "\"slot_away\": { \"route\": \"drag\", \"option\": [\"sit\", \"recheck\"] }")).empty());
    CHECK(any_has(errors(with(l, "\"outside\": { \"route\": \"go\" }", "\"outside\": { \"route\": \"go\", \"option\": [\"sit\"] }")), "isn't built yet"));
    {
        const auto lib = parse_play_library(f, with(l, drag5, "\"slot_away\": { \"route\": \"drag\", \"option\": [\"sit\"] }"));
        bool drawn = false;
        for (const PassConcept& c : lib->pass) drawn = drawn || (c.drawn[2] & kDrawnSit);
        CHECK(drawn);
    }
    const PlayCheck deep = check_play_library(*parse_play_library(f, with(l, drag5, "\"slot_away\": { \"route\": \"drag\", \"depth\": 9 }")));
    CHECK(deep.errors.empty());
    CHECK(any_has(deep.notes, "typically 1-6"));
    // A formation with a lineman on the end of the line (no eligible outside him on the left).
    const std::string covered = with(f, "\"left_outside\":  [-0.5, 19]", "\"left_outside\":  [-1, 19]");
    CHECK(any_has(check_play_library(*parse_play_library(covered, l)).errors, "an end of the line is a lineman"));
}

TEST_CASE("the play library's tags and empty fields read")
{
    const std::string f = formations_text();
    const std::string l = with(library_text(), "\"tags\": { \"situations\": [], \"false_keys\": [] }",
                               "\"motion\": { \"type\": \"jet\", \"who\": \"slot\", \"snap\": \"moving\" }, \"hot\": [\"slot\"], "
                               "\"protection\": \"slide_left\", \"tags\": { \"situations\": [\"third_long\", \"two_minute\"], \"false_keys\": [\"back_flow\"] }");
    const auto lib = parse_play_library(f, l);
    const PlayInfo& p = lib->pass_info[0];
    CHECK(p.motion.type == "jet");
    CHECK(p.motion.who == 1);
    CHECK(p.motion.snap == "moving");
    CHECK(p.hot == std::vector<int>{1});
    CHECK(p.protection == "slide_left");
    CHECK(p.situations == std::vector<std::string>{"third_long", "two_minute"});
    CHECK(p.false_keys == std::vector<std::string>{"back_flow"});
    CHECK(check_play_library(*lib).errors.empty());
    // Today's library leaves them empty.
    for (const PlayInfo& i : play_library().pass_info) {
        CHECK(i.motion.type.empty());
        CHECK(i.protection.empty());
        CHECK(i.second.play.empty());
        CHECK(i.situations.empty());
    }
}
