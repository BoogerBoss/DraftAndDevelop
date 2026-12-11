#pragma once

// #56 Players' posts (group 13; docs/design/proposals/56-players-posts.md; data story/posts.json).
//
// A post is the public face of something that already happened: his own move (signed, drafted, traded, cut,
// extended), a teammate's move (a friend traded or cut, a big signing), results (a big win, the title, a playoff
// exit), an award, his role (promoted, benched, back from injury), a #6 public break (the break itself, shown as a
// post), a friend in free agency ("come home"), a fine a high-ego player complains about. The media trait sets how
// often he posts; morale, ego and his ties set the tone. Posts don't move morale (the event already did). Small effects
// through existing channels only: cryptic / negative posts are #63 public hints, praise is a small Good tie reason, a
// star's posts nudge fan confidence (MG32), big ones reach the headlines. Q6: the social media line (Open, Careful,
// Locked down) in the code of conduct. The same rules for every team. State: World::social.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// One post's request. `force` skips the odds (a #6 break, community work); `tone` "" = from his morale, ego and ties.
struct PostSpec {
    std::string playerId, team, trigger, cause;
    std::string about; // a teammate, coach or friend named ({friend} / {new})
    std::string old;   // the team he left ({old})
    std::string tone;
    bool force = false;
};
// Makes the post (or not: odds, or a tone his trigger has no words for). Returns it, or null when he stays quiet.
const Post* make_post(World& w, const PostSpec& s);

// Daily: the day's transactions (moves, awards, returns, #6 breaks, fines), and each Monday a friend in free agency.
void posts_daily(World& w);
// After a team's game week: a big win, role changes, the social line's standing reasons.
void posts_week(World& w, const std::string& team);
// The season's end: the champions and the playoff exits.
void posts_season_end(World& w);

// Q6 the social media line: open | careful | locked ("careful" when unset). Set before the season (it is announced at
// camp and holds for the season): "" or why not.
std::string social_line(const World& w, const std::string& team);
std::string set_social_line(World& w, const std::string& team, const std::string& line);
std::string social_line_label(const World& w, const std::string& line);

// MG32 hook: a small nudge on a team's fan confidence (every fan type's satisfaction; the fans approval with the
// business layer off). Posts and community work use it; soak-counted.
void fan_nudge(World& w, const std::string& team, double by);

// The feeds, newest first: News -> Posts ("" team = the league; else posts about that team), and a player's page.
std::vector<const Post*> posts_feed(const World& w, const std::string& team, std::size_t max = 100);
std::vector<const Post*> player_posts(const World& w, const std::string& playerId, std::size_t max = 10);

} // namespace fmgmt
