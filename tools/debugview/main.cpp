// Football sim debug view (M3): the sim drawn as circles on a field, one body driven by a
// controller, with pause / frame-step / slow motion / replay from seed + recorded inputs.
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <deque>
#include <string>
#include <vector>

#include "raylib.h"
#include "external/msf_gif.h"

#include "footballsim/physics.h"
#include "footballsim/world.h"
#include "scenarios.h"

using namespace fsim;

namespace {

// ---------------------------------------------------------------------------------------------
// Colours
const Color kGrass{38, 92, 56, 255};
const Color kGrassDark{33, 82, 50, 255};
const Color kLine{235, 240, 235, 110};
const Color kOffense{55, 138, 221, 255};
const Color kDefense{216, 90, 48, 255};
const Color kYou{250, 199, 117, 255};
const Color kLink{175, 169, 236, 255};
const Color kLinkPull{240, 149, 149, 255};
const Color kDrive{151, 196, 89, 255};
const Color kExternal{240, 149, 149, 255};
const Color kPanel{20, 24, 22, 200};
const Color kText{235, 238, 235, 255};
const Color kTextDim{170, 178, 172, 255};
const Color kGood{93, 202, 165, 255};
const Color kWarn{239, 159, 39, 255};
const Color kBad{226, 75, 74, 255};

const float kSpeeds[] = {1.0f, 0.5f, 0.25f, 0.1f};
constexpr std::uint64_t kDefaultSeed = 2026;

// ---------------------------------------------------------------------------------------------
struct View {
    float ppm = 52;   // pixels per metre
    Vec2 centre{};    // world point at screen centre

    Vector2 to_screen(Vec2 p) const
    {
        return {GetScreenWidth() * 0.5f + float(p.x - centre.x) * ppm,
                GetScreenHeight() * 0.5f - float(p.y - centre.y) * ppm};
    }
    Vec2 to_world(Vector2 s) const
    {
        return {centre.x + (s.x - GetScreenWidth() * 0.5f) / ppm, centre.y - (s.y - GetScreenHeight() * 0.5f) / ppm};
    }
};

struct Recorded {
    BodyId human;
    Input input;
};

enum class Mode { Live, Replay };

struct App {
    std::vector<std::unique_ptr<dv::Scenario>> scenarios;
    int scenario_index = 0;
    std::uint64_t seed = kDefaultSeed;
    BodyId human = 0;

    Mode mode = Mode::Live;
    std::vector<Recorded> recording;
    std::vector<std::uint64_t> live_hashes;
    std::size_t replay_pos = 0;
    bool replay_ok = true;

    bool paused = false;
    int speed_index = 0;
    double accumulator = 0;
    bool show_help = true;
    bool show_forces = true;
    bool show_contact = false; // G: the one contact size ring on every standing player
    View view;

    std::deque<std::string> log;

    dv::Scenario& scenario() { return *scenarios[static_cast<std::size_t>(scenario_index)]; }

    void restart(bool new_seed = false)
    {
        if (new_seed) seed = seed * 6364136223846793005ULL + 1442695040888963407ULL;
        scenario().reset(seed);
        human = scenario().default_player();
        mode = Mode::Live;
        recording.clear();
        live_hashes.clear();
        log.clear();
        accumulator = 0;
        view.centre = scenario().world().body(human).pos;
        view.ppm = scenario().zoom();
    }

    void start_replay()
    {
        if (recording.empty()) return;
        scenario().reset(seed);
        mode = Mode::Replay;
        replay_pos = 0;
        replay_ok = true;
        log.clear();
        paused = false;
    }

    void tick(const Input& in)
    {
        if (mode == Mode::Live) {
            recording.push_back({human, in});
            scenario().step(human, in);
            live_hashes.push_back(scenario().hash());
        } else {
            if (replay_pos >= recording.size()) {
                paused = true;
                return;
            }
            const Recorded& r = recording[replay_pos];
            human = r.human;
            scenario().step(r.human, r.input);
            replay_ok = replay_ok && scenario().hash() == live_hashes[replay_pos];
            ++replay_pos;
        }
        for (const Event& e : scenario().world().events()) log_event(e);
        if (scenario().follow() != kNoBody) human = scenario().follow();
    }

