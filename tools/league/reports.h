#pragma once

#include <string>

#include "footballmgmt/generator.h"
#include "footballmgmt/season.h"
#include "footballmgmt/soak.h"

// Markdown / CSV reports for Rob (docs/reports/). Plain tables, no code knowledge needed.
namespace freport {

// Writes text to a file (creating folders), UTF-8, "\n" line ends. Returns false on failure.
bool write_file(const std::string& path, const std::string& text);

// Season: standings by division with the tiebreaker notes, playoff seeds and why, the bracket, and a
// short schedule check. Also writes standings.csv and schedule.csv next to it.
void write_season_report(const std::string& outDir, const fmgmt::League& L, const fmgmt::SeasonResult& s, std::uint64_t seed);

// Draft class: size, mix of positions and (hidden) prospect types, guardrail checks, and the class
// ranked by true overall. Also writes draft-class.csv with every prospect.
void write_draft_report(const std::string& outDir, const fmgmt::PlayerDefs& defs, const std::vector<fmgmt::Player>& cls,
                        const std::vector<fmgmt::GuardrailCheck>& checks, int draftYear, std::uint64_t seed);

// The 10-season development soak: stat-sanity checks, league numbers per season, the early-decline
// guardrail player, growth and decline by age per area, biggest risers and fallers.
void write_development_report(const std::string& outDir, const fmgmt::League& L, const fmgmt::SoakResult& r, std::uint64_t seed);

} // namespace freport
