#pragma once

#include <map>
#include <string>

#include "footballmgmt/data.h"

// Builds the self-contained report viewer (docs/reports/index.html): template + CSS + JS + every JSON
// document as <script type="application/json" id="data-..."> blocks. Same three marker replacements as
// tools/league/viewer/build_viewer.py (/*@@CSS@@*/, //@@JS@@, <!--@@DATA@@-->), done here in C++ so the
// report tool needs no Python.
namespace freport {

// Returns the size written, or throws std::runtime_error.
std::size_t build_viewer(const std::string& viewerDir, const std::map<std::string, fmgmt::OJson>& files, const std::string& outHtml);

} // namespace freport