    void log_event(const Event& e)
    {
        static const char* names[] = {"stumbled", "recovered", "fell", "got up", "hands broken", "hands released"};
        char buf[96];
        const double t = static_cast<double>(e.tick) / kTicksPerSecond;
        if (e.type == EventType::LinkBroken || e.type == EventType::LinkReleased) {
            std::snprintf(buf, sizeof buf, "%6.2fs  #%d-#%d %s", t, e.body, e.other, names[static_cast<int>(e.type)]);
        } else {
            std::snprintf(buf, sizeof buf, "%6.2fs  #%d %s", t, e.body, names[static_cast<int>(e.type)]);
        }
        log.push_front(buf);
        if (log.size() > 10) log.pop_back();
    }

    void switch_body()
    {
        const auto& bodies = scenario().world().bodies();
        for (std::size_t i = 1; i <= bodies.size(); ++i) {
            const Body& b = bodies[(human + i) % bodies.size()];
            if (!b.is_down() || i == bodies.size()) {
                human = b.id;
                return;
            }
        }
    }
};

// ---------------------------------------------------------------------------------------------
int active_gamepad()
{
    for (int i = 0; i < 4; ++i) {
        if (IsGamepadAvailable(i)) return i;
    }
    return -1;
}

Input read_input()
{
    Vec2 stick{};
    std::uint16_t buttons = kButtonNone;

    const int gp = active_gamepad();
    if (gp >= 0) {
        Vec2 s{GetGamepadAxisMovement(gp, GAMEPAD_AXIS_LEFT_X), -GetGamepadAxisMovement(gp, GAMEPAD_AXIS_LEFT_Y)};
        const Scalar len = length(s);
        constexpr Scalar kDeadzone = 0.15;
        if (len > kDeadzone) stick = s / len * min(Scalar(1), (len - kDeadzone) / (1 - kDeadzone));
        buttons |= carrier_gestures(GetGamepadAxisMovement(gp, GAMEPAD_AXIS_RIGHT_X), -GetGamepadAxisMovement(gp, GAMEPAD_AXIS_RIGHT_Y));
        if (GetGamepadAxisMovement(gp, GAMEPAD_AXIS_RIGHT_TRIGGER) > 0.1f) buttons |= kButtonSprint;
        if (GetGamepadAxisMovement(gp, GAMEPAD_AXIS_LEFT_TRIGGER) > 0.1f) buttons |= kButtonSixth;
        if (IsGamepadButtonDown(gp, GAMEPAD_BUTTON_RIGHT_FACE_DOWN)) buttons |= kButtonPrimary;
        if (IsGamepadButtonDown(gp, GAMEPAD_BUTTON_RIGHT_FACE_RIGHT)) buttons |= kButtonSecondary;
        if (IsGamepadButtonDown(gp, GAMEPAD_BUTTON_RIGHT_FACE_LEFT)) buttons |= kButtonTertiary;
        if (IsGamepadButtonDown(gp, GAMEPAD_BUTTON_RIGHT_FACE_UP)) buttons |= kButtonFourth;
        if (IsGamepadButtonDown(gp, GAMEPAD_BUTTON_RIGHT_TRIGGER_1)) buttons |= kButtonFifth;
    }

    Vec2 k{};
    if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) k.x += 1;
    if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) k.x -= 1;
    if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) k.y += 1;
    if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) k.y -= 1;
    if (length_sq(k) > 0) stick = normalized_or(k, {});
    if (IsKeyDown(KEY_LEFT_SHIFT)) buttons |= kButtonSprint;
    if (IsKeyDown(KEY_LEFT_CONTROL)) buttons |= kButtonSixth;
    if (IsKeyDown(KEY_J)) buttons |= kButtonPrimary;
    if (IsKeyDown(KEY_K)) buttons |= kButtonSecondary;
    if (IsKeyDown(KEY_L)) buttons |= kButtonTertiary;
    if (IsKeyDown(KEY_U)) buttons |= kButtonFourth;
    if (IsKeyDown(KEY_I)) buttons |= kButtonFifth;
    if (IsKeyDown(KEY_Z)) buttons |= kButtonJukeLeft;  // ball carrier: juke left / right, truck
    if (IsKeyDown(KEY_C)) buttons |= kButtonJukeRight;
    if (IsKeyDown(KEY_V)) buttons |= kButtonTruck;

    return Input::from_stick(stick, buttons);
}

