#pragma once

// AV9: the soak's records for #9 AI valuation and #10 league moves and news (World::avStats, per season) and the
// report the soak checks read (franchise_soak.cpp, groups "ai" and "league"). Set FMGMT_AVDIAG=1 to print each top-10
// premium player who reaches free agency (with his last year of moves) and the scripted hauls by GM to stderr.

#include "footballmgmt/trades.h"
#include "footballmgmt/world.h"

namespace fmgmt {

void av_on_trade(World& w, const TradeProposal& t, bool starFloorBroken); // every executed trade: deadline day, the star floor, young stars
void av_week(World& w, int week);                     // after each regular week: value vs truth, scripted hauls, sellers
void av_fa_day(World& w, int faDay);                  // free agency day 0 (top-10 reaching it, room) and day 21 (asks)
void av_season_end(World& w);                         // signings near the minimum, report bends, reasons, in-season adds
void av_headline(World& w, const Player* p);          // a headline in season (and whether its player is low profile)
void av_double_fill(World& w);                        // a need filled twice in a week
Json av_report(const World& w);

} // namespace fmgmt
