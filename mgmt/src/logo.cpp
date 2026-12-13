// M7 team logos (logo.h): the placeholder marks drawn to RGBA by a small scanline filler. Every shape becomes closed
// polygons (strokes become a quad per segment and a disc per joint), each filled with 4 x 4 samples a pixel (nonzero
// winding, as SVG fills by default), and painted over the picture in document order.

#include "footballmgmt/logo.h"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <map>
#include <mutex>

#include "footballmgmt/data.h"
#include "footballmgmt/league.h"
#include "footballmgmt/world.h"

namespace fmgmt {

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr int kSS = 4; // samples per pixel along each axis

struct Pt {
    double x = 0, y = 0;
};
using Poly = std::vector<Pt>;

struct Rgba {
    std::uint8_t r = 0, g = 0, b = 0;
    bool none = true;
};

Rgba parse_colour(const std::string& v)
{
    Rgba c;
    if (v.size() == 7 && v[0] == '#') {
        const unsigned x = static_cast<unsigned>(std::strtoul(v.c_str() + 1, nullptr, 16));
        c.r = static_cast<std::uint8_t>((x >> 16) & 255);
        c.g = static_cast<std::uint8_t>((x >> 8) & 255);
        c.b = static_cast<std::uint8_t>(x & 255);
        c.none = false;
    } else if (v.size() == 4 && v[0] == '#') { // #abc
        auto h = [&](char ch) { return static_cast<std::uint8_t>(std::strtoul(std::string(2, ch).c_str(), nullptr, 16)); };
        c.r = h(v[1]);
        c.g = h(v[2]);
        c.b = h(v[3]);
        c.none = false;
    } else if (v == "white") {
        c = {255, 255, 255, false};
    } else if (v == "black") {
        c = {0, 0, 0, false};
    }
    return c;
}

// One element's attributes: name="value" pairs.
std::map<std::string, std::string> attrs(const std::string& tag)
{
    std::map<std::string, std::string> out;
    std::size_t i = 0;
    while (i < tag.size()) {
        while (i < tag.size() && !std::isalpha(static_cast<unsigned char>(tag[i]))) ++i;
        std::size_t k = i;
        while (k < tag.size() && (std::isalnum(static_cast<unsigned char>(tag[k])) || tag[k] == '-' || tag[k] == ':')) ++k;
        const std::string name = tag.substr(i, k - i);
        if (k >= tag.size() || tag[k] != '=') {
            i = k + 1;
            continue;
        }
        const char q = k + 1 < tag.size() ? tag[k + 1] : '"';
        const std::size_t end = tag.find(q, k + 2);
        if (end == std::string::npos) break;
        out[name] = tag.substr(k + 2, end - k - 2);
        i = end + 1;
    }
    return out;
}

double num(const std::map<std::string, std::string>& a, const char* k, double def = 0)
{
    auto it = a.find(k);
    return it == a.end() ? def : std::atof(it->second.c_str());
}

void add_circle(std::vector<Poly>& out, double cx, double cy, double r, int n = 48)
{
    Poly p;
    for (int i = 0; i < n; ++i) {
        const double t = 2 * kPi * i / n;
        p.push_back({cx + r * std::cos(t), cy + r * std::sin(t)});
    }
    out.push_back(std::move(p));
}

// A path's "d" as subpaths of points (curves flattened); closed[i] says whether subpath i ended with Z.
void flatten_path(const std::string& d, std::vector<Poly>& subs, std::vector<bool>& closed)
{
    std::size_t i = 0;
    auto skip = [&] {
        while (i < d.size() && (std::isspace(static_cast<unsigned char>(d[i])) || d[i] == ',')) ++i;
    };
    auto is_num_start = [&] {
        skip();
        return i < d.size() && (std::isdigit(static_cast<unsigned char>(d[i])) || d[i] == '-' || d[i] == '+' || d[i] == '.');
    };
    auto read = [&]() -> double {
        skip();
        const char* s = d.c_str() + i;
        char* e = nullptr;
        const double v = std::strtod(s, &e);
        i += static_cast<std::size_t>(e - s);
        return v;
    };
    auto read_flag = [&]() -> bool { // arc flags may be written without separators ("011")
        skip();
        const bool f = i < d.size() && d[i] == '1';
        if (i < d.size()) ++i;
        return f;
    };
    Pt cur, start;
    char cmd = 0;
    auto line_to = [&](Pt p) {
        if (subs.empty()) {
            subs.emplace_back();
            closed.push_back(false);
        }
        subs.back().push_back(p);
        cur = p;
    };
    while (true) {
        skip();
        if (i >= d.size()) break;
        if (std::isalpha(static_cast<unsigned char>(d[i]))) cmd = d[i++];
        else if (!cmd) break;
        const bool rel = std::islower(static_cast<unsigned char>(cmd)) != 0;
        const char C = static_cast<char>(std::toupper(static_cast<unsigned char>(cmd)));
        const Pt o = rel ? cur : Pt{};
        if (C == 'Z') {
            if (!closed.empty()) closed.back() = true;
            cur = start;
            cmd = 0;
            continue;
        }
        if (!is_num_start()) {
            cmd = 0;
            continue;
        }
        switch (C) {
        case 'M': {
            const double x = read(), y = read();
            subs.emplace_back();
            closed.push_back(false);
            start = {o.x + x, o.y + y};
            subs.back().push_back(start);
            cur = start;
            cmd = rel ? 'l' : 'L'; // further pairs are lines
            break;
        }
        case 'L': {
            const double x = read(), y = read();
            line_to({o.x + x, o.y + y});
            break;
        }
        case 'H': line_to({(rel ? cur.x : 0) + read(), cur.y}); break;
        case 'V': line_to({cur.x, (rel ? cur.y : 0) + read()}); break;
        case 'Q': {
            const Pt c{o.x + read(), o.y + read()};
            const Pt e{o.x + read(), o.y + read()};
            const Pt s = cur;
            for (int k = 1; k <= 16; ++k) {
                const double t = k / 16.0, u = 1 - t;
                line_to({u * u * s.x + 2 * u * t * c.x + t * t * e.x, u * u * s.y + 2 * u * t * c.y + t * t * e.y});
            }
            break;
        }
        case 'C': {
            const Pt c1{o.x + read(), o.y + read()};
            const Pt c2{o.x + read(), o.y + read()};
            const Pt e{o.x + read(), o.y + read()};
            const Pt s = cur;
            for (int k = 1; k <= 20; ++k) {
                const double t = k / 20.0, u = 1 - t;
                line_to({u * u * u * s.x + 3 * u * u * t * c1.x + 3 * u * t * t * c2.x + t * t * t * e.x,
                         u * u * u * s.y + 3 * u * u * t * c1.y + 3 * u * t * t * c2.y + t * t * t * e.y});
            }
            break;
        }
        case 'A': {
            double rx = std::fabs(read()), ry = std::fabs(read());
            const double phi = read() * kPi / 180;
            const bool large = read_flag(), sweep = read_flag();
            const Pt e{o.x + read(), o.y + read()};
            const Pt s = cur;
            if (rx < 1e-9 || ry < 1e-9) {
                line_to(e);
                break;
            }
            // endpoint to center form (SVG implementation notes F.6.5)
            const double cp = std::cos(phi), sp = std::sin(phi);
            const double dx = (s.x - e.x) / 2, dy = (s.y - e.y) / 2;
            const double x1 = cp * dx + sp * dy, y1 = -sp * dx + cp * dy;
            const double lam = x1 * x1 / (rx * rx) + y1 * y1 / (ry * ry);
            if (lam > 1) {
                rx *= std::sqrt(lam);
                ry *= std::sqrt(lam);
            }
            const double num2 = rx * rx * ry * ry - rx * rx * y1 * y1 - ry * ry * x1 * x1;
            const double den = rx * rx * y1 * y1 + ry * ry * x1 * x1;
            double k = den > 0 ? std::sqrt(std::max(0.0, num2 / den)) : 0;
            if (large == sweep) k = -k;
            const double cx1 = k * rx * y1 / ry, cy1 = -k * ry * x1 / rx;
            const double cx = cp * cx1 - sp * cy1 + (s.x + e.x) / 2, cy = sp * cx1 + cp * cy1 + (s.y + e.y) / 2;
            auto ang = [](double ux, double uy, double vx, double vy) {
                const double a = std::atan2(ux * vy - uy * vx, ux * vx + uy * vy);
                return a;
            };
            const double t1 = ang(1, 0, (x1 - cx1) / rx, (y1 - cy1) / ry);
            double dt = ang((x1 - cx1) / rx, (y1 - cy1) / ry, (-x1 - cx1) / rx, (-y1 - cy1) / ry);
            if (!sweep && dt > 0) dt -= 2 * kPi;
            if (sweep && dt < 0) dt += 2 * kPi;
            const int n = std::max(4, static_cast<int>(std::ceil(std::fabs(dt) / (2 * kPi) * 64)));
            for (int j = 1; j <= n; ++j) {
                const double t = t1 + dt * j / n;
                line_to({cx + rx * std::cos(t) * cp - ry * std::sin(t) * sp, cy + rx * std::cos(t) * sp + ry * std::sin(t) * cp});
            }
            break;
        }
        default: read(); break; // an unsupported command: skip its numbers
        }
    }
}

// A stroke as filled pieces: a quad per segment and a disc at every point (round joins and caps; the marks' corners
// are small enough that a round join reads the same as a miter).
void stroke_polys(const std::vector<Poly>& subs, const std::vector<bool>& closed, double w, std::vector<std::vector<Poly>>& pieces)
{
    const double h = w / 2;
    for (std::size_t s = 0; s < subs.size(); ++s) {
        const Poly& p = subs[s];
        const std::size_t n = p.size();
        if (n == 0) continue;
        const std::size_t segs = closed[s] ? n : n - 1;
        for (std::size_t i = 0; i < segs; ++i) {
            const Pt a = p[i], b = p[(i + 1) % n];
            const double dx = b.x - a.x, dy = b.y - a.y, len = std::hypot(dx, dy);
            if (len < 1e-9) continue;
            const double nx = -dy / len * h, ny = dx / len * h;
            pieces.push_back({Poly{{a.x + nx, a.y + ny}, {b.x + nx, b.y + ny}, {b.x - nx, b.y - ny}, {a.x - nx, a.y - ny}}});
        }
        for (std::size_t i = 0; i < n; ++i) {
            std::vector<Poly> disc;
            add_circle(disc, p[i].x, p[i].y, h, 16);
            pieces.push_back(std::move(disc));
        }
    }
}

struct Canvas {
    int px = 0;
    double scale = 1; // viewBox units to samples
    std::vector<float> rgba; // straight colour, alpha
    std::vector<std::uint8_t> mask;