bool pad_pressed(int button)
{
    const int gp = active_gamepad();
    return gp >= 0 && IsGamepadButtonPressed(gp, button);
}

// ---------------------------------------------------------------------------------------------
void draw_arrow(Vector2 from, Vector2 to, float thick, Color c)
{
    const float dx = to.x - from.x, dy = to.y - from.y;
    const float len = std::sqrt(dx * dx + dy * dy);
    if (len < 3) return;
    DrawLineEx(from, to, thick, c);
    const float ux = dx / len, uy = dy / len, head = std::min(10.0f, len * 0.4f);
    DrawLineEx(to, {to.x - head * (ux - uy * 0.5f), to.y - head * (uy + ux * 0.5f)}, thick, c);
    DrawLineEx(to, {to.x - head * (ux + uy * 0.5f), to.y - head * (uy - ux * 0.5f)}, thick, c);
}

void draw_field(const View& v)
{
    ClearBackground(kGrass);
    const Vec2 tl = v.to_world({0, 0});
    const Vec2 br = v.to_world({float(GetScreenWidth()), float(GetScreenHeight())});
    // Mowing stripes every 5 yards, lines every 5, thin ticks every yard.
    const int y0 = static_cast<int>(std::floor(tl.x / kMetresPerYard)) - 1;
    const int y1 = static_cast<int>(std::ceil(br.x / kMetresPerYard)) + 1;
    for (int yd = y0; yd <= y1; ++yd) {
        const Vector2 a = v.to_screen({yards(yd), 0});
        if (((yd % 10) + 10) % 10 < 5) {
            const Vector2 b = v.to_screen({yards(yd + 1), 0});
            DrawRectangle(int(a.x), 0, int(b.x - a.x) + 1, GetScreenHeight(), kGrassDark);
        }
    }
    const float sideline_top = v.to_screen({0, yards(26.65)}).y;
    const float sideline_bot = v.to_screen({0, -yards(26.65)}).y;
    for (int yd = y0; yd <= y1; ++yd) {
        const Vector2 a = v.to_screen({yards(yd), 0});
        if (yd % 5 == 0) {
            DrawLineEx({a.x, sideline_top}, {a.x, sideline_bot}, yd == 0 ? 3.0f : 1.5f,
                       yd == 0 ? Color{120, 170, 255, 200} : kLine);
            if (yd != 0) DrawText(TextFormat("%d", yd), int(a.x) + 4, int(sideline_top) + 6, 16, kLine);
        } else {
            // Hash ticks near the middle.
            const Vector2 h1 = v.to_screen({yards(yd), yards(3.08)});
            const Vector2 h2 = v.to_screen({yards(yd), -yards(3.08)});
            DrawLineEx({h1.x, h1.y - 4}, {h1.x, h1.y + 4}, 1.0f, kLine);
            DrawLineEx({h2.x, h2.y - 4}, {h2.x, h2.y + 4}, 1.0f, kLine);
        }
    }
    DrawLineEx({0, sideline_top}, {float(GetScreenWidth()), sideline_top}, 3, kLine);
    DrawLineEx({0, sideline_bot}, {float(GetScreenWidth()), sideline_bot}, 3, kLine);
}

