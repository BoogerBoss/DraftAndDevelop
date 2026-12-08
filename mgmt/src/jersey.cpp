#include "footballmgmt/jersey.h"

#include <algorithm>
#include <set>
#include <vector>

#include "footballmgmt/rng.h"
#include "footballmgmt/world.h"

namespace fmgmt {

namespace {

// The rules' range key for a man: his group, the defensive backs together, the specialists by position.
std::string range_key(const Player& p)
{
    if (p.group == "CB" || p.group == "S") return "DB";
    if (p.group == "FB") return "RB";
    if (p.group == "ST") return p.position == "K" || p.position == "P" ? p.position : std::string("LB"); // (a long snapper: the 40s and 50s)
    return p.group;
}

} // namespace

std::map<std::string, int> jersey_numbers(const World& w, const std::string& teamId)
{
    std::vector<const Player*> men;
    for (Status s : {Status::Roster, Status::Reserve, Status::PracticeSquad})
        for (const Player* p : w.on_team(teamId, s)) men.push_back(p);
    // the longest-serving man picks first (then the longest in the league, then by id: stable)
    std::sort(men.begin(), men.end(), [](const Player* a, const Player* b) {
        if (a->yearsWithTeam != b->yearsWithTeam) return a->yearsWithTeam > b->yearsWithTeam;
        if (a->yearsPro != b->yearsPro) return a->yearsPro > b->yearsPro;
        return a->id < b->id;
    });
    const auto& ranges = w.rules.roster.jerseyRanges;
    std::set<int> taken;
    std::map<std::string, int> out;
    for (const Player* p : men) {
        std::vector<int> allowed;
        auto it = ranges.find(range_key(*p));
        if (it == ranges.end()) it = ranges.find("LB");
        if (it != ranges.end())
            for (const auto& [lo, hi] : it->second)
                for (int n = lo; n <= hi; ++n) allowed.push_back(n);
        if (allowed.empty())
            for (int n = 1; n <= 99; ++n) allowed.push_back(n);
        const std::size_t start = static_cast<std::size_t>(Rng::hash("jersey/" + p->id) % allowed.size());
        for (std::size_t k = 0; k < allowed.size(); ++k) {
            const int n = allowed[(start + k) % allowed.size()];
            if (taken.insert(n).second) {
                out[p->id] = n;
                break;
            }
        }
    }
    return out;
}

} // namespace fmgmt