    void clear_mask() { std::fill(mask.begin(), mask.end(), 0); }

    // nonzero fill of one set of polygons into the mask (OR)
    void fill(const std::vector<Poly>& polys)
    {
        const int S = px * kSS;
        std::vector<std::pair<double, int>> xs;
        double ymin = 1e9, ymax = -1e9;
        for (const auto& p : polys)
            for (const auto& q : p) ymin = std::min(ymin, q.y * scale), ymax = std::max(ymax, q.y * scale);
        const int r0 = std::max(0, static_cast<int>(std::floor(ymin))), r1 = std::min(S - 1, static_cast<int>(std::ceil(ymax)));
        for (int r = r0; r <= r1; ++r) {
            const double y = r + 0.5;
            xs.clear();
            for (const auto& p : polys) {
                const std::size_t n = p.size();
                for (std::size_t i = 0; i < n; ++i) {
                    const Pt a{p[i].x * scale, p[i].y * scale}, b{p[(i + 1) % n].x * scale, p[(i + 1) % n].y * scale};
                    if ((a.y <= y) == (b.y <= y)) continue;
                    const double x = a.x + (y - a.y) / (b.y - a.y) * (b.x - a.x);
                    xs.push_back({x, b.y > a.y ? 1 : -1});
                }
            }
            if (xs.size() < 2) continue;
            std::sort(xs.begin(), xs.end());
            int wind = 0;
            for (std::size_t i = 0; i + 1 < xs.size(); ++i) {
                wind += xs[i].second;
                if (!wind) continue;
                const int c0 = std::max(0, static_cast<int>(std::ceil(xs[i].first - 0.5)));
                const int c1 = std::min(S - 1, static_cast<int>(std::floor(xs[i + 1].first - 0.5)));
                for (int c = c0; c <= c1; ++c) mask[static_cast<std::size_t>(r) * S + c] = 1;
            }
        }
    }