void draw_bodies(const World& w, const View& v, BodyId human, bool forces, const std::vector<Vec2>& markers, const char* marker_text, bool contact_size)
{
    for (Vec2 m : markers) {
        const Vector2 s = v.to_screen(m);
        DrawRing(s, v.ppm * 0.45f, v.ppm * 0.6f, 0, 360, 32, Color{255, 255, 255, 160});
        const int tw = MeasureText(marker_text, 14);
        DrawText(marker_text, int(s.x) - tw / 2, int(s.y) - 6, 14, Color{255, 255, 255, 200});
    }

    for (const Link& l : w.links()) {
        const Vector2 a = v.to_screen(w.body(l.a).pos);
        const Vector2 b = v.to_screen(w.body(l.b).pos);
        const float t = std::min(8.0f, 2.0f + float(std::fabs(l.tension)) / 300.0f);
        DrawLineEx(a, b, t, l.tension > 0 ? kLinkPull : kLink);
    }

    for (const Body& b : w.bodies()) {
        const Vector2 s = v.to_screen(b.pos);
        const float r = float(b.params.radius) * v.ppm;
        const Color team = b.side == Side::Offense ? kOffense : kDefense;

        if (b.id == human) DrawRing(s, r + 3, r + 6, 0, 360, 40, kYou);

        // His capsule's shadow (player capsules, Part 1): tipping or down, a rounded segment along lie_dir, head end
        // marked; upright it's the circle below.
        if (b.tilt > 0) {
            const Vector2 fa = v.to_screen(b.shadow_a()), fb = v.to_screen(b.shadow_b());
            const float sr = float(b.shadow_radius()) * v.ppm;
            const Color fill = Color{team.r, team.g, team.b, 110};
            DrawLineEx(fa, fb, 2 * sr, fill);
            DrawCircleV(fa, sr, fill);
            DrawCircleV(fb, sr, fill);
            DrawCircleV(fb, sr * 0.45f, team); // his head
        }
        if (b.is_down()) {
            DrawRing(s, r - 3, r, 0, 360, 40, team);
            DrawLineEx({s.x - r * 0.6f, s.y - r * 0.6f}, {s.x + r * 0.6f, s.y + r * 0.6f}, 3, team);
            DrawLineEx({s.x + r * 0.6f, s.y - r * 0.6f}, {s.x - r * 0.6f, s.y + r * 0.6f}, 3, team);
        } else {
            DrawCircleV(s, r, team);
            if (b.posture == Posture::Stumbling) DrawRing(s, r, r + 2.5f, 0, 360, 40, kWarn);
            const Vector2 f = v.to_screen(b.pos + b.facing * b.params.radius);
            DrawLineEx(s, f, 3, Color{255, 255, 255, 220});
        }
        // The one contact size for everyone (Part 1, S1): reaching, grabbing, sacking and blocking all use it.
        if (contact_size && !b.is_down()) DrawRing(s, float(kContactRadius) * v.ppm - 1, float(kContactRadius) * v.ppm, 0, 360, 40, Color{255, 255, 255, 150});

        if (forces && !b.is_down()) {
            constexpr float kPxPerNewton = 0.05f;
            const Vector2 d = {s.x + float(b.drive_force.x) * kPxPerNewton, s.y - float(b.drive_force.y) * kPxPerNewton};
            draw_arrow(s, d, 2.5f, kDrive);
            const Vec2 ext = clamp_length(b.external_force, 3000);
            const Vector2 e = {s.x + float(ext.x) * kPxPerNewton, s.y - float(ext.y) * kPxPerNewton};
            draw_arrow(s, e, 2.5f, kExternal);
        }

        // Balance bar.
        const float bw = std::max(26.0f, r * 2.2f);
        const float bx = s.x - bw / 2, by = s.y + r + 6;
        DrawRectangle(int(bx), int(by), int(bw), 5, Color{0, 0, 0, 120});
        const float st = float(b.stability);
        const Color sc = st > 0.6f ? kGood : (st > 0.35f ? kWarn : kBad);
        DrawRectangle(int(bx), int(by), int(bw * st), 5, sc);
        DrawText(TextFormat("%d", b.id), int(s.x + r + 4), int(s.y - r - 10), 12, kTextDim);
    }
}

