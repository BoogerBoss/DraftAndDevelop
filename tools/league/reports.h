#pragma once

#include <string>

#include "footballmgmt/season.h"

// Markdown / CSV reports for Rob (docs/reports/). Plain tables, no code knowledge needed.
namespace freport {

// Writes text to a file (creating folders), UTF-8, "\n" line ends. Returns false on failure.
bool write_file(const std::string& path, const std::string& text);

// Season: standings by division with the tiebreaker notes, playoff seeds and why, the bracket, and a
// short schedule check. Also writes standings.csv and schedule.csv next to it.
void write_season_report(const std::string& outDir, const fmgmt::League& L, const fmgmt::SeasonResult& s, std::uint64_t seed);

} // namespace freport
