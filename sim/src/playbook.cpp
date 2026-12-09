// The play library as data (#138; rulebook 44): the loader, the checker and the library the sim plays.
#include "footballsim/playbook.h"

#include "playjson.h"

#include <algorithm>
#include <atomic>
#include <cstdio>
#include <fstream>
#include <iterator>
#include <mutex>
#include <sstream>

#ifndef FSIM_DATA_DIR
#define FSIM_DATA_DIR "data" // CMake sets the repo's data/; a game build sets its own (set_play_data_dir)
#endif

namespace fsim {

namespace {

constexpr const char* kSlotNames[kPlaySlots] = {"outside", "slot", "slot_away", "outside_away", "back"};
constexpr const char* kLineNames[5] = {"LT", "LG", "C", "RG", "RT"};
// Route names, in Route's order.
constexpr const char* kRouteNames[] = {"go",    "slant",   "out",      "dig",    "post",      "corner", "curl",
                                       "hitch", "flat",    "seam",     "drag",   "deep_dig", "option",
                                       "stick_nod", "bubble", "stalk", "screen", "swing"};
static_assert(sizeof(kRouteNames) / sizeof(kRouteNames[0]) == static_cast<std::size_t>(Route::Swing) + 1, "a route without its data name");
// A route's usual range of play-set depths (yd), for the checker's notes: around the Bible's typical depth (its
// research ranges where it gives one: the corner's and post's 10-15, the drag's 1-6). Outside it is allowed, noted.
struct DepthRange {
    double lo, hi;
};
DepthRange typical_range(Route r)
{
    switch (r) {
    case Route::Slant: return {3, 6};
    case Route::Out: return {3, 8};
    case Route::Hitch: return {5, 8};
    case Route::Dig:
    case Route::Post:
    case Route::Corner:
    case Route::Curl: return {10, 15};
    case Route::DeepDig: return {14, 18};
    case Route::Flat: return {1, 3};
    case Route::Drag: return {1, 6};
    case Route::StickNod: return {4, 6};
    default: return {0, 0};
    }
}
constexpr const char* kReadTypes[] = {"high_low", "out_in", "vertical", "seam", "lane_dig", "iso", "progression", "go_route"};
constexpr const char* kReadKeys[] = {"none", "flat", "curl", "hook", "mike", "cb1", "post", "safety_s"};
constexpr const char* kSidePrefs[] = {"none", "smash", "curl_flat", "verticals"};
constexpr const char* kDrops[] = {"quick", "rhythm", "deep"};
constexpr const char* kAligns[] = {"left", "te"};
constexpr const char* kReadSides[] = {"look", "left", "right"};
constexpr const char* kKeySides[] = {"read", "away"};
constexpr const char* kBranches[] = {"both", "zone", "man"};
constexpr const char* kSchemes[] = {"inside_zone", "outside_zone", "dive", "power", "counter", "trap"};
// The format's vocabularies for fields the sim doesn't play yet (the milestones that use them may add to these).
constexpr const char* kBlockTypes[] = {"pass_set", "run_scheme", "pull", "chip", "release", "cut", "stalk"};
constexpr const char* kProtections[] = {"jet", "half_slide_left", "half_slide_right", "slide_left", "slide_right", "bob",
                                        "seven_left", "seven_right", "max_left", "max_right"};
constexpr const char* kMotionTypes[] = {"shift", "jet", "orbit", "across", "return"};
constexpr const char* kMotionSnaps[] = {"set", "moving"};
constexpr const char* kPaLooks[] = {"hard", "soft", "boot", "naked"};
constexpr const char* kSituations[] = {"any", "first_down", "short_yardage", "third_short", "third_medium", "third_long",
                                       "red_zone", "goal_line", "two_minute", "backed_up"};
constexpr const char* kFalseKeys[] = {"guard_pull", "back_flow", "line_high_hat", "te_block", "qb_eyes"};
constexpr int kPersonnel[] = {10, 11, 12, 13, 21, 22};
// The play ids the sim's code names (the checker makes sure each is in the library): add one whenever code calls a
// play by id. Today: the play caller's (game.cpp), in the order it still counts them.
constexpr const char* kSimNamedPass[] = {"four_verticals", "slant_flat", "smash", "dagger",  "curl_flat", "mesh", "y_option",
                                         "stick_nod",      "pa_cross",   "boot",  "bubble", "rb_screen", "outs"};
// The play caller still picks pass plays by place (until it names them by id, #97): kSimNamedPass's order is fixed.
constexpr bool kCallerPicksByPlace = true;

template <std::size_t N>
int name_index(const char* const (&names)[N], const std::string& s)
{
    for (std::size_t i = 0; i < N; ++i)
        if (s == names[i]) return static_cast<int>(i);
    return -1;
}

template <std::size_t N>
std::string name_list(const char* const (&names)[N])
{
    std::string out;
    for (std::size_t i = 0; i < N; ++i) out += (i ? ", " : "") + std::string(names[i]);
    return out;
}

// Reads one object's fields and reports every problem (wrong types, bad names, missing or unknown fields) against a
// path ("pass[3] dagger: read.steps[1]").
class Obj {
public:
    Obj(const pj::Value* v, std::string path, std::vector<std::string>& problems) : v_(v), path_(std::move(path)), p_(problems)
    {
        if (v_ && !v_->is_object()) {
            problem("", "should be an object {...}");
            v_ = nullptr;
        }
        if (v_) used_.assign(v_->keys.size(), false);
    }
    ~Obj()
    {
        if (!v_) return;
        for (std::size_t i = 0; i < used_.size(); ++i)
            if (!used_[i]) problem(v_->keys[i], "unknown field");
    }
    Obj(const Obj&) = delete;
    Obj& operator=(const Obj&) = delete;