void panel(int x, int y, int w, int h) { DrawRectangleRounded({float(x), float(y), float(w), float(h)}, 0.08f, 6, kPanel); }

void draw_hud(App& app)
{
    dv::Scenario& sc = app.scenario();
    const World& w = sc.world();
    const Body& me = w.body(app.human);

    // Top-left: scenario + time + mode.
    panel(10, 10, 430, 120);
    DrawText(TextFormat("%d/%d  %s", app.scenario_index + 1, int(app.scenarios.size()), sc.name()), 22, 20, 22, kText);
    DrawText(sc.blurb(), 22, 48, 12, kTextDim);
    DrawText(TextFormat("t = %6.2f s   tick %llu   seed %llu", double(w.time()), (unsigned long long)w.tick(),
                        (unsigned long long)app.seed),
             22, 70, 16, kText);
    const char* speed = TextFormat("%gx", double(kSpeeds[app.speed_index]));
    if (app.mode == Mode::Live) {
        DrawText(TextFormat("LIVE  %s%s   recorded %d ticks", speed, app.paused ? "  PAUSED" : "",
                            int(app.recording.size())),
                 22, 94, 16, app.paused ? kWarn : kGood);
    } else {
        const bool done = app.replay_pos >= app.recording.size();
        DrawText(TextFormat("REPLAY %s  %d/%d   %s", speed, int(app.replay_pos), int(app.recording.size()),
                            app.replay_ok ? (done ? "MATCHES LIVE RUN" : "matching") : "MISMATCH"),
                 22, 94, 16, app.replay_ok ? kGood : kBad);
    }

    // Top-right: controlled body.
    const int pw = 300, px = GetScreenWidth() - pw - 10;
    panel(px, 10, pw, 150);
    static const char* postures[] = {"upright", "stumbling", "on the ground"};
    DrawText(TextFormat("You: #%d (%s)", me.id, me.side == Side::Offense ? "offense" : "defense"), px + 12, 20, 18, kYou);
    DrawText(TextFormat("speed      %5.2f m/s", double(length(me.vel))), px + 12, 46, 16, kText);
    DrawText(TextFormat("balance    %5.0f %%  %s", double(me.stability * 100), postures[int(me.posture)]), px + 12, 66, 16,
             kText);
    DrawText(TextFormat("drive      %5.0f N", double(length(me.drive_force))), px + 12, 86, 16, kDrive);
    DrawText(TextFormat("pushed by  %5.0f N", double(length(me.external_force))), px + 12, 106, 16, kExternal);
    DrawText(TextFormat("mass %.0f kg  max drive %.0f N", double(me.params.mass), double(max_drive_force(me))), px + 12,
             128, 14, kTextDim);

    // Scenario status lines, centred top.
    int sy = 140;
    for (const std::string& line : sc.status()) {
        const int tw = MeasureText(line.c_str(), 24);
        DrawText(line.c_str(), GetScreenWidth() / 2 - tw / 2, sy, 24, kYou);
        sy += 28;
    }

    // Bottom-right: event log.
    const int lw = 300, lh = 20 + 16 * int(app.log.size());
    const int lx = GetScreenWidth() - lw - 10, ly = GetScreenHeight() - lh - 10;
    if (!app.log.empty()) {
        panel(lx, ly, lw, lh);
        int y = ly + 10;
        for (const std::string& line : app.log) {
            DrawText(line.c_str(), lx + 12, y, 14, kTextDim);
            y += 16;
        }
    }

    // Bottom-left: help.
    if (app.show_help) {
        const char* lines[] = {
            "CONTROLLER                          KEYBOARD",
            "Left stick  move                     WASD / arrows",
            "RT / LT     sprint (lob) / touch     Shift / Ctrl",
            "A B X Y RB  action / throw to that   J K L U I",
            "Start       pause                    Space",
            "L-stick in  QB's eyes for next snap  Q  (middle/left/right)",
            "R-stick     carrier: juke L/R, up truck  Z / C, V",
            "R-stick in  step one tick (paused)   .",
            "LB          slow motion 1-.5-.25-.1  1-4",
            "D-pad down  switch player            Tab",
            "Back        restart                  R  (N = new seed)",
            "D-pad up    replay from seed+inputs  F5",
            "D-pad L/R   change scenario          PgUp / PgDn",
            "            forces on/off  F    contact size  G    zoom  mouse wheel    help  H",
        };
        const int hh = 16 + 17 * int(std::size(lines));
        panel(10, GetScreenHeight() - hh - 10, 470, hh);
        int y = GetScreenHeight() - hh;
        for (const char* l : lines) {
            DrawText(l, 22, y, 14, l == lines[0] ? kYou : kTextDim);
            y += 17;
        }
    } else {
        DrawText("H: help", 14, GetScreenHeight() - 24, 14, kTextDim);
    }
}

