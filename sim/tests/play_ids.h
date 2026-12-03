#pragma once
// Tests name plays by their id in data/plays/library.json (#138), never by their place in the list: a play can move or
// a new one go in anywhere and every test still runs the play it means. An unknown id throws (the test fails with it).

#include <initializer_list>
#include <stdexcept>
#include <string>
#include <vector>

#include "footballsim/playbook.h"

// A pass play's index in playbook(), by id.
inline int play_id(const char* id)
{
    const int i = fsim::play_library().pass_index(id);
    if (i < 0) throw std::runtime_error(std::string("no pass play \"") + id + "\" in the play library");
    return i;
}

// A designed run's index in run_book(), by id.
inline int run_id(const char* id)
{
    const int i = fsim::play_library().run_index(id);
    if (i < 0) throw std::runtime_error(std::string("no run \"") + id + "\" in the play library");
    return i;
}

// Several plays' indices, by id (for loops over a set of plays).
inline std::vector<int> play_ids(std::initializer_list<const char*> ids)
{
    std::vector<int> out;
    for (const char* id : ids) out.push_back(play_id(id));
    return out;
}

// The k-th of a list of plays, cycling (k % the list's size).
inline int play_of(std::initializer_list<const char*> ids, int k)
{
    return play_id(ids.begin()[static_cast<std::size_t>(k) % ids.size()]);
}

// Whether index play is one of these plays.
inline bool is_play(int play, std::initializer_list<const char*> ids)
{
    for (const char* id : ids)
        if (play == play_id(id)) return true;
    return false;
}