    bool ok() const { return v_ != nullptr; }
    const std::string& path() const { return path_; }
    std::string sub(const std::string& key) const { return path_ + (path_.empty() || path_.back() == ' ' ? "" : ".") + key; }

    void problem(const std::string& key, const std::string& what) const
    {
        const int line = v_ ? v_->line : 0;
        std::string where = key.empty() ? path_ : sub(key);
        while (!where.empty() && (where.back() == ' ' || where.back() == ':')) where.pop_back();
        p_.push_back(where + ": " + what + (line ? " (from line " + std::to_string(line) + ")" : ""));
    }

    // The field's value, or nullptr (null counts as absent).
    const pj::Value* get(const std::string& key)
    {
        if (!v_) return nullptr;
        for (std::size_t i = 0; i < v_->keys.size(); ++i) {
            if (v_->keys[i] != key) continue;
            used_[i] = true;
            return v_->items[i].is_null() ? nullptr : &v_->items[i];
        }
        return nullptr;
    }

    double num(const std::string& key, double def, bool required = false)
    {
        const pj::Value* x = get(key);
        if (!x) {
            if (required && v_) problem(key, "missing (a number)");
            return def;
        }
        if (!x->is_number()) {
            problem(key, "should be a number");
            return def;
        }
        return x->n;
    }

    std::string str(const std::string& key, const std::string& def = "", bool required = false)
    {
        const pj::Value* x = get(key);
        if (!x) {
            if (required && v_) problem(key, "missing (text)");
            return def;
        }
        if (!x->is_string()) {
            problem(key, "should be text in quotes");
            return def;
        }
        return x->s;
    }

    bool boolean(const std::string& key, bool def)
    {
        const pj::Value* x = get(key);
        if (!x) return def;
        if (!x->is_bool()) {
            problem(key, "should be true or false");
            return def;
        }
        return x->b;
    }

    // A name from a list: its index, def when absent, -1 (reported) when it's not in the list.
    template <std::size_t N>
    int pick(const std::string& key, const char* const (&names)[N], int def, bool required = false)
    {
        const pj::Value* x = get(key);
        if (!x) {
            if (required && v_) problem(key, "missing (one of: " + name_list(names) + ")");
            return def;
        }
        if (!x->is_string()) {
            problem(key, "should be text, one of: " + name_list(names));
            return def;
        }
        const int i = name_index(names, x->s);
        if (i < 0) problem(key, "unknown \"" + x->s + "\" (one of: " + name_list(names) + ")");
        return i;
    }

    // An array (absent: empty); reports a non-array.
    const std::vector<pj::Value>* list(const std::string& key, bool required = false)
    {
        const pj::Value* x = get(key);
        if (!x) {
            if (required && v_) problem(key, "missing (a list [...])");
            return nullptr;
        }
        if (!x->is_array()) {
            problem(key, "should be a list [...]");
            return nullptr;
        }
        return &x->items;
    }

    // A list of names from a vocabulary, as indices (unknown ones reported and dropped).
    template <std::size_t N>
    std::vector<int> picks(const std::string& key, const char* const (&names)[N], bool required = false)
    {
        std::vector<int> out;
        const auto* l = list(key, required);
        if (!l) return out;
        for (std::size_t i = 0; i < l->size(); ++i) {
            const pj::Value& x = (*l)[i];
            const std::string k = key + "[" + std::to_string(i) + "]";
            if (!x.is_string()) {
                problem(k, "should be text, one of: " + name_list(names));
                continue;
            }
            const int j = name_index(names, x.s);
            if (j < 0) problem(k, "unknown \"" + x.s + "\" (one of: " + name_list(names) + ")");
            else out.push_back(j);
        }
        return out;
    }