// ---------------------------------------------------------------------------------------------
struct Args {
    int scenario = 0;
    int frames = 0;            // > 0: scripted run for N ticks, screenshot, exit
    const char* shot = nullptr;
    bool replay = false;       // with --frames: replay afterwards before the screenshot
    const char* gif = nullptr; // with --frames: record a GIF of the run
    int gif_every = 4;         // ticks per GIF frame
    float gif_scale = 0.5f;
    Vec2 demo_stick{1, 0.3};
    bool demo_sprint = true;
};

Args parse(int argc, char** argv)
{
    Args a;
    for (int i = 1; i < argc; ++i) {
        if (!std::strcmp(argv[i], "--scenario") && i + 1 < argc) a.scenario = std::atoi(argv[++i]);
        else if (!std::strcmp(argv[i], "--coverage") && i + 1 < argc) dv::g_force_coverage = std::atoi(argv[++i]);
        else if (!std::strcmp(argv[i], "--frames") && i + 1 < argc) a.frames = std::atoi(argv[++i]);
        else if (!std::strcmp(argv[i], "--shot") && i + 1 < argc) a.shot = argv[++i];
        else if (!std::strcmp(argv[i], "--replay")) a.replay = true;
        else if (!std::strcmp(argv[i], "--gif") && i + 1 < argc) a.gif = argv[++i];
        else if (!std::strcmp(argv[i], "--gif-every") && i + 1 < argc) a.gif_every = std::max(1, std::atoi(argv[++i]));
        else if (!std::strcmp(argv[i], "--gif-scale") && i + 1 < argc) a.gif_scale = float(std::atof(argv[++i]));
        else if (!std::strcmp(argv[i], "--stick") && i + 2 < argc) {
            a.demo_stick = {std::atof(argv[i + 1]), std::atof(argv[i + 2])};
            i += 2;
        } else if (!std::strcmp(argv[i], "--walk")) a.demo_sprint = false;
    }
    return a;
}

void render(App& app)
{
    BeginDrawing();
    draw_field(app.view);
    const dv::Scenario& sc = app.scenario();
    draw_bodies(sc.world(), app.view, app.human, app.show_forces, sc.markers(), sc.marker_text(), app.show_contact);
    for (const dv::Scenario::Label& l : sc.labels()) {
        const Body& b = sc.world().body(l.body);
        const Vector2 p = app.view.to_screen(b.pos);
        const Color c{static_cast<unsigned char>(l.rgb >> 16), static_cast<unsigned char>((l.rgb >> 8) & 0xff),
                      static_cast<unsigned char>(l.rgb & 0xff), 255};
        const int tw = MeasureText(l.text.c_str(), 16);
        const float r = float(b.params.radius) * app.view.ppm;
        DrawRectangleRounded({p.x - tw / 2.0f - 6, p.y - r - 30, float(tw + 12), 22}, 0.4f, 6, Color{15, 18, 16, 210});
        DrawText(l.text.c_str(), int(p.x) - tw / 2, int(p.y - r - 27), 16, c);
    }
    Vec3 ball{};
    if (sc.ball(ball)) {
        const Vector2 ground = app.view.to_screen({ball.x, ball.y});
        DrawEllipse(int(ground.x), int(ground.y), app.view.ppm * 0.22f, app.view.ppm * 0.12f, Color{0, 0, 0, 90});
        const Vector2 air{ground.x, ground.y - float(ball.z) * app.view.ppm * 0.45f};
        const float size = app.view.ppm * (0.16f + 0.025f * float(ball.z));
        DrawEllipse(int(air.x), int(air.y), size * 1.5f, size, Color{139, 90, 43, 255});
        DrawLineEx({air.x - size * 0.5f, air.y}, {air.x + size * 0.5f, air.y}, 2, Color{245, 240, 230, 255});
    }
    draw_hud(app);
    EndDrawing();
}

} // namespace

