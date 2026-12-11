#pragma once

// #118 news filters and search (docs/design/proposals/118-news-filters.md, approved 2026-12-01; data
// story/news_groups.json). Your view of the news; nothing in the league reads it.
//   1. One type list, grouped: #10's types as ten groups (Trades; Signings and contracts; Cuts and waivers; Injuries;
//      Draft; Staff; Discipline; Business and facilities; Voices; Results and awards), each with its kinds inside.
//      Every kind pushed into the feed (World::news) and every rumour kind ("rumour:<kind>", with #63's likelihood
//      word; a rumour sits with its topic) is in one group; a kind not listed yet is placed by its name, else the
//      fallback group, so the list grows without losing anything.
//   2. Beside team, "my division" and "my shortlists": "Following" (#101), only news about people and teams you follow.
//   3. Filters are remembered between visits (World::newsPrefs, journalled by the session), with Reset.
//   4. "Keep out of my headlines": muted groups still fill the feed, but take no slot on the Home card, the Monday
//      recap or tickers. Your own team's news is never muted.
//   5. Search: one box over the news, the Transaction log (public rows) and History (people, teams, seasons), results
//      grouped (people, teams, news, transactions, seasons). Public information only.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

struct NewsGroup {
    std::string id, label;
    std::vector<std::string> kinds;
};
std::vector<NewsGroup> news_groups(const World& w);
// The group a news kind (or "rumour:<kind>") sits in: listed, else by its name's start, else the fallback.
std::string news_group_of(const World& w, const std::string& kind);

struct NewsRow {
    int day = 0;
    std::string team, kind, group, playerId, headline, tier;
    std::string word;     // a rumour's likelihood word
    bool rumour = false;
};
// The feed through your filters, newest first (the news and the rumours together).
std::vector<NewsRow> news_feed(const World& w, const NewsPrefs& prefs, std::size_t max = 400);
// Does an item pass the filters (not muting)?
bool news_passes(const World& w, const NewsPrefs& prefs, const NewsRow& row);
// The headline spots (Home card, recap, tickers): headline-tier items since `sinceDay`, newest first, muted groups out
// (never your own team's).
std::vector<NewsRow> headline_news(const World& w, const NewsPrefs& prefs, int sinceDay, std::size_t max);

// Set (validated: known group ids, kinds and team) or reset (filters cleared; the headline muting is its own setting
// and stays).
std::string set_news_prefs(World& w, const NewsPrefs& prefs);
void reset_news_filters(World& w);
std::string set_headline_mute(World& w, const std::vector<std::string>& groups);

struct SearchHit {
    std::string group;     // people | teams | news | transactions | seasons
    std::string id;        // a person, team or player id ("" for a line)
    std::string text;
    int day = -1;
};
std::vector<SearchHit> news_search(const World& w, const std::string& query, const std::string& viewer);

} // namespace fmgmt