    std::vector<std::string> strings(const std::string& key)
    {
        std::vector<std::string> out;
        const auto* l = list(key);
        if (!l) return out;
        for (std::size_t i = 0; i < l->size(); ++i) {
            if ((*l)[i].is_string()) out.push_back((*l)[i].s);
            else problem(key + "[" + std::to_string(i) + "]", "should be text in quotes");
        }
        return out;
    }

private:
    const pj::Value* v_;
    std::string path_;
    std::vector<std::string>& p_;
    std::vector<bool> used_;
};

Vec2 read_spot(Obj& o, const std::string& key, bool required = true)
{
    const auto* l = o.list(key, required);
    if (!l) return {};
    if (l->size() != 2 || !(*l)[0].is_number() || !(*l)[1].is_number()) {
        o.problem(key, "should be [x, y] in yards");
        return {};
    }
    return {Scalar((*l)[0].n), Scalar((*l)[1].n)};
}

PlayBlock read_block(const pj::Value* v, const std::string& path, std::vector<std::string>& problems)
{
    PlayBlock b;
    if (!v) return b;
    Obj o(v, path, problems);
    const int t = o.pick("type", kBlockTypes, -1, true);
    if (t >= 0) b.type = kBlockTypes[t];
    b.landmark = o.str("landmark");
    return b;
}

// The fields every play may carry beyond its concept: formation, personnel, assignments, protection, motion, hot and
// sight routes, a second play, tags.
void read_info(Obj& o, PlayInfo& info, std::vector<std::string>& problems, bool pass)
{
    info.family = o.str("family", "", true);
    info.formation = o.str("formation", "", true);
    if (const auto* l = o.list("personnel")) {
        for (std::size_t i = 0; i < l->size(); ++i) {
            const pj::Value& x = (*l)[i];
            if (!x.is_number() || x.n != static_cast<int>(x.n)) {
                o.problem("personnel[" + std::to_string(i) + "]", "should be a personnel number (10, 11, 12, 13, 21, 22)");
                continue;
            }
            info.personnel.push_back(static_cast<int>(x.n));
        }
    }
    if (const pj::Value* a = o.get("assignments")) {
        Obj ao(a, o.sub("assignments"), problems);
        for (int s = 0; s < kPlaySlots; ++s) {
            const pj::Value* sv = ao.get(kSlotNames[s]);
            if (!sv) continue;
            Obj so(sv, ao.sub(kSlotNames[s]), problems);
            PlayAssignment& pa = info.assignments[std::size_t(s)];
            pa.route = so.pick("route", kRouteNames, -1);
            pa.depth = so.num("depth", 0);
            pa.variant = so.str("variant", "");
            pa.option_branches = so.strings("option");
            pa.block = read_block(so.get("block"), so.sub("block"), problems);
        }
        for (int k = 0; k < 5; ++k) {
            const pj::Value* lv = ao.get(kLineNames[k]);
            if (!lv) continue;
            Obj lo(lv, ao.sub(kLineNames[k]), problems);
            info.line[std::size_t(k)] = read_block(lo.get("block"), lo.sub("block"), problems);
        }
    } else if (pass) {
        o.problem("assignments", "missing (each eligible's route)");
    }
    const int prot = o.pick("protection", kProtections, -1);
    if (prot >= 0) info.protection = kProtections[prot];
    if (const pj::Value* m = o.get("motion")) {
        Obj mo(m, o.sub("motion"), problems);
        const int t = mo.pick("type", kMotionTypes, -1, true);
        if (t >= 0) info.motion.type = kMotionTypes[t];
        info.motion.who = mo.pick("who", kSlotNames, -1, true);
        const int sn = mo.pick("snap", kMotionSnaps, 0);
        if (sn >= 0) info.motion.snap = kMotionSnaps[sn];
    }
    info.hot = o.picks("hot", kSlotNames);
    info.sight = o.picks("sight", kSlotNames);
    if (const pj::Value* sp = o.get("second_play")) {
        Obj so(sp, o.sub("second_play"), problems);
        info.second.play = so.str("play", "", true);
        info.second.trigger = so.str("trigger", "", true);
    }
    if (const pj::Value* t = o.get("tags")) {
        Obj to(t, o.sub("tags"), problems);
        for (int i : to.picks("situations", kSituations)) info.situations.push_back(kSituations[i]);
        for (int i : to.picks("false_keys", kFalseKeys)) info.false_keys.push_back(kFalseKeys[i]);
    }
}

void read_pass(const pj::Value& v, std::size_t index, PlayLibrary& lib, std::vector<std::string>& problems)
{
    PassConcept c{};
    PlayInfo info;
    info.line_number = v.line;
    const pj::Value* idv = v.find("id");
    const std::string label = "pass[" + std::to_string(index) + "]" + (idv && idv->is_string() ? " " + idv->s : std::string()) + ": ";
    {
        Obj o(&v, label, problems);
        info.id = o.str("id", "", true);
        c.name = lib.keep(o.str("name", "", true));
        read_info(o, info, problems, true);
        for (int s = 0; s < kPlaySlots; ++s) {
            c.routes[s] = static_cast<Route>(std::max(0, info.assignments[std::size_t(s)].route));
            c.depth[std::size_t(s)] = static_cast<Scalar>(info.assignments[std::size_t(s)].depth);
            for (const std::string& opt : info.assignments[std::size_t(s)].option_branches) { // drawn options (F6)
                if (opt == "sit") c.drawn[std::size_t(s)] |= kDrawnSit;
                if (opt == "recheck") c.drawn[std::size_t(s)] |= kDrawnRecheck;
            }
        }
        const int align = o.pick("align", kAligns, 0);
        c.te_concept = align == 1;
        if (const pj::Value* te = o.get("inline_te")) {
            Obj to(te, o.sub("inline_te"), problems);
            c.te_route = to.pick("route", kRouteNames, -1, true);
        }
        const int drop = o.pick("drop", kDrops, 1, true);
        c.drop = static_cast<Drop>(std::max(0, drop));
        c.read_at = Scalar(o.num("read_at", 1.5, true));
        c.set_time = Scalar(o.num("set_time", 0));
        if (const pj::Value* pa = o.get("play_action")) {
            Obj po(pa, o.sub("play_action"), problems);
            c.fake = Scalar(po.num("fake", 0, true));
            c.boot = po.boolean("boot", false);
            const std::string look = po.str("look");
            if (!look.empty() && name_index(kPaLooks, look) < 0) po.problem("look", "unknown \"" + look + "\" (one of: " + name_list(kPaLooks) + ")");
            info.pa_look = look;
        }
        if (const pj::Value* r = o.get("read")) {
            Obj ro(r, o.sub("read"), problems);
            const int side = ro.pick("side", kReadSides, 0);
            c.side = side == 1 ? 1 : side == 2 ? -1 : 0;
            c.pref = static_cast<SidePref>(std::max(0, ro.pick("side_pref", kSidePrefs, 0)));
            const std::vector<int> prog = ro.picks("progression", kSlotNames, true);
            if (prog.size() != std::size_t(kPlaySlots)) ro.problem("progression", "should name all five eligibles in order");
            for (std::size_t i = 0; i < prog.size() && i < std::size_t(kPlaySlots); ++i) c.progression[i] = prog[i];
            if (const auto* steps = ro.list("steps", true)) {
                if (steps->empty() || steps->size() > c.steps.size()) ro.problem("steps", "should have 1 to 6 steps");
                for (std::size_t i = 0; i < steps->size() && i < c.steps.size(); ++i) {
                    Obj so(&(*steps)[i], ro.sub("steps[" + std::to_string(i) + "]"), problems);
                    ReadStep st;
                    st.type = static_cast<ReadType>(std::max(0, so.pick("type", kReadTypes, 6, true)));
                    st.key = static_cast<ReadKey>(std::max(0, so.pick("key", kReadKeys, 0)));
                    st.key_side = so.pick("key_side", kKeySides, 0) == 1 ? -1 : 1;
                    st.a = so.pick("a", kSlotNames, -1, true);
                    st.open_a = Scalar(so.num("open_a", 0, true));
                    st.b = so.pick("b", kSlotNames, -1);
                    st.open_b = Scalar(so.num("open_b", double(st.open_a)));
                    st.commit = Scalar(so.num("commit", 9));
                    st.close = Scalar(so.num("close", 9, true));
                    st.default_to = so.pick("default", kSlotNames, -1);
                    const int br = so.pick("branch", kBranches, 0);
                    st.branch = br == 1 ? 1 : br == 2 ? 2 : 3;
                    c.steps[i] = st;
                    ++c.step_count;
                }
            }
            const std::vector<int> cd = ro.picks("checkdown", kSlotNames);
            if (cd.size() > c.checkdown.size()) ro.problem("checkdown", "at most two checkdowns");
            for (std::size_t i = 0; i < cd.size() && i < c.checkdown.size(); ++i) c.checkdown[i] = cd[i];
            c.checkdown_from = Scalar(ro.num("checkdown_from", 0));
            c.read_text = lib.keep(ro.str("text"));
        } else {
            o.problem("read", "missing (the QB's read)");
        }
    }
    lib.pass.push_back(c);
    lib.pass_info.push_back(std::move(info));
}

void read_run(const pj::Value& v, std::size_t index, PlayLibrary& lib, std::vector<std::string>& problems)
{
    PlayInfo info;
    info.line_number = v.line;
    const pj::Value* idv = v.find("id");
    const std::string label = "run[" + std::to_string(index) + "]" + (idv && idv->is_string() ? " " + idv->s : std::string()) + ": ";
    Obj o(&v, label, problems);
    info.id = o.str("id", "", true);
    RunConcept r{};
    r.name = lib.keep(o.str("name", "", true));
    r.scheme = static_cast<RunScheme>(std::max(0, o.pick("scheme", kSchemes, 2, true)));
    r.hole_y = Scalar(o.num("hole", 0, true));
    r.mesh_time = Scalar(o.num("mesh", 0, true));
    r.weight = Scalar(o.num("weight", 0, true));
    read_info(o, info, problems, false);
    lib.run.push_back(r);
    lib.run_info.push_back(std::move(info));
}

std::string read_file(const std::string& path)
{
    std::ifstream in(path, std::ios::binary);
    if (!in) throw PlayDataError("play library file not found: " + path);
    std::ostringstream ss;
    ss << in.rdbuf();
    return ss.str();
}

std::string join(const std::string& head, const std::vector<std::string>& list)
{
    std::string out = head;
    for (const std::string& s : list) out += "\n  - " + s;
    return out;
}

// Where the library comes from (before it's loaded).
std::mutex g_dir_mutex;
// (a function's static: safe to ask for during other files' static start-up)
std::string& dir_store()
{
    static std::string dir = FSIM_DATA_DIR;
    return dir;
}
std::atomic<bool> g_loaded{false};

} // namespace

const char* slot_name(int slot) { return slot >= 0 && slot < kPlaySlots ? kSlotNames[slot] : "?"; }

const char* PlayLibrary::keep(std::string s)
{
    strings_.push_back(std::move(s));
    return strings_.back().c_str();
}

int PlayLibrary::pass_index(std::string_view id) const
{
    for (std::size_t i = 0; i < pass_info.size(); ++i)
        if (pass_info[i].id == id) return int(i);
    return -1;
}

int PlayLibrary::run_index(std::string_view id) const
{
    for (std::size_t i = 0; i < run_info.size(); ++i)
        if (run_info[i].id == id) return int(i);
    return -1;
}

const Formation& PlayLibrary::formation_of_pass(int play) const
{
    return formations[std::size_t(pass_info[static_cast<std::size_t>(play) % pass_info.size()].formation_index)];
}

const Formation& PlayLibrary::formation_of_run(int r) const
{
    return formations[std::size_t(run_info[static_cast<std::size_t>(r) % run_info.size()].formation_index)];
}

std::unique_ptr<PlayLibrary> parse_play_library(const std::string& formations_json, const std::string& library_json)
{
    auto lib = std::make_unique<PlayLibrary>();
    std::vector<std::string> problems;
    pj::Value fdoc, ldoc;
    try {
        fdoc = pj::parse(formations_json);
    } catch (const std::exception& e) {
        problems.push_back(std::string("formations.json does not parse: ") + e.what());
    }
    try {
        ldoc = pj::parse(library_json);
    } catch (const std::exception& e) {
        problems.push_back(std::string("library.json does not parse: ") + e.what());
    }
    if (!problems.empty()) throw PlayDataError(join("the play library has problems:", problems));

    {
        Obj top(&fdoc, "formations.json ", problems);
        if (const auto* fl = top.list("formations", true)) {
            for (std::size_t i = 0; i < fl->size(); ++i) {
                const pj::Value* idv = (*fl)[i].find("id");
                Obj fo(&(*fl)[i], "formation[" + std::to_string(i) + "]" + (idv && idv->is_string() ? " " + idv->s : std::string()) + ": ", problems);
                Formation f;
                f.id = fo.str("id", "", true);
                f.name = fo.str("name", "", true);
                if (const pj::Value* sp = fo.get("spots")) {
                    Obj so(sp, fo.sub("spots"), problems);
                    constexpr const char* kSpotNames[kPlaySlots] = {"left_outside", "left_slot", "right_slot", "right_outside", "back"};
                    for (int s = 0; s < kPlaySlots; ++s) f.spots[std::size_t(s)] = read_spot(so, kSpotNames[s]);
                } else {
                    fo.problem("spots", "missing (where each eligible lines up)");
                }
                f.inline_te = read_spot(fo, "inline_te");
                f.second_te = read_spot(fo, "second_te");
                f.fullback = read_spot(fo, "fullback");
                f.wing = read_spot(fo, "wing");
                lib->formations.push_back(f);
            }
        }
    }
    {
        Obj top(&ldoc, "library.json ", problems);
        if (const auto* pl = top.list("pass", true))
            for (std::size_t i = 0; i < pl->size(); ++i) read_pass((*pl)[i], i, *lib, problems);
        if (const auto* rl = top.list("run", true))
            for (std::size_t i = 0; i < rl->size(); ++i) read_run((*rl)[i], i, *lib, problems);
    }
    // Resolve each play's formation.
    auto resolve = [&](std::vector<PlayInfo>& infos, const char* what) {
        for (std::size_t i = 0; i < infos.size(); ++i) {
            PlayInfo& info = infos[i];
            for (std::size_t f = 0; f < lib->formations.size(); ++f)
                if (lib->formations[f].id == info.formation) info.formation_index = int(f);
            if (info.formation_index < 0)
                problems.push_back(std::string(what) + "[" + std::to_string(i) + "] " + info.id + ": formation: unknown \"" + info.formation +
                                   "\" (not in formations.json)");
        }
    };
    resolve(lib->pass_info, "pass");
    resolve(lib->run_info, "run");
    if (!problems.empty()) throw PlayDataError(join("the play library has problems:", problems));
    return lib;
}

std::unique_ptr<PlayLibrary> load_play_library(const std::string& data_dir)
{
    const std::string base = data_dir.empty() ? std::string("plays/") : data_dir + "/plays/";
    return parse_play_library(read_file(base + "formations.json"), read_file(base + "library.json"));
}

// ---------------------------------------------------------------------------------------------
// The checker.

PlayCheck check_play_library(const PlayLibrary& lib)
{
    PlayCheck out;
    auto err = [&](const std::string& who, const std::string& what) { out.errors.push_back(who + ": " + what); };
    auto note = [&](const std::string& who, const std::string& what) { out.notes.push_back(who + ": " + what); };
    auto valid_slot = [](int s) { return s >= 0 && s < kPlaySlots; };

    // Formations: legal in every personnel the sim lines up (seven on the line, the line's ends eligible, nobody past
    // the ball, the back in the backfield).
    std::vector<std::string> fids;
    for (const Formation& f : lib.formations) {
        const std::string who = "formation " + f.id;
        if (std::find(fids.begin(), fids.end(), f.id) != fids.end()) err(who, "id used twice");
        fids.push_back(f.id);
        for (int pers : kPersonnel) {
            for (int te_side : {1, -1}) {
                // Who stands where in this personnel (as PassPlay lines them up).
                std::array<Vec2, kPlaySlots> p = f.spots;
                auto side = [&](Vec2 v) { return Vec2{v.x, te_side > 0 ? v.y : -v.y}; };
                const int te = pers >= 11 ? (te_side > 0 ? 1 : 2) : -1;
                if (te >= 0) p[std::size_t(te)] = side(f.inline_te);
                if (pers == 12 || pers == 13) p[std::size_t(3 - te)] = side(f.second_te);
                if (pers == 21 || pers == 22) p[std::size_t(3 - te)] = side(f.fullback);
                if (pers == 13 || pers == 22) p[std::size_t(te_side > 0 ? 0 : 3)] = side(f.wing);
                const std::string in = " (personnel " + std::to_string(pers) + (te >= 0 ? (te_side > 0 ? ", tight end left" : ", tight end right") : "") + ")";
                int on_line = 5; // the five linemen, 0.6 yd off the ball
                Scalar left_end = Scalar(2.8), right_end = Scalar(-2.8);
                bool left_eligible = false, right_eligible = false;
                for (int s = 0; s < kPlaySlots; ++s) {
                    const Vec2 v = p[std::size_t(s)];
                    if (v.x > 0) err(who, std::string(kSlotNames[s]) + " lines up past the ball" + in);
                    if (v.x < Scalar(-0.75)) continue;
                    ++on_line;
                    if (v.y > left_end) left_end = v.y, left_eligible = true;
                    if (v.y < right_end) right_end = v.y, right_eligible = true;
                }
                if (on_line < 7) err(who, std::to_string(on_line) + " on the line, needs seven" + in);
                if (!left_eligible || !right_eligible) err(who, "an end of the line is a lineman (covered: no eligible on that end)" + in);
                if (p[4].x > Scalar(-1)) err(who, "the back is not in the backfield" + in);
            }
        }
    }

    std::vector<std::string> ids;
    auto common = [&](const PlayInfo& info, const std::string& who) {
        if (info.id.empty()) err(who, "no id");
        if (std::find(ids.begin(), ids.end(), info.id) != ids.end()) err(who, "id \"" + info.id + "\" used twice");
        ids.push_back(info.id);
        if (info.family.empty()) err(who, "no concept family");
        if (info.formation_index < 0) err(who, "formation \"" + info.formation + "\" unknown");
        for (int p : info.personnel)
            if (std::find(std::begin(kPersonnel), std::end(kPersonnel), p) == std::end(kPersonnel))
                err(who, "personnel " + std::to_string(p) + " is not one the sim lines up (10, 11, 12, 13, 21, 22)");
        if (!info.motion.type.empty() && !valid_slot(info.motion.who)) err(who, "motion: who moves?");
        if (info.motion.who == 4 && info.motion.type == "jet") note(who, "jet motion by the back");
        if (!info.second.play.empty()) {
            if (info.second.play == info.id) err(who, "second play is itself");
            else if (lib.pass_index(info.second.play) < 0 && lib.run_index(info.second.play) < 0)
                err(who, "second play \"" + info.second.play + "\" is not in the library");
        }
    };

    for (std::size_t i = 0; i < lib.pass.size(); ++i) {
        const PassConcept& c = lib.pass[i];
        const PlayInfo& info = lib.pass_info[i];
        const std::string who = "pass " + info.id + " (" + c.name + ")";
        common(info, who);
        if (!c.name || !*c.name) err(who, "no name");
        // Every eligible assigned.
        for (int s = 0; s < kPlaySlots; ++s)
            if (info.assignments[std::size_t(s)].route < 0) err(who, std::string(kSlotNames[s]) + " has no route");
        // A play's depth (Routes Bible: any route with a stem, break or level; typical ranges below, outside them a
        // note - a play may go there). The back's routes count from his alignment, not the line, so his depth waits
        // for that conversion.
        for (int s = 0; s < kPlaySlots; ++s) {
            const PlayAssignment& pa = info.assignments[std::size_t(s)];
            const double d = pa.depth;
            if (d == 0) continue;
            const Route rt = c.routes[s];
            const std::string slot = kSlotNames[s];
            if (d < 0) err(who, slot + "'s depth is below the line");
            else if (s == 4) err(who, "the back's depth isn't built yet (his routes count from where he lines up, not the line)");
            else if (route_typical_depth(rt) <= 0) err(who, slot + " sets a depth for the " + to_string(rt) + ", which has none to set");
            else {
                const DepthRange g = typical_range(rt);
                if (d < g.lo || d > g.hi)
                    note(who, slot + "'s " + to_string(rt) + " at " + std::to_string(d) + " yd (typically " + std::to_string(int(g.lo)) + "-" +
                                  std::to_string(int(g.hi)) + ")");
            }
        }
        // Named variants and drawn options (Routes Bible): the play data takes them. Built: "sit" on a drag, dig or deep
        // dig and "recheck" on any route (audit F6: the decisions gated behind a drawn option); the rest not yet.
        for (int s = 0; s < kPlaySlots; ++s) {
            const PlayAssignment& pa = info.assignments[std::size_t(s)];
            if (!pa.variant.empty())
                err(who, std::string(kSlotNames[s]) + "'s variant \"" + pa.variant + "\" isn't built yet");
            if (c.routes[s] != Route::Option)
                for (const std::string& o : pa.option_branches) {
                    const bool sits = c.routes[s] == Route::Drag || c.routes[s] == Route::Dig || c.routes[s] == Route::DeepDig;
                    if ((o == "sit" && sits) || o == "recheck") continue;
                    err(who, std::string(kSlotNames[s]) + "'s drawn option \"" + o + "\" isn't built yet");
                }
        }
        for (int s = 0; s < 4; ++s)
            if (c.routes[s] == Route::Screen || c.routes[s] == Route::Swing)
                err(who, std::string(kSlotNames[s]) + " runs the back's " + to_string(c.routes[s]) + " (only the back runs it)");
        // The route a read slot names, read from either side (a "look" read starts on either; slots mirror).
        auto route_at = [&](int slot, int read_side) {
            if (slot == 4) return c.routes[4];
            return c.routes[read_side > 0 ? slot : 3 - slot];
        };
        std::vector<int> sides;
        if (c.te_concept || c.side == 0) sides = {1, -1};
        else sides = {c.side};
        auto catchable = [&](int slot) {
            for (int sd : sides)
                if (route_at(slot, sd) == Route::Stalk) return false;
            return true;
        };
        if (c.te_concept && c.side != 0) err(who, "a tight-end play reads from his side: its read side must be \"look\"");
        // The read order (the classic QB's progression) covers every eligible once.
        {
            std::array<int, kPlaySlots> seen{};
            for (int s : c.progression)
                if (valid_slot(s)) ++seen[std::size_t(s)];
            for (int s = 0; s < kPlaySlots; ++s)
                if (seen[std::size_t(s)] != 1) err(who, std::string("read order: ") + kSlotNames[s] + (seen[std::size_t(s)] ? " named twice" : " missing"));
        }
        if (c.read_at <= 0) err(who, "read_at must be after the snap");
        if (c.set_time < 0) err(who, "set_time can't be negative");
        if (c.fake < 0) err(who, "play-action fake can't be negative");
        if (c.boot && c.fake <= 0) err(who, "a bootleg needs its fake");
        if (c.te_route >= 0 && static_cast<Route>(c.te_route) == Route::Screen) err(who, "the in-line tight end can't run the back's screen");
        // The read engine's steps.
        if (c.step_count < 1) err(who, "the read has no steps");
        std::array<bool, kPlaySlots> looked{};
        for (int k = 0; k < c.step_count; ++k) {
            const ReadStep& st = c.steps[std::size_t(k)];
            const std::string sw = who + " step " + std::to_string(k + 1);
            const bool two = st.type != ReadType::Progression && st.type != ReadType::Seam;
            if (!valid_slot(st.a)) err(sw, "no receiver a");
            else looked[std::size_t(st.a)] = true;
            if (two && !valid_slot(st.b)) err(sw, "this read type picks between two receivers: b is missing");
            if (!two && st.b >= 0) err(sw, "this read type looks at one receiver: b should be empty");
            if (valid_slot(st.b)) looked[std::size_t(st.b)] = true;
            if (st.a >= 0 && st.a == st.b) err(sw, "a and b are the same receiver");
            if (st.default_to >= 0 && st.default_to != st.a && st.default_to != st.b) err(sw, "the default is neither a nor b");
            if (st.open_a > st.close || (valid_slot(st.b) && st.open_b > st.close)) err(sw, "a receiver opens after the step closes");
            if (st.commit <= 0 || st.close <= 0) err(sw, "commit and close must be after the snap");
            if (k > 0 && st.close < c.steps[std::size_t(k - 1)].close && st.branch == c.steps[std::size_t(k - 1)].branch)
                note(sw, "closes before the step before it");
            for (int s : {st.a, st.b})
                if (valid_slot(s) && !catchable(s)) err(sw, std::string(kSlotNames[s]) + " is blocking (stalk), not a receiver");
            if ((st.key == ReadKey::None) != (st.type == ReadType::Progression || st.type == ReadType::Seam || st.type == ReadType::Iso ||
                                              st.type == ReadType::GoRoute))
                note(sw, std::string("read type ") + kReadTypes[int(st.type)] + " with key " + kReadKeys[int(st.key)]);
        }
        for (int s : c.checkdown) {
            if (s < 0) continue;
            if (!valid_slot(s)) err(who, "checkdown: bad receiver");
            else if (!catchable(s)) err(who, std::string("checkdown: ") + kSlotNames[s] + " is blocking");
            else looked[std::size_t(s)] = true;
        }
        if (c.checkdown[0] >= 0 && c.checkdown_from <= 0) err(who, "checkdown_from: when the checkdowns open");
        // Read covering the routes: a route nobody in the read looks at is a decoy (worth a note, not an error).
        for (int s = 0; s < kPlaySlots; ++s)
            if (!looked[std::size_t(s)] && catchable(s))
                note(who, std::string("the read never looks at ") + kSlotNames[s] + " (" + to_string(route_at(s, sides[0])) + "): a decoy?");
        for (int s : info.hot)
            if (!catchable(s)) err(who, std::string("hot route: ") + kSlotNames[s] + " is blocking");
        for (int s : info.sight)
            if (!catchable(s)) err(who, std::string("sight route: ") + kSlotNames[s] + " is blocking");
    }

    Scalar total = 0;
    bool dive = false;
    for (std::size_t i = 0; i < lib.run.size(); ++i) {
        const RunConcept& r = lib.run[i];
        const PlayInfo& info = lib.run_info[i];
        const std::string who = "run " + info.id + " (" + r.name + ")";
        common(info, who);
        if (!r.name || !*r.name) err(who, "no name");
        if (r.mesh_time <= 0) err(who, "the mesh must be after the snap");
        if (r.weight < 0) err(who, "weight can't be negative");
        if (r.hole_y == 0) err(who, "the hole must be to one side (+ left, - right)");
        total += r.weight;
        if (r.scheme == RunScheme::Dive) dive = true;
        // Its mirror (the run checks flip a run to the other side).
        bool mirrored = false;
        for (const RunConcept& m : lib.run)
            if (&m != &r && m.scheme == r.scheme && m.hole_y == -r.hole_y) mirrored = true;
        if (!mirrored && r.scheme != RunScheme::Dive) note(who, "no mirror (the same scheme to the other side): a run check can't flip it");
        for (int s = 0; s < kPlaySlots; ++s)
            if (info.assignments[std::size_t(s)].route >= 0 && s == 4) err(who, "the back carries the ball: no route");
    }
    if (lib.pass.empty()) err("library", "no pass plays");
    if (lib.run.empty()) err("library", "no runs");
    if (!lib.run.empty() && total <= 0) err("library", "the runs' weights add up to nothing");
    if (!dive && !lib.run.empty()) note("library", "no dive: the QB sneak runs a dive");
    // Every play id the sim's code names must be in the library (the tests name theirs through play_ids.h, which fails on
    // an unknown id).
    for (const char* id : kSimNamedPass)
        if (lib.pass_index(id) < 0) err("library", std::string("the sim names pass play \"") + id + "\", which is not in the library");
    // Fallback until the play caller names plays by id (the play-calling work, #97): game.cpp still picks pass plays by
    // their place in the list, so the plays it calls must stay where they are. Remove with that change.
    if (kCallerPicksByPlace)
        for (std::size_t i = 0; i < std::size(kSimNamedPass); ++i)
            if (i >= lib.pass_info.size() || lib.pass_info[i].id != kSimNamedPass[i])
                err("library", "pass play " + std::to_string(i) + " must be \"" + kSimNamedPass[i] + "\" (the play caller still picks it by its place)");
    return out;
}

// ---------------------------------------------------------------------------------------------

bool set_play_data_dir(const std::string& dir)
{
    std::lock_guard<std::mutex> lock(g_dir_mutex);
    if (g_loaded.load()) return false;
    dir_store() = dir;
    return true;
}

std::string play_data_dir()
{
    std::lock_guard<std::mutex> lock(g_dir_mutex);
    return dir_store();
}

const PlayLibrary& play_library()
{
    static const std::unique_ptr<PlayLibrary> lib = [] {
        std::unique_ptr<PlayLibrary> l = load_play_library(play_data_dir());
        const PlayCheck c = check_play_library(*l);
        if (!c.errors.empty()) throw PlayDataError(join("the play library fails the checker:", c.errors));
        g_loaded = true;
        return l;
    }();
    return *lib;
}

const std::vector<PassConcept>& playbook() { return play_library().pass; }
const std::vector<RunConcept>& run_book() { return play_library().run; }

} // namespace fsim