// debugview --png2gif <dir with frame_0000.png...> <out.gif> [centiseconds per frame] [scale]
// Stitches numbered PNG frames (e.g. Unreal captures) into a GIF. No window needed.
int png_to_gif(int argc, char** argv)
{
    if (argc < 4) return 1;
    const int centis = argc > 4 ? std::atoi(argv[4]) : 3;
    const float scale = argc > 5 ? float(std::atof(argv[5])) : 1.0f;
    SetTraceLogLevel(LOG_WARNING);
    MsfGifState gif{};
    int frames = 0;
    for (;; ++frames) {
        const char* path = TextFormat("%s/frame_%04d.png", argv[2], frames);
        if (!FileExists(path)) break;
        Image img = LoadImage(path);
        if (scale != 1.0f) ImageResize(&img, int(img.width * scale), int(img.height * scale));
        ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
        if (frames == 0) msf_gif_begin(&gif, img.width, img.height);
        msf_gif_frame(&gif, static_cast<std::uint8_t*>(img.data), centis, 16, img.width * 4);
        UnloadImage(img);
    }
    if (frames == 0) return 1;
    MsfGifResult result = msf_gif_end(&gif);
    int rc = 1;
    if (std::FILE* f = std::fopen(argv[3], "wb")) {
        std::fwrite(result.data, result.dataSize, 1, f);
        std::fclose(f);
        rc = 0;
    }
    msf_gif_free(result);
    return rc;
}

