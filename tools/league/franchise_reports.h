#pragma once

#include <string>

#include "footballmgmt/franchise_export.h"

// Markdown reports for a franchise run (Topics 3-6): docs/reports/franchise/*.md.
namespace freport {

void write_franchise_reports(const std::string& outDir, const fmgmt::World& w, const fmgmt::FranchiseRun& run);

} // namespace freport
