#pragma once
// #46: a step timer for the day loop. Off unless FMGMT_PROFILE is set (or prof::enable()); when off, mark() is a bool
// check. It only reads the clock and never feeds anything back, so results stay deterministic either way.
// mark("x") closes the running step (its wall time is charged to it) and starts "x".
#include <iosfwd>
#include <string>

namespace fmgmt::prof {

bool on();
void enable(bool v = true);
void mark(const std::string& label);
void mark(const char* label);
// The table: each step's total seconds, calls, share of the timed total, sorted by time.
void report(std::ostream& os, int top = 60);

// Times a block as its own step and goes back to the step that was running before.
struct Scope {
    explicit Scope(const char* label);
    ~Scope();
    std::string prev;
    bool active;
};

// A function's own timer (inclusive of what it calls): a static Site per function, two clock reads a call when on.
struct Site {
    explicit Site(const char* name);
    const char* name;
    double secs = 0;
    long long n = 0;
    int depth = 0; // recursion: only the outermost call is timed
};
struct Leaf {
    explicit Leaf(Site& s);
    ~Leaf();
    Site* site;
    long long t0;
};

} // namespace fmgmt::prof
