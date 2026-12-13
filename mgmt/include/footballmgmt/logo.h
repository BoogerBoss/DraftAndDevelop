#pragma once

// M7 team logos: a team's mark (data/league/logos.json, two-color placeholder SVGs) in its own colors, drawn to a
// small RGBA picture by management itself, so the prototype and Unreal show the same logo without an SVG library or
// imported textures. The marks use a small part of SVG (rect, circle, path with M L H V Q C A Z, fill, stroke); the
// drawer reads only that.

#include <cstdint>
#include <string>
#include <vector>

namespace fmgmt {

class World;
struct League;

// A logo as the pages carry it: "<logo id>|#primary|#secondary" ("" = none). Plain text, so a page cell or a view
// struct can name a logo without the World.
std::string logo_key(const League& L, const std::string& teamId);
std::string logo_key(const World& w, const std::string& teamId);
std::string logo_key(const std::string& logoId, const std::string& primary, const std::string& secondary);

struct LogoImage {
    int size = 0;                 // square: size x size pixels
    std::vector<std::uint8_t> rgba; // straight alpha, rows top to bottom; empty = unknown logo
};

// The logo drawn at `px` pixels (4..512), cached by key and size (thread-safe). dataDir "" = the default data folder.
LogoImage logo_image(const std::string& dataDir, const std::string& key, int px);

// The drawer itself, for tests: one SVG (colors already filled in) at px pixels. Unknown elements are skipped.
LogoImage rasterize_svg(const std::string& svg, int px);

} // namespace fmgmt