int main(int argc, char** argv)
{
    if (argc > 1 && !std::strcmp(argv[1], "--png2gif")) return png_to_gif(argc, argv);
    const Args args = parse(argc, argv);

    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE | FLAG_VSYNC_HINT);
    InitWindow(1440, 860, "Football sim - debug view");
    SetWindowMinSize(900, 600);

    App app;
    app.scenarios = dv::make_scenarios();
    app.scenario_index = std::clamp(args.scenario, 0, int(app.scenarios.size()) - 1);
    app.restart();

    if (args.frames > 0) {
        // Scripted capture for automated checks: fixed inputs, one tick per frame.
        app.show_help = false;
        const Input demo = Input::from_stick(args.demo_stick, args.demo_sprint ? kButtonSprint : kButtonNone);
        MsfGifState gif{};
        const int gw = int(GetScreenWidth() * args.gif_scale), gh = int(GetScreenHeight() * args.gif_scale);
        if (args.gif) msf_gif_begin(&gif, gw, gh);
        for (int i = 0; i < args.frames && !WindowShouldClose(); ++i) {
            app.tick(demo);
            app.view.centre = app.scenario().world().body(app.human).pos;
            render(app);
            if (args.gif && i % args.gif_every == 0) {
                Image img = LoadImageFromScreen();
                ImageResize(&img, gw, gh);
                ImageFormat(&img, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8);
                msf_gif_frame(&gif, static_cast<std::uint8_t*>(img.data), (args.gif_every * 100 + 30) / 60, 16, gw * 4);
                UnloadImage(img);
            }
        }
        if (args.gif) {
            MsfGifResult result = msf_gif_end(&gif);
            if (result.data) {
                if (std::FILE* f = std::fopen(args.gif, "wb")) {
                    std::fwrite(result.data, result.dataSize, 1, f);
                    std::fclose(f);
                }
            }
            msf_gif_free(result);
        }
        if (args.replay) {
            app.start_replay();
            while (app.replay_pos < app.recording.size() && !WindowShouldClose()) {
                app.tick({});
                render(app);
            }
        }
        render(app);
        if (args.shot) TakeScreenshot(args.shot);
        CloseWindow();
        return app.replay_ok ? 0 : 2;
    }

    while (!WindowShouldClose()) {
        // Meta controls (edge-triggered).
        if (IsKeyPressed(KEY_H)) app.show_help = !app.show_help;
        if (IsKeyPressed(KEY_F)) app.show_forces = !app.show_forces;
        if (IsKeyPressed(KEY_G)) app.show_contact = !app.show_contact;
        if (IsKeyPressed(KEY_SPACE) || pad_pressed(GAMEPAD_BUTTON_MIDDLE_RIGHT)) app.paused = !app.paused;
        if (IsKeyPressed(KEY_TAB) || pad_pressed(GAMEPAD_BUTTON_LEFT_FACE_DOWN)) app.switch_body();
        if (IsKeyPressed(KEY_Q) || pad_pressed(GAMEPAD_BUTTON_LEFT_THUMB)) {
            // Pre-snap: where the QB starts his eyes on the next snap.
            dv::g_eyes = dv::g_eyes == EyesStart::Middle ? EyesStart::Left : (dv::g_eyes == EyesStart::Left ? EyesStart::Right : EyesStart::Middle);
        }
        if (IsKeyPressed(KEY_R) || pad_pressed(GAMEPAD_BUTTON_MIDDLE_LEFT)) app.restart();
        if (IsKeyPressed(KEY_N)) app.restart(true);
        if (IsKeyPressed(KEY_F5) || pad_pressed(GAMEPAD_BUTTON_LEFT_FACE_UP)) app.start_replay();
        if (IsKeyPressed(KEY_PAGE_DOWN) || pad_pressed(GAMEPAD_BUTTON_LEFT_FACE_RIGHT)) {
            app.scenario_index = (app.scenario_index + 1) % int(app.scenarios.size());
            app.restart();
        }
        if (IsKeyPressed(KEY_PAGE_UP) || pad_pressed(GAMEPAD_BUTTON_LEFT_FACE_LEFT)) {
            app.scenario_index = (app.scenario_index + int(app.scenarios.size()) - 1) % int(app.scenarios.size());
            app.restart();
        }
        if (pad_pressed(GAMEPAD_BUTTON_LEFT_TRIGGER_1)) app.speed_index = (app.speed_index + 1) % 4;
        for (int k = 0; k < 4; ++k) {
            if (IsKeyPressed(KEY_ONE + k)) app.speed_index = k;
        }
        const float wheel = GetMouseWheelMove();
        if (wheel != 0) app.view.ppm = std::clamp(app.view.ppm * (wheel > 0 ? 1.15f : 1 / 1.15f), 6.0f, 120.0f);

        const Input in = read_input();
        if (!app.paused) {
            app.accumulator += double(GetFrameTime()) * kSpeeds[app.speed_index];
            app.accumulator = std::min(app.accumulator, 0.25);
            while (app.accumulator >= kTickDt) {
                app.tick(in);
                app.accumulator -= kTickDt;
            }
        } else if (IsKeyPressed(KEY_PERIOD) || pad_pressed(GAMEPAD_BUTTON_RIGHT_THUMB)) {
            app.tick(in);
        }

        // Camera follows you, smoothly.
        const Vec2 target = app.scenario().world().body(app.human).pos;
        const Scalar follow = 1 - std::exp(-6.0 * double(GetFrameTime()));
        app.view.centre = app.view.centre + (target - app.view.centre) * follow;

        render(app);
    }
    CloseWindow();
    return 0;
}
