// #46: the day loop's step timer (prof.h).
#include "footballmgmt/prof.h"

#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <ostream>
#include <vector>

namespace fmgmt::prof {
namespace {
using Clock = std::chrono::steady_clock;
struct Acc {
    double secs = 0;
    long long n = 0;
};
struct State {
    bool on = std::getenv("FMGMT_PROFILE") != nullptr;
    std::string current;
    Clock::time_point since = Clock::now();
    std::map<std::string, Acc> acc;
};
State& S()
{
    static State s;
    return s;
}
std::vector<Site*>& sites()
{
    static std::vector<Site*> v;
    return v;
}
long long ticks() { return std::chrono::duration_cast<std::chrono::nanoseconds>(Clock::now().time_since_epoch()).count(); }
} // namespace

bool on() { return S().on; }
void enable(bool v)
{
    S().on = v;
    S().since = Clock::now();
}

void mark(const std::string& label)
{
    State& s = S();
    if (!s.on) return;
    const auto now = Clock::now();
    if (!s.current.empty()) {
        Acc& a = s.acc[s.current];
        a.secs += std::chrono::duration<double>(now - s.since).count();
        ++a.n;
    }
    s.current = label;
    s.since = now;
}
void mark(const char* label)
{
    if (S().on) mark(std::string(label));
}

Scope::Scope(const char* label) : active(S().on)
{
    if (!active) return;
    prev = S().current;
    mark(label);
}
Scope::~Scope()
{
    if (active) mark(prev);
}

Site::Site(const char* nm) : name(nm) { sites().push_back(this); }
Leaf::Leaf(Site& s) : site(nullptr), t0(0)
{
    if (!S().on) return;
    if (s.depth++ == 0) { // only the outermost call of a recursion is timed
        site = &s;
        t0 = ticks();
    } else
        site = reinterpret_cast<Site*>(reinterpret_cast<std::uintptr_t>(&s) | 1u); // nested: only the depth to undo
}
Leaf::~Leaf()
{
    if (!site) return;
    const auto bits = reinterpret_cast<std::uintptr_t>(site);
    Site* s = reinterpret_cast<Site*>(bits & ~std::uintptr_t(1));
    --s->depth;
    if (bits & 1u) return;
    s->secs += static_cast<double>(ticks() - t0) / 1e9;
    ++s->n;
}

void report(std::ostream& os, int top)
{
    State& s = S();
    if (!s.on) return;
    mark(""); // close the running step
    std::vector<std::pair<std::string, Acc>> v(s.acc.begin(), s.acc.end());
    std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.second.secs > b.second.secs; });
    double total = 0;
    for (const auto& [k, a] : v) total += a.secs;
    char buf[256];
    std::snprintf(buf, sizeof buf, "#46 profile: %.1f s timed\n%-40s %10s %6s %10s %12s\n", total, "step", "seconds", "share", "calls", "ms a call");
    os << buf;
    int i = 0;
    for (const auto& [k, a] : v) {
        if (i++ >= top) break;
        std::snprintf(buf, sizeof buf, "%-40s %10.1f %5.1f%% %10lld %12.3f\n", k.c_str(), a.secs, total > 0 ? 100 * a.secs / total : 0.0, a.n,
                      a.n ? 1000 * a.secs / a.n : 0.0);
        os << buf;
    }
    std::vector<Site*> f = sites();
    std::sort(f.begin(), f.end(), [](const Site* a, const Site* b) { return a->secs > b->secs; });
    os << "functions (inclusive of what they call):\n";
    for (const Site* x : f) {
        std::snprintf(buf, sizeof buf, "%-40s %10.1f %5.1f%% %10lld %12.4f\n", x->name, x->secs, total > 0 ? 100 * x->secs / total : 0.0, x->n,
                      x->n ? 1000 * x->secs / x->n : 0.0);
        os << buf;
    }
}

} // namespace fmgmt::prof
