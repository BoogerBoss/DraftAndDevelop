#pragma once

#include <string>

#include "footballmgmt/export.h"

// Markdown / CSV reports for Rob (docs/reports/). Plain tables, no code knowledge needed.
namespace freport {

// Writes text to a file (creating folders), UTF-8, "\n" line ends. Returns false on failure.
bool write_file(const std::string& path, const std::string& text);

// Every Markdown / CSV report of one run:
//   README.md, league.md, rules.md, season.md (+ standings.csv, schedule.csv), teams/<ID>.md,
//   staff.md, draft-class.md (+ draft-class.csv), draft-scouting.md, development.md
void write_all_reports(const std::string& outDir, const fmgmt::LeagueReport& r, const fmgmt::DataDir& dir, bool viewer);

} // namespace freport