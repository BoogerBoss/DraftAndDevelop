#pragma once

// League moves and news (#10 sections 2-7; AV8). Every transaction carries its reason (a code from
// data/ai/reasons.json), who decided it, the philosophy lean that tipped it and a public line in words. News is a
// view of what happened, judged on PUBLIC profile (contract, honours, starting role, draft round), never true
// ratings, in three tiers (headline / feed / log) with rollups for small moves. Rumours leak from real AI activity with a
// likelihood word. The media's power rankings come from public facts. Settings: ai/reasons.json, story.json `news`.

#include <string>
#include <vector>

#include "footballmgmt/world.h"

namespace fmgmt {

// A player's public profile (0 ..): contract share of the cap, honours, last season's starting role, draft round for
// rookies. Never his ratings.
double public_profile(const World& w, const Player& p);
// Fills a new transaction's reason, decider, lean and line (World::log_tx calls it).
void describe_transaction(const World& w, Transaction& t);
// Rumours (#10 section 6): a real activity leaks with this chance; the word comes from the likelihood ladder.
void add_rumour(World& w, const std::string& team, const std::string& playerId, const std::string& kind, double chance, const std::string& text, const std::string& otherTeam = "");
// Weekly: shopped players (surplus), cut candidates (dead weight) may leak.
void rumour_week(World& w);
// After each regular-season week: the media's power rankings (#10 section 7).
void power_rankings_week(World& w, int week);

} // namespace fmgmt