    // paint the mask in a colour (source over)
    void paint(const Rgba& c)
    {
        const int S = px * kSS;
        for (int y = 0; y < px; ++y)
            for (int x = 0; x < px; ++x) {
                int n = 0;
                for (int sy = 0; sy < kSS; ++sy)
                    for (int sx = 0; sx < kSS; ++sx) n += mask[static_cast<std::size_t>(y * kSS + sy) * S + x * kSS + sx];
                if (!n) continue;
                const float a = static_cast<float>(n) / (kSS * kSS);
                float* d = &rgba[(static_cast<std::size_t>(y) * px + x) * 4];
                const float da = d[3], oa = a + da * (1 - a);
                const float src[3] = {c.r / 255.f, c.g / 255.f, c.b / 255.f};
                for (int k = 0; k < 3; ++k) d[k] = oa > 0 ? (src[k] * a + d[k] * da * (1 - a)) / oa : 0;
                d[3] = oa;
            }
    }
};

struct Library {
    std::mutex m;
    std::map<std::string, std::map<std::string, std::string>> svgs;  // data folder -> logo id -> svg with {P} {S}
    std::map<std::string, LogoImage> images;                          // data folder|key|px -> picture
};
Library& lib()
{
    static Library L;
    return L;
}

std::string replace_all(std::string s, const std::string& a, const std::string& b)
{
    for (std::size_t at = s.find(a); at != std::string::npos; at = s.find(a, at + b.size())) s.replace(at, a.size(), b);
    return s;
}

} // namespace

