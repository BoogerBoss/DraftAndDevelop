#pragma once
// The play library as data (#138; rulebook 44). The plays live in data/plays/ (library.json, formations.json; format in
// data/plays/README.md); the sim loads them once, the first time a play is asked for, and playbook() / run_book()
// (passplay.h) are the loaded library. Loading is deterministic: plays keep their file order, nothing depends on the
// wall clock or hash order.
//
// A play carries more than the sim plays today (motion, a play-action look, protection, hot and sight routes, a second
// play, situation and false-key tags, the line's blocks): those fields are read and checked, and stay empty until the
// milestones that use them (#129-#136).

#include "footballsim/passplay.h"

#include <array>
#include <deque>
#include <memory>
#include <stdexcept>
#include <string>
#include <string_view>
#include <vector>

namespace fsim {

// The five eligibles by slot (as the read steps count them): #1 on the side, #2 there, #2 away, #1 away, the back.
inline constexpr int kPlaySlots = 5;
const char* slot_name(int slot); // "outside", "slot", "slot_away", "outside_away", "back"

// A block assignment (the format's; today's plays leave them empty - the line blocks by the protection or the run
// scheme's rules). type: pass_set, run_scheme, pull, chip, release, cut, stalk.
struct PlayBlock {
    std::string type;
    std::string landmark; // a pull's or cut's target ("" none)
};

// One player's assignment: a route (Route as int, -1 none) or a block, and an option route's branches (#129).
struct PlayAssignment {
    int route = -1;
    double depth = 0; // the play's depth for the route (yd; 0 = the route's own; Routes Bible; any route route_typical_depth moves)
    std::string variant; // a named variant of the route (Routes Bible; none built yet - the checker refuses one)
    std::vector<std::string> option_branches; // drawn options (the option route's branches; others: none built yet)
    PlayBlock block;
};

// Motion or a shift (#130): type ("" none, shift, jet, orbit, across), who (a slot), snap ("set" after he sets,
// "moving" while he moves).
struct PlayMotion {
    std::string type;
    int who = -1;
    std::string snap;
};

// A two-play call (#130): the other play's id and when it's the one run.
struct SecondPlay {
    std::string play;
    std::string trigger;
};

// Everything in a play's entry beyond what PassConcept / RunConcept carry.
struct PlayInfo {
    std::string id;
    std::string family;   // the concept family (tag)
    std::string formation;
    int formation_index = -1;
    std::vector<int> personnel; // the personnel it is called from (empty = any)
    std::array<PlayAssignment, kPlaySlots> assignments{}; // the eligibles (a pass play's routes are also in the concept)
    std::array<PlayBlock, 5> line{};                      // LT, LG, C, RG, RT
    std::string protection;                               // "" = the call's (today's: always)
    PlayMotion motion;
    std::string pa_look;                                  // #131: hard, soft, boot, naked ("" none)
    std::vector<int> hot, sight;                          // #136: slots
    SecondPlay second;
    std::vector<std::string> situations, false_keys;      // tags
    int line_number = 0;                                  // where it starts in library.json
};

// A formation: where each eligible lines up (yards; x depth, negative behind the line; y across, + left).
struct Formation {
    std::string id, name;
    std::array<Vec2, kPlaySlots> spots{}; // left #1, left #2, right #2, right #1, the back
    Vec2 inline_te, second_te, fullback, wing; // personnel spots with the tight end on the left (mirrored when right)
};

struct PlayDataError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

class PlayLibrary {
public:
    PlayLibrary() = default;
    PlayLibrary(const PlayLibrary&) = delete;
    PlayLibrary& operator=(const PlayLibrary&) = delete;

    std::vector<Formation> formations;
    std::vector<PassConcept> pass;
    std::vector<PlayInfo> pass_info; // same order as pass
    std::vector<RunConcept> run;
    std::vector<PlayInfo> run_info;  // same order as run

    int pass_index(std::string_view id) const; // -1 if none
    int run_index(std::string_view id) const;
    const Formation& formation_of_pass(int play) const; // by the same index rule as PassPlay (play % size)
    const Formation& formation_of_run(int run) const;

    // Owns the names and read texts the concepts point at (a deque: they never move).
    const char* keep(std::string s);

private:
    std::deque<std::string> strings_;
};

// Reads a library from its two documents (formations.json, library.json). Throws PlayDataError listing every problem
// in the files' format (bad JSON, unknown fields or names, wrong types).
std::unique_ptr<PlayLibrary> parse_play_library(const std::string& formations_json, const std::string& library_json);
// The same from a directory holding plays/formations.json and plays/library.json (the repo's data/).
std::unique_ptr<PlayLibrary> load_play_library(const std::string& data_dir);

// The playbook checker (#138 Q5): every problem with the plays themselves - a legal formation, every eligible assigned,
// the read order covering the routes, read steps that make sense, tags from the known lists, unique ids... `errors`
// make the library unplayable; `notes` are worth a look (a route no read step looks at, a run without its mirror).
struct PlayCheck {
    std::vector<std::string> errors;
    std::vector<std::string> notes;
};
PlayCheck check_play_library(const PlayLibrary& lib);

// The library the sim plays: loaded (and checked: errors throw PlayDataError) on first use from play_data_dir().
const PlayLibrary& play_library();
// The data directory (holding plays/): the repo's data/ by default (FSIM_DATA_DIR at build time). A game build sets
// its own before the first play; returns false (and changes nothing) once the library is loaded.
bool set_play_data_dir(const std::string& dir);
std::string play_data_dir();

} // namespace fsim