std::string logo_key(const std::string& logoId, const std::string& primary, const std::string& secondary)
{
    if (logoId.empty()) return "";
    return logoId + "|" + primary + "|" + secondary;
}

std::string logo_key(const League& L, const std::string& teamId)
{
    for (const auto& t : L.teams)
        if (t.id == teamId) return logo_key(t.logo, t.primary, t.secondary);
    return "";
}

std::string logo_key(const World& w, const std::string& teamId) { return logo_key(w.L, teamId); }

LogoImage rasterize_svg(const std::string& svg, int px)
{
    LogoImage out;
    px = std::clamp(px, 4, 512);
    Canvas cv;
    cv.px = px;
    double vb = 100; // the marks' viewBox is 0 0 100 100; a different square one is read from the root
    if (const auto at = svg.find("viewBox="); at != std::string::npos) {
        const char q = svg[at + 8];
        const auto end = svg.find(q, at + 9);
        double a = 0, b = 0, c = 100, d = 100;
        if (end != std::string::npos && sscanf_s(svg.substr(at + 9, end - at - 9).c_str(), "%lf %lf %lf %lf", &a, &b, &c, &d) == 4 && c > 0) vb = c;
    }
    cv.scale = px * kSS / vb;
    cv.rgba.assign(static_cast<std::size_t>(px) * px * 4, 0.f);
    cv.mask.assign(static_cast<std::size_t>(px * kSS) * (px * kSS), 0);
    std::size_t i = 0;
    while ((i = svg.find('<', i)) != std::string::npos) {
        const std::size_t end = svg.find('>', i);
        if (end == std::string::npos) break;
        const std::string tag = svg.substr(i + 1, end - i - 1);
        i = end + 1;
        std::size_t k = 0;
        while (k < tag.size() && std::isalpha(static_cast<unsigned char>(tag[k]))) ++k;
        const std::string name = tag.substr(0, k);
        if (name != "rect" && name != "circle" && name != "path") continue;
        const auto a = attrs(tag.substr(k));
        std::vector<Poly> subs;
        std::vector<bool> closed;
        if (name == "circle") {
            add_circle(subs, num(a, "cx"), num(a, "cy"), num(a, "r"), 96);
            closed.push_back(true);
        } else if (name == "rect") {
            const double x = num(a, "x"), y = num(a, "y"), wd = num(a, "width"), ht = num(a, "height");
            const double rx = std::min({num(a, "rx", num(a, "ry")), wd / 2, ht / 2});
            Poly p;
            if (rx <= 0) {
                p = {{x, y}, {x + wd, y}, {x + wd, y + ht}, {x, y + ht}};
            } else {
                const Pt cs[4] = {{x + wd - rx, y + rx}, {x + wd - rx, y + ht - rx}, {x + rx, y + ht - rx}, {x + rx, y + rx}};
                for (int c = 0; c < 4; ++c)
                    for (int j = 0; j <= 12; ++j) {
                        const double t = (c - 1) * kPi / 2 + (kPi / 2) * j / 12; // corners clockwise from the top right
                        p.push_back({cs[c].x + rx * std::cos(t), cs[c].y + rx * std::sin(t)});
                    }
            }
            subs.push_back(std::move(p));
            closed.push_back(true);
        } else {
            auto it = a.find("d");
            if (it == a.end()) continue;
            flatten_path(it->second, subs, closed);
        }
        // fill (black when not given, as SVG); "none" paints nothing
        const auto f = a.find("fill");
        const Rgba fill = f == a.end() ? Rgba{0, 0, 0, false} : parse_colour(f->second);
        if (!fill.none) {
            cv.clear_mask();
            cv.fill(subs);
            cv.paint(fill);
        }
        const auto s = a.find("stroke");
        const double sw = num(a, "stroke-width", 1);
        if (s != a.end() && sw > 0) {
            const Rgba sc = parse_colour(s->second);
            if (!sc.none) {
                std::vector<std::vector<Poly>> pieces;
                stroke_polys(subs, closed, sw, pieces);
                cv.clear_mask();
                for (const auto& pc : pieces) cv.fill(pc);
                cv.paint(sc);
            }
        }
    }
    out.size = px;
    out.rgba.resize(cv.rgba.size());
    for (std::size_t j = 0; j < cv.rgba.size(); ++j) out.rgba[j] = static_cast<std::uint8_t>(std::lround(std::clamp(cv.rgba[j], 0.f, 1.f) * 255));
    return out;
}

LogoImage logo_image(const std::string& dataDir, const std::string& key, int px)
{
    if (key.empty()) return {};
    const std::string root = dataDir.empty() ? DataDir::default_root() : dataDir;
    const std::string cacheKey = root + "|" + key + "|" + std::to_string(px);
    Library& L = lib();
    std::string svg;
    {
        std::lock_guard<std::mutex> g(L.m);
        if (auto it = L.images.find(cacheKey); it != L.images.end()) return it->second;
        auto& marks = L.svgs[root];
        if (marks.empty()) {
            try {
                const Json j = DataDir(root).load("league/logos.json");
                for (const auto& m : j.at("logos")) marks[m.value("id", "")] = m.value("svg", "");
            } catch (...) {
                marks[""] = ""; // no logo file: every logo stays empty (and the folder isn't read again)
            }
        }
        std::string id, p, s;
        const auto a = key.find('|'), b = key.find('|', a == std::string::npos ? a : a + 1);
        id = key.substr(0, a);
        if (a != std::string::npos && b != std::string::npos) {
            p = key.substr(a + 1, b - a - 1);
            s = key.substr(b + 1);
        }
        auto it = marks.find(id);
        if (it == marks.end() || it->second.empty()) return {};
        svg = replace_all(replace_all(it->second, "{P}", p), "{S}", s);
    }
    LogoImage img = rasterize_svg(svg, px); // outside the lock: drawing takes a few ms
    std::lock_guard<std::mutex> g(L.m);
    return L.images.emplace(cacheKey, std::move(img)).first->second;
}

} // namespace fmgmt
