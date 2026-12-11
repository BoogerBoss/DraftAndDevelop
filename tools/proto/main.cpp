// The UI prototype (docs/handoffs/ui-prototype.md): play a season of the management game through a window.
// A throwaway Dear ImGui window over the game session (footballmgmt/game_session.h): the frame from
// docs/design/09-ui-flow.md (top bar with the date, the next-stop box and Continue; the command sidebar; the main
// area with its screen row; the context column) and plain-table core screens. Every game is played by the sim
// (fast mode) on Continue.
//
//   proto.exe                       the new-league screen
//   proto.exe --config stage4-8 --seed 7 --team NY --stops 12 --screen Home/Recap --view Scores --shot out.png
//                                   (a screenshot check: builds the league, Continues 12 times, opens the screen,
//                                   saves a PNG and exits)

#include <algorithm>
#include <atomic>
#include <cstdarg>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <thread>
#include <vector>

#include "imgui.h"
#include "raylib.h"
#include "rlImGui.h"

#include "footballmgmt/contracts.h"
#include "footballmgmt/depth.h"
#include "footballmgmt/expiring.h"
#include "footballmgmt/fan_voice.h"
#include "footballmgmt/posts.h"
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/franchise.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/staff_career.h"
#include "footballmgmt/news.h"
#include "footballmgmt/roster.h"
#include "footballmgmt/trades.h"

using namespace fmgmt;

namespace {

// ---------------------------------------------------------------- small helpers

std::string money(Money m)
{
    char b[32];
    std::snprintf(b, sizeof b, "$%.2fM", static_cast<double>(m) / 1e6);
    return b;
}

std::string fmt(const char* f, ...)
{
    char b[512];
    va_list a;
    va_start(a, f);
    std::vsnprintf(b, sizeof b, f, a);
    va_end(a);
    return b;
}

const ImVec4 kRed{0.90f, 0.35f, 0.30f, 1}, kGreen{0.45f, 0.80f, 0.45f, 1}, kDim{0.62f, 0.62f, 0.66f, 1}, kGold{0.95f, 0.78f, 0.35f, 1};

constexpr ImGuiTableFlags kTable = ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_ScrollY;

struct Section {
    const char* name;
    std::vector<const char*> screens;
};
const std::vector<Section> kSections = {
    {"Home", {"Calendar", "To-do", "Recap"}},
    {"Team", {"Roster", "Depth chart", "Game plan", "Injuries"}},
    {"Staff", {"Staff chart", "Staff log"}},
    {"Scouting", {"Draft room", "Draft results"}},
    {"Transactions", {"Expiring contracts", "Negotiation", "Free agency", "Trades", "Transaction log"}},
    {"League", {"Standings", "Schedule and results", "Futures", "News", "Voices", "Season review", "Following"}},
    {"Data hub", {"Leaders", "Team stats"}},
};

// ---------------------------------------------------------------- stats (the data hub's Stats area, #14 D2)

double passer_rating(const fsim::StatLine& l)
{
    if (l.pass_att <= 0) return 0;
    const double att = l.pass_att;
    auto c = [](double v) { return std::clamp(v, 0.0, 2.375); };
    const double a = c((l.completions / att - 0.3) * 5), b = c((l.pass_yards / att - 3) * 0.25), t = c(l.pass_td / att * 20), i = c(2.375 - l.ints_thrown / att * 25);
    return (a + b + t + i) / 6 * 100;
}

std::string per(int n, int d) { return d > 0 ? fmt("%.1f", static_cast<double>(n) / d) : "-"; }

// One column of a stat table: its heading and its value from a stat line.
struct StatCol {
    const char* head;
    std::string (*value)(const fsim::StatLine&);
};
// A box-score section: who's in it, how they're ordered, its columns.
struct StatCat {
    const char* name;
    bool (*has)(const fsim::StatLine&);
    int (*key)(const fsim::StatLine&);
    std::vector<StatCol> cols;
};

std::string n_(int v) { return std::to_string(v); }

const std::vector<StatCat>& stat_cats()
{
    static const std::vector<StatCat> cats = {
        {"Passing", [](const fsim::StatLine& l) { return l.pass_att > 0; }, [](const fsim::StatLine& l) { return l.pass_yards; },
         {{"C/ATT", [](const fsim::StatLine& l) { return fmt("%d/%d", l.completions, l.pass_att); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.pass_yards); }},
          {"Y/A", [](const fsim::StatLine& l) { return per(l.pass_yards, l.pass_att); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.pass_td); }},
          {"INT", [](const fsim::StatLine& l) { return n_(l.ints_thrown); }},
          {"SCK", [](const fsim::StatLine& l) { return fmt("%d-%d", l.sacked, l.sack_yards); }},
          {"RTG", [](const fsim::StatLine& l) { return fmt("%.1f", passer_rating(l)); }}}},
        {"Rushing", [](const fsim::StatLine& l) { return l.rush_att > 0; }, [](const fsim::StatLine& l) { return l.rush_yards; },
         {{"CAR", [](const fsim::StatLine& l) { return n_(l.rush_att); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.rush_yards); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.rush_yards, l.rush_att); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.rush_td); }},
          {"FUM", [](const fsim::StatLine& l) { return n_(l.fumbles_lost); }}}},
        {"Receiving", [](const fsim::StatLine& l) { return l.targets > 0 || l.receptions > 0; }, [](const fsim::StatLine& l) { return l.rec_yards; },
         {{"REC", [](const fsim::StatLine& l) { return n_(l.receptions); }},
          {"TGT", [](const fsim::StatLine& l) { return n_(l.targets); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.rec_yards); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.rec_yards, l.receptions); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.rec_td); }}}},
        {"Defence", [](const fsim::StatLine& l) { return l.tackles + l.assists + l.sacks + l.interceptions + l.pass_breakups + l.forced_fumbles + l.pressures > 0; },
         [](const fsim::StatLine& l) { return 2 * l.tackles + l.assists + 6 * l.sacks + 8 * l.interceptions; },
         {{"TKL", [](const fsim::StatLine& l) { return n_(l.tackles); }},
          {"AST", [](const fsim::StatLine& l) { return n_(l.assists); }},
          {"SCK", [](const fsim::StatLine& l) { return n_(l.sacks); }},
          {"PRS", [](const fsim::StatLine& l) { return n_(l.pressures); }},
          {"PD", [](const fsim::StatLine& l) { return n_(l.pass_breakups); }},
          {"INT", [](const fsim::StatLine& l) { return n_(l.interceptions); }},
          {"FF", [](const fsim::StatLine& l) { return n_(l.forced_fumbles); }},
          {"MISS", [](const fsim::StatLine& l) { return n_(l.missed_tackles); }}}},
        {"Kicking", [](const fsim::StatLine& l) { return l.fg_att + l.xp_att > 0; }, [](const fsim::StatLine& l) { return 3 * l.fg_made + l.xp_made; },
         {{"FG", [](const fsim::StatLine& l) { return fmt("%d/%d", l.fg_made, l.fg_att); }},
          {"50+", [](const fsim::StatLine& l) { return fmt("%d/%d", l.fg_made_by[4], l.fg_att_by[4]); }},
          {"LNG", [](const fsim::StatLine& l) { return n_(l.fg_long); }},
          {"XP", [](const fsim::StatLine& l) { return fmt("%d/%d", l.xp_made, l.xp_att); }},
          {"PTS", [](const fsim::StatLine& l) { return n_(3 * l.fg_made + l.xp_made); }}}},
        {"Punting", [](const fsim::StatLine& l) { return l.punts > 0; }, [](const fsim::StatLine& l) { return l.punt_yards; },
         {{"NO", [](const fsim::StatLine& l) { return n_(l.punts); }},
          {"AVG", [](const fsim::StatLine& l) { return per(l.punt_yards, l.punts); }},
          {"NET", [](const fsim::StatLine& l) { return per(l.punt_net, l.punts); }},
          {"LNG", [](const fsim::StatLine& l) { return n_(l.punt_long); }},
          {"IN20", [](const fsim::StatLine& l) { return n_(l.punts_in20); }},
          {"TB", [](const fsim::StatLine& l) { return n_(l.punt_touchbacks); }}}},
        {"Returns", [](const fsim::StatLine& l) { return l.kick_ret + l.punt_ret + l.fair_catches > 0; },
         [](const fsim::StatLine& l) { return l.kick_ret_yards + l.punt_ret_yards; },
         {{"KR", [](const fsim::StatLine& l) { return n_(l.kick_ret); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.kick_ret_yards); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.kick_ret_td); }},
          {"PR", [](const fsim::StatLine& l) { return n_(l.punt_ret); }},
          {"YDS", [](const fsim::StatLine& l) { return n_(l.punt_ret_yards); }},
          {"TD", [](const fsim::StatLine& l) { return n_(l.punt_ret_td); }},
          {"FC", [](const fsim::StatLine& l) { return n_(l.fair_catches); }}}},
    };
    return cats;
}

// A league leaders category: its value (x10 for one decimal) and who qualifies (a share of the most of that count).
struct LeaderCat {
    const char* name;
    double (*value)(const fsim::StatLine&);
    int (*volume)(const fsim::StatLine&); // nullptr: everyone with any
    bool decimal = false;
};

const std::vector<LeaderCat>& leader_cats()
{
    static const std::vector<LeaderCat> cats = {
        {"Passing yards", [](const fsim::StatLine& l) { return double(l.pass_yards); }, nullptr},
        {"Passing touchdowns", [](const fsim::StatLine& l) { return double(l.pass_td); }, nullptr},
        {"Passer rating", [](const fsim::StatLine& l) { return passer_rating(l); }, [](const fsim::StatLine& l) { return l.pass_att; }, true},
        {"Rushing yards", [](const fsim::StatLine& l) { return double(l.rush_yards); }, nullptr},
        {"Rushing touchdowns", [](const fsim::StatLine& l) { return double(l.rush_td); }, nullptr},
        {"Yards a carry", [](const fsim::StatLine& l) { return l.rush_att ? double(l.rush_yards) / l.rush_att : 0.0; }, [](const fsim::StatLine& l) { return l.rush_att; }, true},
        {"Receiving yards", [](const fsim::StatLine& l) { return double(l.rec_yards); }, nullptr},
        {"Receptions", [](const fsim::StatLine& l) { return double(l.receptions); }, nullptr},
        {"Receiving touchdowns", [](const fsim::StatLine& l) { return double(l.rec_td); }, nullptr},
        {"Tackles (solo + assists)", [](const fsim::StatLine& l) { return double(l.tackles + l.assists); }, nullptr},
        {"Sacks", [](const fsim::StatLine& l) { return double(l.sacks); }, nullptr},
        {"Interceptions", [](const fsim::StatLine& l) { return double(l.interceptions); }, nullptr},
        {"Passes defended", [](const fsim::StatLine& l) { return double(l.pass_breakups + l.interceptions); }, nullptr},
        {"Field goals made", [](const fsim::StatLine& l) { return double(l.fg_made); }, nullptr},
        {"Net punting average", [](const fsim::StatLine& l) { return l.punts ? double(l.punt_net) / l.punts : 0.0; }, [](const fsim::StatLine& l) { return l.punts; }, true},
        {"Return yards", [](const fsim::StatLine& l) { return double(l.kick_ret_yards + l.punt_ret_yards); }, nullptr},
    };
    return cats;
}

// One row of a stat table: a label (or a player link) and his line.
struct StatRow {
    std::string label, playerId;
    fsim::StatLine line;
};

// ---------------------------------------------------------------- the app

struct App {
    std::unique_ptr<GameSession> s;
    std::unique_ptr<GameSession> built; // the worker builds the league here; the window takes it when done
    // new league
    int cfg = 0;
    int seed = 2027;
    int teamPick = 0;
    bool building = false;
    std::vector<double> strengths; // the team picker's starters' quality (once)
    // navigation
    std::string section = "Home", screen = "Calendar";
    std::map<std::string, std::string> lastScreen;
    std::string player;     // a player page is open (over the screen), "" = none
    std::string boxGame;    // a box score is open (over the screen)
    std::string recapView = "Our game";
    // #124 the season in review: the season (0 = the latest), the club the first tab reads ("" = yours), the page cached
    int reviewSeason = 0;
    std::string reviewTeam;
    OJson reviewPage;
    std::string reviewKey;
    std::string playerView = "Ratings";
    bool sidebarOpen = true, detailOpen = false, keepDetail = false; // keepDetail: the screenshot check (popups close when the window isn't focused)
    // the sim runs on a worker; the window shows only a progress line meanwhile (it never reads the World mid-day)
    std::thread worker;
    std::atomic<bool> busy{false}, done{false};
    double stopTime = -10;
    std::string busyLine;
    std::string message;
    // save and load
    bool loading = false;            // the worker is replaying a save into `built`
    std::atomic<int> loadDay{0};     // how far the replay has got
    std::string loadName, loadError, saveName;
    std::vector<std::pair<std::string, SaveInfo>> saves; // (file, what it says), newest first
    double savesListed = -100;
    bool saveOpen = false, keepSaves = false;
    // the game plan screen's edit (sent to the session when a control is let go)
    PlanChoice planEdit;
    bool planEditing = false;
    // the live draft (read once a frame while a draft day is the stop)
    DraftClock clock;
    std::string draftMsg;
    // negotiation
    std::string negPlayer, negResult;
    Offer negOffer;
    bool negLoaded = false;
    std::string faPlayer, faResult; // free-agent bidding: the player in the offer panel
    Offer faOffer;
    bool faLoaded = false;
    // stats (the data hub, player pages)
    int logSeason = 0, leaderSeason = 0, teamSeason = 0;
    bool leadersMine = false, leadersPlayoffs = false;
    // screens' state
    int depthPkg = 0;
    bool includeReserve = false, myNewsOnly = false, voicesLeague = false;
    int faGroup = 0, schedWeek = 1, tradeTeam = 1;
    std::set<std::string> giveSel, getSel;
    std::string tradeResult, confirmRelease, voicesMsg;
    // #86 the Transaction log's filters: club (0 yours, 1 league-wide, 2+ a team), type, other club (0 any), season, picks
    int txTeam = 0, txType = 0, txOther = 0, txSeason = -1;
    bool txPicks = false;
    // #102 compare: whose staff the chart shows (0 yours, 1+ a team) and the two picked
    int staffTeam = 0;
    std::vector<std::string> cmpSel;
    // #118 search; #101 the team picker on Following
    char searchBuf[96] = "";
    std::string searchFor;
    int followTeamPick = 0;
    // standings cache (computed per day, not per frame)
    int standingsDay = -1;
    std::size_t standingsGames = 0;
    Standings standings;

    World& w() { return s->w(); }
    const std::string& me() { return s->team(); }

    void go(const std::string& sec, const std::string& scr)
    {
        section = sec;
        screen = scr;
        lastScreen[sec] = scr;
        player.clear();
        boxGame.clear();
    }

    const Standings& table()
    {
        if (standingsDay != w().today || standingsGames != w().season.results.size()) {
            standings = s->standings_now();
            standingsDay = w().today;
            standingsGames = w().season.results.size();
        }
        return standings;
    }

    std::string abbr(const std::string& team) { return team; }
    std::string tname(const std::string& team) { return w().L.team(team).fullName; }
    std::string record(const std::string& team)
    {
        for (const auto& t : table().teams)
            if (t.teamId == team) return t.t ? fmt("%d-%d-%d", t.w, t.l, t.t) : fmt("%d-%d", t.w, t.l);
        return "0-0";
    }

    void player_link(const std::string& id)
    {
        const Player* p = w().player(id);
        if (!p) { ImGui::TextUnformatted(id.c_str()); return; }
        ImGui::PushID(id.c_str());
        if (ImGui::Selectable(p->name().c_str(), false, ImGuiSelectableFlags_None, ImVec2(0, 0))) {
            player = id;
            playerView = "Ratings";
            boxGame.clear();
        }
        ImGui::PopID();
    }

    void on_stop()
    {
        stopTime = GetTime();
        const Stop& st = s->stop();
        switch (st.kind) {
        case StopKind::MondayRecap: go("Home", "Recap"); recapView = s->last_game() && s->last_game()->week == w().year.week_of(w().today - 1) ? "Our game" : "Scores"; break;
        case StopKind::Saturday: go("Home", "To-do"); break;
        case StopKind::GameDay: go("Team", "Depth chart"); break;
        case StopKind::FreeAgency: go("Transactions", "Free agency"); break;
        case StopKind::Cutdown: go("Team", "Roster"); break;
        case StopKind::TradeDeadline: go("Transactions", "Trades"); break;
        case StopKind::Playoffs:
        case StopKind::SeasonOver: go("League", "Standings"); break;
        case StopKind::Draft: go("Scouting", "Draft room"); break;
        case StopKind::Expiring: go("Transactions", "Expiring contracts"); break;
        case StopKind::SeasonReview: go("League", "Season review"); reviewSeason = 0; reviewTeam.clear(); break;
        default: go("Home", "Calendar"); break;
        }
    }

    void start_continue()
    {
        if (busy) return;
        if (GetTime() - stopTime < 0.5) return; // a double-click can't skip a stop
        busy = true;
        done = false;
        busyLine = s->next_stop_line();
        message.clear();
        if (worker.joinable()) worker.join();
        worker = std::thread([this] { s->advance(); done = true; });
    }

    // Any session command that sims (a draft pick): on the worker, the window waits like a Continue
    void start_job(const std::string& line, std::function<void()> fn)
    {
        if (busy) return;
        busy = true;
        done = false;
        busyLine = line;
        message.clear();
        draftMsg.clear();
        if (worker.joinable()) worker.join();
        worker = std::thread([this, fn] {
            fn();
            done = true;
        });
    }

    bool has_draft_today() { return s->stop().kind == StopKind::Draft && s->stop().day == w().today; }

    void poll_worker()
    {
        if (busy && done) {
            worker.join();
            busy = false;
            on_stop();
        }
    }

    // ------------------------------------------------------------ save and load
    static std::string saves_dir()
    {
        const std::string d = std::string(GetApplicationDirectory()) + "saves";
        std::error_code ec;
        std::filesystem::create_directories(d, ec);
        return d;
    }

    void list_saves()
    {
        if (GetTime() - savesListed < 2.0) return; // the folder is read at most every 2 s
        savesListed = GetTime();
        saves.clear();
        std::vector<std::pair<std::filesystem::file_time_type, std::string>> files;
        std::error_code ec;
        for (const auto& e : std::filesystem::directory_iterator(saves_dir(), ec))
            if (e.is_regular_file() && e.path().extension() == ".json") files.push_back({e.last_write_time(), e.path().string()});
        std::sort(files.begin(), files.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (const auto& [t, f] : files) saves.push_back({f, GameSession::peek(f)});
    }

    std::string default_save_name()
    {
        std::string n = w().L.team(me()).fullName + " " + date_label(w().today);
        for (char& c : n)
            if (!std::isalnum(static_cast<unsigned char>(c)) && c != '-') c = ' ';
        return n;
    }

    void save_as(const std::string& name)
    {
        std::string clean;
        for (char c : name)
            if (std::isalnum(static_cast<unsigned char>(c)) || c == ' ' || c == '-' || c == '_') clean += c;
        if (clean.empty()) clean = "save";
        const std::string path = saves_dir() + "/" + clean + ".json";
        const std::string err = s->save(path);
        message = err.empty() ? "Saved: " + clean + " (" + date_label(w().today) + ")" : "Save failed: " + err;
        savesListed = -100;
    }

    void start_load(const std::string& path, const SaveInfo& info)
    {
        if (busy) return;
        if (worker.joinable()) worker.join();
        busy = true;
        done = false;
        loading = true;
        loadError.clear();
        loadName = info.team + ", " + info.date;
        loadDay = 0;
        busyLine = "Loading " + loadName;
        worker = std::thread([this, path] {
            std::string err;
            built = GameSession::load(path, err, DataDir(), &loadDay);
            loadError = err;
            done = true;
        });
    }

    void finish_load()
    {
        worker.join();
        busy = false;
        loading = false;
        building = false;
        if (built) {
            s = std::move(built);
            standingsDay = -1;
            strengths.clear();
            giveSel.clear();
            getSel.clear();
            tradeResult.clear();
            confirmRelease.clear();
            planEditing = false;
            on_stop();
            message = "Loaded: " + loadName;
        } else {
            message = "Load failed: " + loadError;
        }
    }

    void save_load_panel(bool canSave); // the save / load list (new-league screen and the top bar's popup)

    // ------------------------------------------------------------ frame
    void frame();
    void new_league();
    void top_bar();
    void sidebar();
    void main_area();
    void context();
    // screens
    void calendar();
    void todo();
    void recap();
    void roster();
    void depth();
    void game_plan();
    void draft_room();
    void expiring_screen();
    void stat_table(const char* id, const StatCat& c, std::vector<StatRow> rows, bool sortByKey, std::size_t maxRows);
    void box_players(const SimBoxScore& b);
    std::vector<int> stat_seasons() const;
    void season_combo(const char* label, int& season);
    void player_stats(const Player& p, bool gameLog);
    void leaders_screen();
    void team_stats_screen();
    void negotiation();
    void injuries();
    void staff_chart();
    void staff_log();
    void draft_results();
    void free_agency();
    void trades();
    void transaction_log();
    void standings_screen(bool compact = false);
    void schedule();
    void futures_screen();
    void news();
    void voices();
    void season_review_screen();
    void following_screen();
    void follow_bell(const std::string& id);
    void player_page();
    void box_score(const std::string& gameId);
    void stop_banner();
};

// ---------------------------------------------------------------- new league

void App::new_league()
{
    static const char* cfgs[] = {"default-32", "stage4-8"};
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize);
    ImGui::Begin("##new", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    ImGui::SetCursorPos(ImVec2(60, 50));
    ImGui::BeginGroup();
    ImGui::TextColored(kGold, "FOOTBALL SIM - UI prototype");
    ImGui::TextColored(kDim, "A season through a window: the weekly flow, its stops, and every game played by the sim (fast mode).");
    ImGui::Dummy(ImVec2(0, 12));
    if (!s) {
        ImGui::SeparatorText("New league");
        ImGui::BeginDisabled(building);
        ImGui::SetNextItemWidth(220);
        ImGui::Combo("League", &cfg, cfgs, 2);
        ImGui::SetNextItemWidth(220);
        ImGui::InputInt("Seed", &seed);
        ImGui::Dummy(ImVec2(0, 8));
        if (building) ImGui::TextColored(kGold, "Building the league (players, staff, contracts, the draft class)...");
        else if (ImGui::Button("Build the league", ImVec2(220, 34))) {
            building = true;
            busy = true;
            done = false;
            const std::string c = cfgs[cfg];
            const std::uint64_t sd = static_cast<std::uint64_t>(seed);
            worker = std::thread([this, c, sd] {
                SessionOptions o;
                o.config = c;
                o.seed = sd;
                built = std::make_unique<GameSession>(o);
                done = true;
            });
        }
        ImGui::EndDisabled();
        ImGui::Dummy(ImVec2(0, 16));
        ImGui::SeparatorText("Or load a save");
        if (loading) ImGui::TextColored(kGold, "Loading %s: replaying the league, now at %s...", loadName.c_str(), date_label(loadDay.load()).c_str());
        else {
            if (!message.empty()) ImGui::TextColored(kRed, "%s", message.c_str());
            ImGui::BeginDisabled(building);
            save_load_panel(false);
            ImGui::EndDisabled();
        }
    } else {
        ImGui::SeparatorText("Pick your team");
        ImGui::TextColored(kDim, "Every other team stays AI. Anything the prototype doesn't hand you, your staff handle (and log).");
        if (ImGui::BeginTable("teams", 4, kTable, ImVec2(900, 520))) {
            ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 300);
            ImGui::TableSetupColumn("Division", ImGuiTableColumnFlags_WidthFixed, 220);
            ImGui::TableSetupColumn("Starters' quality", ImGuiTableColumnFlags_WidthFixed, 140);
            ImGui::TableSetupColumn("Cap room", ImGuiTableColumnFlags_WidthFixed, 120);
            ImGui::TableHeadersRow();
            int i = 0;
            for (const auto& t : w().L.teams) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                if (ImGui::Selectable(t.fullName.c_str(), teamPick == i, ImGuiSelectableFlags_SpanAllColumns)) teamPick = i;
                ImGui::TableNextColumn();
                std::string div = t.divisionId;
                for (const auto& d : w().L.divisions)
                    if (d.id == t.divisionId) div = d.name;
                ImGui::TextUnformatted(div.c_str());
                ImGui::TableNextColumn();
                if (strengths.size() < w().L.teams.size())
                    for (const auto& x : w().L.teams) strengths.push_back(chart_strength(w(), x.id));
                ImGui::Text("%.1f", strengths[static_cast<std::size_t>(i)]);
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(money(cap_room(w(), t.id, cap_season(w()))).c_str());
                ++i;
            }
            ImGui::EndTable();
        }
        if (ImGui::Button("Start with this team", ImVec2(260, 34))) {
            s->choose_team(w().L.teams[static_cast<std::size_t>(teamPick)].id);
            building = false;
            go("Home", "Calendar");
        }
    }
    ImGui::EndGroup();
    ImGui::End();
}

// ---------------------------------------------------------------- the frame

void App::save_load_panel(bool canSave)
{
    list_saves();
    if (canSave) {
        ImGui::TextColored(kGold, "Save");
        ImGui::SetNextItemWidth(520);
        char buf[128];
        std::snprintf(buf, sizeof buf, "%s", saveName.c_str());
        if (ImGui::InputText("##savename", buf, sizeof buf)) saveName = buf;
        ImGui::SameLine();
        bool exists = false;
        for (const auto& [f, i] : saves) exists = exists || std::filesystem::path(f).stem().string() == saveName;
        if (ImGui::Button(exists ? "Overwrite" : "Save", ImVec2(120, 0))) {
            save_as(saveName);
            ImGui::CloseCurrentPopup();
        }
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::PushTextWrapPos(ImGui::GetCursorPosX() + 840);
        ImGui::TextUnformatted("A save keeps the league's seed and every command since; loading replays them (about as long as simming those days took).");
        ImGui::PopTextWrapPos();
        ImGui::PopStyleColor();
        ImGui::Dummy(ImVec2(0, 6));
        ImGui::TextColored(kGold, "Load");
    }
    if (saves.empty()) {
        ImGui::TextColored(kDim, "No saves yet (they go in %s).", saves_dir().c_str());
        return;
    }
    if (ImGui::BeginTable("saves", 5, kTable, ImVec2(860, std::min(40.f + 30.f * saves.size(), 360.f)))) {
        ImGui::TableSetupColumn("Save", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 210);
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::TableSetupColumn("League", ImGuiTableColumnFlags_WidthFixed, 100);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableHeadersRow();
        for (const auto& [f, i] : saves) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(std::filesystem::path(f).stem().string().c_str());
            ImGui::TableNextColumn();
            if (!i.ok) {
                ImGui::TextColored(kRed, "not a readable save");
                continue;
            }
            ImGui::TextUnformatted(i.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(i.date.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(i.config.c_str());
            ImGui::TableNextColumn();
            ImGui::PushID(f.c_str());
            if (ImGui::SmallButton("Load")) {
                start_load(f, i);
                if (canSave) ImGui::CloseCurrentPopup();
            }
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

void App::top_bar()
{
    ImGui::SetNextWindowPos(ImVec2(0, 0));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x, 52));
    ImGui::Begin("##top", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    if (busy) {
        if (loading) {
            ImGui::TextColored(kGold, "Loading %s...", loadName.c_str());
            ImGui::SameLine();
            ImGui::TextColored(kDim, "replaying the league, now at %s", date_label(loadDay.load()).c_str());
            ImGui::End();
            return;
        }
        ImGui::TextColored(kGold, "Simulating...");
        ImGui::SameLine();
        ImGui::TextColored(kDim, "%s", busyLine.c_str());
        ImGui::SameLine(ImGui::GetIO().DisplaySize.x - 110);
        if (ImGui::Button("Stop", ImVec2(96, 32))) s->stop_request = true;
        ImGui::End();
        return;
    }
    ImGui::AlignTextToFramePadding();
    std::string part = w().part();
    if (!part.empty()) part[0] = static_cast<char>(std::toupper(static_cast<unsigned char>(part[0])));
    ImGui::Text("%s  ·  %s  ·  %s", date_label(w().today).c_str(), part.c_str(), tname(me()).c_str());
    ImGui::SameLine();
    ImGui::TextColored(kDim, "(%s)", record(me()).c_str());
    // the next-stop box, then Continue in the corner
    const float boxW = 640;
    ImGui::SameLine(ImGui::GetIO().DisplaySize.x - boxW - 140 - 130);
    if (ImGui::Button("Save / Load", ImVec2(120, 32)) || saveOpen) {
        ImGui::OpenPopup("##saveload");
        if (!saveOpen || saveName.empty()) saveName = default_save_name();
        saveOpen = keepSaves; // the screenshot check keeps it open
        savesListed = -100;
    }
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x - 900, 54));
    ImGui::SetNextWindowSize(ImVec2(880, 0));
    if (ImGui::BeginPopup("##saveload")) {
        save_load_panel(true);
        ImGui::EndPopup();
    }
    ImGui::SameLine();
    const Stop nx = s->next_stop();
    if (nx.hard) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.45f, 0.20f, 0.18f, 1));
    if (ImGui::Button(s->next_stop_line().c_str(), ImVec2(boxW, 32)) || detailOpen || keepDetail) {
        ImGui::OpenPopup("##nextdetail");
        detailOpen = false;
    }
    if (nx.hard) ImGui::PopStyleColor();
    ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x - boxW - 140, 54));
    ImGui::SetNextWindowSize(ImVec2(boxW, 0));
    if (ImGui::BeginPopup("##nextdetail")) {
        ImGui::TextColored(kGold, "What will be simmed");
        for (const auto& l : s->next_stop_detail()) {
            ImGui::Bullet();
            ImGui::TextWrapped("%s", l.c_str());
        }
        if (nx.hard) ImGui::TextColored(kRed, "A major event: Continue always stops there.");
        ImGui::EndPopup();
    }
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.45f, 0.25f, 1));
    if (clock.live) {
        if (ImGui::Button(clock.yours ? "Staff pick" : "Next pick", ImVec2(120, 32))) start_job("The next pick", [this] { s->draft_next(); });
    } else if (ImGui::Button("Continue", ImVec2(120, 32))) start_continue();
    ImGui::PopStyleColor();
    ImGui::End();
}

void App::sidebar()
{
    const float top = 52, width = sidebarOpen ? 200.f : 56.f;
    ImGui::SetNextWindowPos(ImVec2(0, top));
    ImGui::SetNextWindowSize(ImVec2(width, ImGui::GetIO().DisplaySize.y - top));
    ImGui::Begin("##side", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    if (ImGui::SmallButton(sidebarOpen ? "<" : ">")) sidebarOpen = !sidebarOpen;
    ImGui::Separator();
    const int n = s->open_todos();
    if (n) ImGui::PushStyleColor(ImGuiCol_Text, kRed);
    if (ImGui::Selectable(sidebarOpen ? fmt("To-do (%d)", n).c_str() : fmt("!%d", n).c_str(), section == "Home" && screen == "To-do")) go("Home", "To-do");
    if (n) ImGui::PopStyleColor();
    ImGui::Separator();
    for (const auto& sec : kSections) {
        const bool cur = section == sec.name;
        std::string label = sidebarOpen ? std::string(sec.name) : std::string(sec.name).substr(0, 2);
        if (ImGui::Selectable(label.c_str(), cur)) {
            auto it = lastScreen.find(sec.name);
            go(sec.name, it != lastScreen.end() ? it->second : sec.screens.front());
        }
        if (cur && sidebarOpen)
            for (const char* scr : sec.screens) {
                ImGui::Indent(14);
                if (ImGui::Selectable(scr, screen == scr && player.empty() && boxGame.empty())) go(sec.name, scr);
                ImGui::Unindent(14);
            }
    }
    ImGui::Separator();
    ImGui::TextColored(kDim, sidebarOpen ? "Business: off" : "");
    ImGui::End();
}

void App::stop_banner()
{
    const Stop& st = s->stop();
    if (st.kind == StopKind::None && st.label.empty()) return;
    ImGui::PushStyleColor(ImGuiCol_ChildBg, st.hard ? ImVec4(0.30f, 0.14f, 0.12f, 1) : ImVec4(0.14f, 0.20f, 0.28f, 1));
    ImGui::BeginChild("##stop", ImVec2(0, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
    ImGui::TextColored(kGold, "%s", st.label.c_str());
    switch (st.kind) {
    case StopKind::GameDay: ImGui::TextWrapped("Game day. Check the depth chart; Continue plays the game (the sim, fast mode) and stops at Monday's recap."); break;
    case StopKind::MondayRecap: ImGui::TextWrapped("The week's recap: your game, the scores, the standings and the league's news."); break;
    case StopKind::Saturday: ImGui::TextWrapped("The day before the game: decisions are waiting on your to-do list."); break;
    case StopKind::FreeAgency:
        ImGui::TextWrapped("%s", st.hard ? "Free agency opens today. Make offers from Free agency: they go into opening day's hours against every other team's. "
                                           "Your staff bid for anyone you leave to them."
                                         : "Free agency goes on: players decide at the end of each day. Raise, hold or pull your offers.");
        break;
    case StopKind::Expiring: ImGui::TextWrapped("Expiring contracts: decide re-sign, tag, tender or let walk for each player whose contract ends. Continue and your staff take their own word for the rest."); break;
    case StopKind::Draft: ImGui::TextWrapped("The draft is on: Next pick makes one pick at a time, Draft picks a player when you're on the clock, and Finish today lets every team (yours by your staff) make the rest of today's picks."); break;
    case StopKind::Cutdown: ImGui::TextWrapped("Cut-down to 53 today. Release anyone yourself from the Roster first; your staff cut the rest."); break;
    case StopKind::TradeDeadline: ImGui::TextWrapped("Trade deadline day: the last day for trades this season (Transactions > Trades)."); break;
    case StopKind::Playoffs: ImGui::TextWrapped("The playoffs: Continue plays every round (management plays them in one day)."); break;
    case StopKind::SeasonOver: ImGui::TextWrapped("The season is over: the bracket and the final standings. Continue goes into the offseason."); break;
    case StopKind::SeasonReview: ImGui::TextWrapped("The season in review: flip through the tabs, your team first (the picker reads any club's season). The almanac keeps it (League > Season review)."); break;
    case StopKind::Start: ImGui::TextWrapped("Your league is ready. Continue sims to the next stop; your staff handle what the prototype doesn't hand you."); break;
    default: break;
    }
    for (const auto& l : s->last_sim) ImGui::TextColored(kDim, "%s", l.c_str());
    ImGui::EndChild();
    ImGui::PopStyleColor();
}

void App::main_area()
{
    const float top = 52, left = sidebarOpen ? 200.f : 56.f;
    const float width = (ImGui::GetIO().DisplaySize.x - left) * 0.72f;
    ImGui::SetNextWindowPos(ImVec2(left, top));
    ImGui::SetNextWindowSize(ImVec2(width, ImGui::GetIO().DisplaySize.y - top));
    ImGui::Begin("##main", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    if (busy && loading) {
        ImGui::TextColored(kGold, "Loading a save...");
        ImGui::TextColored(kDim, "The league is replayed from its seed with every command you gave; the window comes back when it's there.");
        ImGui::End();
        return;
    }
    if (busy) {
        ImGui::TextColored(kGold, "Simulating to the next stop...");
        ImGui::TextColored(kDim, "The window comes back at the stop (Stop returns control at the end of the day).");
        ImGui::End();
        return;
    }
    // the screen row (underlined tabs)
    for (const auto& sec : kSections) {
        if (section != sec.name) continue;
        for (const char* scr : sec.screens) {
            const bool cur = screen == scr;
            if (cur) ImGui::PushStyleColor(ImGuiCol_Text, kGold);
            if (ImGui::Button(scr)) go(section, scr);
            if (cur) ImGui::PopStyleColor();
            ImGui::SameLine();
        }
    }
    ImGui::NewLine();
    ImGui::Separator();
    if (!message.empty()) {
        ImGui::TextColored(kGold, "%s", message.c_str());
        ImGui::SameLine();
        if (ImGui::SmallButton("x")) message.clear();
    }
    if (!player.empty()) {
        if (ImGui::SmallButton(("< " + screen).c_str())) player.clear();
        else player_page();
    } else if (!boxGame.empty()) {
        if (ImGui::SmallButton(("< " + screen).c_str())) boxGame.clear();
        else box_score(boxGame);
    } else if (screen == "Calendar") calendar();
    else if (screen == "To-do") todo();
    else if (screen == "Recap") recap();
    else if (screen == "Roster") roster();
    else if (screen == "Depth chart") depth();
    else if (screen == "Game plan") game_plan();
    else if (screen == "Injuries") injuries();
    else if (screen == "Staff chart") staff_chart();
    else if (screen == "Staff log") staff_log();
    else if (screen == "Draft room") draft_room();
    else if (screen == "Draft results") draft_results();
    else if (screen == "Expiring contracts") expiring_screen();
    else if (screen == "Negotiation") negotiation();
    else if (screen == "Free agency") free_agency();
    else if (screen == "Trades") trades();
    else if (screen == "Transaction log") transaction_log();
    else if (screen == "Standings") standings_screen();
    else if (screen == "Leaders") leaders_screen();
    else if (screen == "Team stats") team_stats_screen();
    else if (screen == "Schedule and results") schedule();
    else if (screen == "Futures") futures_screen();
    else if (screen == "News") news();
    else if (screen == "Voices") voices();
    else if (screen == "Season review") season_review_screen();
    else if (screen == "Following") following_screen();
    ImGui::End();
}

void App::context()
{
    const float top = 52, left = sidebarOpen ? 200.f : 56.f;
    const float mainW = (ImGui::GetIO().DisplaySize.x - left) * 0.72f;
    ImGui::SetNextWindowPos(ImVec2(left + mainW, top));
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x - left - mainW, ImGui::GetIO().DisplaySize.y - top));
    ImGui::Begin("##ctx", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoSavedSettings);
    if (busy) { ImGui::End(); return; }
    // (1) status
    ImGui::SeparatorText("Status");
    ImGui::Text("%s  %s", tname(me()).c_str(), record(me()).c_str());
    const int cs = cap_season(w());
    ImGui::Text("Roster %d / %d   PS %d", roster_count(w(), me()), roster_limit(w()), w().count(me(), Status::PracticeSquad));
    ImGui::Text("Cap room %s of %s", money(cap_room(w(), me(), cs)).c_str(), money(league_cap(w(), cs)).c_str());
    const auto ng = s->next_game();
    if (ng.week && !ng.released) ImGui::Text("Next game: %s %s (dates at the schedule release)", ng.home ? "vs" : "at", tname(ng.opponent).c_str()); // #132 Q6
    else if (ng.week) ImGui::Text("Next game: week %d, %s %s (%s)", ng.week, ng.home ? "vs" : "at", tname(ng.opponent).c_str(), record(ng.opponent).c_str());
    if (const GameResult* g = s->last_game()) {
        const bool home = g->home == me();
        const int us = home ? g->homeScore : g->awayScore, them = home ? g->awayScore : g->homeScore;
        ImGui::Text("Last game: %s %d-%d %s %s", us > them ? "W" : us < them ? "L" : "T", us, them, home ? "vs" : "at", tname(home ? g->away : g->home).c_str());
        ImGui::SameLine();
        if (ImGui::SmallButton("box")) boxGame = g->gameId;
    }
    // (2) ticker: the staff's latest moves
    ImGui::SeparatorText("Ticker");
    const auto& log = s->staff_log();
    for (std::size_t i = log.size(), k = 0; i > 0 && k < 6; --i, ++k) {
        ImGui::TextColored(kDim, "%s", date_label(log[i - 1].day).substr(0, 6).c_str());
        ImGui::SameLine();
        ImGui::TextWrapped("%s", log[i - 1].text.c_str());
    }
    // (3) the to-do tab for this area (hidden when empty)
    std::string kind = section == "Transactions" ? "trade_offer" : section == "Team" ? "injury" : "";
    bool any = false;
    for (const auto& t : s->todos()) any = any || (t.open && (kind.empty() || t.kind == kind));
    if (any) {
        ImGui::SeparatorText("To-do");
        for (const auto& t : s->todos()) {
            if (!t.open || (!kind.empty() && t.kind != kind)) continue;
            ImGui::PushID(t.id);
            ImGui::TextWrapped("%s%s", t.decision ? "[Decision] " : "", t.text.c_str());
            ImGui::TextColored(kDim, "Staff: %s", t.recommendation.c_str());
            if (ImGui::SmallButton(t.decision ? "Accept" : "OK")) message = s->todo_accept(t.id);
            ImGui::SameLine();
            if (ImGui::SmallButton("Delegate")) message = s->todo_delegate(t.id);
            ImGui::PopID();
        }
    }
    if (section == "Home") {
        ImGui::SeparatorText("Standings");
        standings_screen(true);
    }
    ImGui::End();
}

void App::frame()
{
    if (loading && busy && done) finish_load();
    if (building && busy && done) {
        worker.join();
        busy = false;
        s = std::move(built);
    }
    poll_worker();
    if (!s || building) {
        new_league();
        return;
    }
    top_bar();
    if (busy) { // the worker owns the session until the stop: nothing here reads it
        main_area();
        return;
    }
    clock = has_draft_today() ? s->draft_clock() : DraftClock{};
    sidebar();
    main_area();
    context();
}

// ---------------------------------------------------------------- Home

void App::calendar()
{
    stop_banner();
    static int monthOffset = 0;
    const CivilDate today = civil(w().today);
    int y = today.year, m = today.month + monthOffset;
    while (m > 12) { m -= 12; ++y; }
    while (m < 1) { m += 12; --y; }
    static const char* names[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
    if (ImGui::ArrowButton("##prev", ImGuiDir_Left)) --monthOffset;
    ImGui::SameLine();
    ImGui::Text("%s %d", names[m - 1], y);
    ImGui::SameLine();
    if (ImGui::ArrowButton("##next", ImGuiDir_Right)) ++monthOffset;
    ImGui::SameLine();
    if (ImGui::SmallButton("Today")) monthOffset = 0;
    const int first = day_number(y, m, 1);
    int last = first;
    while (civil(last + 1).month == m) ++last;
    if (ImGui::BeginTable("cal", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingStretchSame)) {
        for (const char* d : {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"}) ImGui::TableSetupColumn(d);
        ImGui::TableHeadersRow();
        int col = weekday(first);
        ImGui::TableNextRow(ImGuiTableRowFlags_None, 86);
        for (int c = 0; c < col; ++c) ImGui::TableNextColumn();
        for (int d = first; d <= last; ++d) {
            if (col == 7) { ImGui::TableNextRow(ImGuiTableRowFlags_None, 86); col = 0; }
            ImGui::TableNextColumn();
            ++col;
            const bool isToday = d == w().today;
            ImGui::TextColored(isToday ? kGold : (d < w().today ? kDim : ImVec4(1, 1, 1, 1)), "%d%s", civil(d).day, isToday ? " today" : "");
            // our games -> deadlines and key dates -> the stops
            const int wk = w().year.week_of(d);
            if (wk > 0 && w().year.weekGames[static_cast<std::size_t>(wk - 1)] == d)
                for (const auto& g : w().season.schedule.games)
                    if (g.week == wk && (g.home == me() || g.away == me())) {
                        const bool home = g.home == me();
                        std::string res;
                        for (const auto& r : w().season.results)
                            if (r.gameId == g.id) {
                                const int us = home ? r.homeScore : r.awayScore, them = home ? r.awayScore : r.homeScore;
                                res = fmt(" %s %d-%d", us > them ? "W" : us < them ? "L" : "T", us, them);
                            }
                        ImGui::PushID(d);
                        if (ImGui::SmallButton(((home ? "vs " : "@ ") + abbr(home ? g.away : g.home) + res).c_str()) && !res.empty()) boxGame = g.id;
                        ImGui::PopID();
                    }
            int shown = 0, more = 0;
            for (const YearEvent* e : w().year.on(d)) {
                if (shown < 2) { ImGui::TextColored(kRed, "%s", e->name.substr(0, 22).c_str()); ++shown; }
                else ++more;
            }
            if (d == w().year.tradeDeadline) ImGui::TextColored(kRed, "Trade deadline");
            if (more) ImGui::TextColored(kDim, "+%d", more);
            if (d > w().today) {
                const Stop st = s->stop_on(d, true);
                if (st.kind == StopKind::MondayRecap) ImGui::TextColored(kGreen, "stop: recap");
                else if (st.kind == StopKind::Saturday) ImGui::TextColored(kGreen, "stop: decisions");
                else if (st.kind != StopKind::None && st.kind != StopKind::GameDay) ImGui::TextColored(st.hard ? kRed : kGreen, "STOP");
            }
        }
        ImGui::EndTable();
    }
}

void App::todo()
{
    stop_banner();
    int shown = 0;
    if (ImGui::BeginTable("todo", 4, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_ScrollY | ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("Item", ImGuiTableColumnFlags_WidthStretch, 5);
        ImGui::TableSetupColumn("Staff recommend", ImGuiTableColumnFlags_WidthStretch, 2.4f);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthStretch, 1.8f);
        ImGui::TableSetupColumn("Status", ImGuiTableColumnFlags_WidthStretch, 1.6f);
        ImGui::TableHeadersRow();
        const auto& items = s->todos();
        for (std::size_t i = items.size(); i > 0; --i) {
            const TodoItem& t = items[i - 1];
            if (!t.open && shown > 40) continue;
            ++shown;
            ImGui::TableNextRow();
            ImGui::PushID(t.id);
            ImGui::TableNextColumn();
            ImGui::PushStyleColor(ImGuiCol_Text, t.open ? (t.decision ? kRed : ImVec4(1, 1, 1, 1)) : kDim);
            ImGui::TextWrapped("%s %s", t.decision ? "[Decision]" : "[FYI]", t.text.c_str());
            ImGui::PopStyleColor();
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", t.recommendation.c_str());
            ImGui::TableNextColumn();
            if (t.open) {
                if (ImGui::SmallButton(t.decision ? "Accept" : "OK")) message = s->todo_accept(t.id);
                ImGui::SameLine();
                if (ImGui::SmallButton("Delegate")) message = s->todo_delegate(t.id);
                ImGui::SameLine();
                if (ImGui::SmallButton("Go to")) {
                    if (t.kind == "trade_offer") go("Transactions", "Trades");
                    else if (!t.playerId.empty()) player = t.playerId;
                }
            }
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", t.open ? (t.expires > 0 ? ("staff decide " + date_label(t.expires).substr(0, 6)).c_str() : "open") : t.outcome.c_str());
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (!shown) ImGui::TextColored(kDim, "Nothing on your list.");
}

void App::recap()
{
    stop_banner();
    for (const char* v : {"Our game", "Scores", "Standings", "Around the league"}) {
        const bool cur = recapView == v;
        if (cur) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.40f, 0.65f, 1));
        if (ImGui::Button(v)) recapView = v;
        if (cur) ImGui::PopStyleColor();
        ImGui::SameLine();
    }
    ImGui::NewLine();
    int week = 0;
    for (const auto& r : w().season.results) week = std::max(week, r.week);
    if (recapView == "Our game") {
        const GameResult* g = s->last_game();
        if (!g) ImGui::TextColored(kDim, "No game yet.");
        else box_score(g->gameId);
    } else if (recapView == "Scores") {
        ImGui::Text("Week %d", week);
        if (ImGui::BeginTable("scores", 4, kTable)) {
            ImGui::TableSetupColumn("Game", ImGuiTableColumnFlags_WidthFixed, 460);
            ImGui::TableSetupColumn("By quarter", ImGuiTableColumnFlags_WidthFixed, 230);
            ImGui::TableSetupColumn("Top performers", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 50);
            ImGui::TableHeadersRow();
            for (const auto& r : w().season.results) {
                if (r.week != week) continue;
                ImGui::TableNextRow();
                ImGui::PushID(r.gameId.c_str());
                ImGui::TableNextColumn();
                const bool ours = r.home == me() || r.away == me();
                ImGui::TextColored(ours ? kGold : ImVec4(1, 1, 1, 1), "%s %d  at  %s %d", tname(r.away).c_str(), r.awayScore, tname(r.home).c_str(), r.homeScore);
                const SimBoxScore* b = s->engine().box(r.gameId);
                ImGui::TableNextColumn();
                if (b) {
                    auto q = [&](int side) { return fmt("%d %d %d %d%s", b->quarters[side][0], b->quarters[side][1], b->quarters[side][2], b->quarters[side][3], b->quarters[side][4] ? fmt(" OT %d", b->quarters[side][4]).c_str() : ""); };
                    ImGui::TextColored(kDim, "%s / %s", q(1).c_str(), q(0).c_str());
                }
                ImGui::TableNextColumn();
                if (b)
                    for (int side : {1, 0})
                        for (const auto& pl : b->players[side])
                            if (pl.passAtt > 0) {
                                const Player* p = w().player(pl.playerId);
                                ImGui::TextColored(kDim, "%s %d/%d %d yds%s", p ? p->name().c_str() : "?", pl.completions, pl.passAtt, pl.passYards, pl.interceptions ? fmt(", %d INT", pl.interceptions).c_str() : "");
                            }
                ImGui::TableNextColumn();
                if (b && ImGui::SmallButton("box")) boxGame = r.gameId;
                ImGui::PopID();
            }
            ImGui::EndTable();
        }
    } else if (recapView == "Standings") standings_screen();
    else {
        ImGui::SeparatorText("Headlines this week");
        int n = 0;
        for (const NewsRow& it : s->headlines(w().today - 8, 30)) { // #118: muted groups stay out (never your own team's)
            ImGui::BulletText("%s", it.headline.c_str());
            ++n;
        }
        if (!n) ImGui::TextColored(kDim, "No headlines.");
        ImGui::SeparatorText("Notable injuries (upcoming opponents first)");
        const std::string opp = s->next_game().opponent;
        // the fog (Rob 2026-12-06): notable by public profile (never ratings); your own doctors' range for your players,
        // the published injury report for everyone else's
        std::vector<std::pair<double, const Player*>> hurt;
        for (const auto& p : w().st.players)
            if (!p.teamId.empty() && p.status == Status::Roster && w().files.at(p.id).injuryGames >= 2) {
                const double prof = public_profile(w(), p);
                if (prof >= 6.0 || p.teamId == me()) hurt.push_back({prof, &p});
            }
        std::stable_sort(hurt.begin(), hurt.end(), [&](const auto& a, const auto& b) {
            const bool ao = a.second->teamId == opp, bo = b.second->teamId == opp;
            return ao != bo ? ao : a.first > b.first;
        });
        for (std::size_t i = 0; i < hurt.size() && i < 12; ++i) {
            const Player* hp = hurt[i].second;
            const PlayerFile& f = w().files.at(hp->id);
            if (hp->teamId == me()) {
                ImGui::BulletText("%s %s %s: out about %.0f-%.0f games", hp->teamId.c_str(), hp->position.c_str(), hp->name().c_str(), f.injuryLo, f.injuryHi);
                continue;
            }
            std::string word = "injured";
            const auto& reps = w().teams.at(hp->teamId).injuryReports;
            for (auto r = reps.rbegin(); r != reps.rend() && word == "injured"; ++r)
                for (const auto& l : r->lines)
                    if (l.playerId == hp->id) { word = !l.timeline.empty() ? l.timeline : !l.designation.empty() ? l.designation : word; break; }
            ImGui::BulletText("%s %s %s: %s", hp->teamId.c_str(), hp->position.c_str(), hp->name().c_str(), word.c_str());
        }
        ImGui::SeparatorText("Transactions this week");
        n = 0;
        for (std::size_t i = w().log.size(); i > 0 && n < 20; --i) {
            const Transaction& t = w().log[i - 1];
            if (t.day < w().today - 8) break;
            if (t.kind != "trade" && t.kind != "sign" && t.kind != "claim") continue;
            const Player* p = w().player(t.playerId);
            // the public line (the facts); a move without one shows its kind and player (never the AI's detail codes)
            if (!t.line.empty()) ImGui::BulletText("%s", t.line.c_str());
            else ImGui::BulletText("%s: %s %s", t.teamId.c_str(), t.kind.c_str(), p ? (p->position + " " + p->name()).c_str() : "");
            ++n;
        }
    }
}

// ---------------------------------------------------------------- Team

void App::roster()
{
    stop_banner();
    auto players = w().on_team(me(), Status::Roster);
    std::stable_sort(players.begin(), players.end(), [&](const Player* a, const Player* b) {
        const auto& o = w().pd.groupOrder;
        const auto ia = std::find(o.begin(), o.end(), a->group) - o.begin(), ib = std::find(o.begin(), o.end(), b->group) - o.begin();
        return ia != ib ? ia < ib : a->overall > b->overall;
    });
    ImGui::Text("%zu players on the roster", players.size());
    if (ImGui::BeginTable("roster", 9, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* c : {"Name", "Pos", "Age", "Ovr", "Pot", "Exp", "Contract", "Status", ""}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const Player* p : players) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            player_link(p->id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->age);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->overall);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->overallPotential);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->yearsPro);
            ImGui::TableNextColumn();
            auto c = w().contracts.find(p->id);
            if (c != w().contracts.end()) ImGui::Text("%s x %d (to %d)", money(c->second.apy()).c_str(), static_cast<int>(c->second.years.size()), c->second.last_real_season());
            ImGui::TableNextColumn();
            const PlayerFile& f = w().files.at(p->id);
            if (f.injuryGames > 0) ImGui::TextColored(kRed, "Hurt (%s)", f.injuryPart.c_str());
            else if (f.playingThrough) ImGui::TextColored(kGold, "Playing hurt");
            else ImGui::TextColored(kDim, "Healthy");
            ImGui::TableNextColumn();
            ImGui::PushID(p->id.c_str());
            if (confirmRelease == p->id) {
                if (ImGui::SmallButton("Confirm release")) {
                    message = s->release(p->id);
                    if (message.empty()) message = "Released " + p->name();
                    confirmRelease.clear();
                }
                ImGui::SameLine();
                if (ImGui::SmallButton("Keep")) confirmRelease.clear();
            } else if (ImGui::SmallButton("Release")) confirmRelease = p->id;
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

void App::depth()
{
    stop_banner();
    const auto& pk = w().teams.at(me()).packages.empty() ? w().depthData.packages : w().teams.at(me()).packages;
    std::vector<std::string> labels;
    for (const auto& p : pk) labels.push_back(p.label + " (" + p.side + ")");
    depthPkg = std::clamp(depthPkg, 0, static_cast<int>(pk.size()) - 1);
    ImGui::SetNextItemWidth(320);
    if (ImGui::BeginCombo("Package", labels[static_cast<std::size_t>(depthPkg)].c_str())) {
        for (int i = 0; i < static_cast<int>(labels.size()); ++i)
            if (ImGui::Selectable(labels[static_cast<std::size_t>(i)].c_str(), i == depthPkg)) depthPkg = i;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::TextColored(kDim, "Make a backup the starter; your choice stays while it's legal (the staff fill the rest).");
    const DepthPackage& P = pk[static_cast<std::size_t>(depthPkg)];
    const auto& chart = w().teams.at(me()).depth.chart;
    const auto& ov = w().teams.at(me()).depth.overrides;
    auto pc = chart.find(P.id);
    if (ImGui::BeginTable("depth", 5, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Slot", "Role", "Starter", "Backups", ""}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const auto& slot : P.slots) {
            ImGui::TableNextRow();
            ImGui::PushID(slot.id.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(slot.id.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", slot.role.c_str());
            const std::vector<std::string>* ids = nullptr;
            if (pc != chart.end())
                if (auto it = pc->second.find(slot.id); it != pc->second.end()) ids = &it->second;
            ImGui::TableNextColumn();
            if (ids && !ids->empty()) {
                const Player* p = w().player(ids->front());
                player_link(ids->front());
                ImGui::SameLine();
                ImGui::TextColored(kDim, "%d%s", p ? static_cast<int>(std::lround(role_overall(w().pd, *p, slot.role))) : 0, ov.count(P.id + "/" + slot.id) ? " (yours)" : "");
            }
            ImGui::TableNextColumn();
            if (ids)
                for (std::size_t k = 1; k < ids->size(); ++k) {
                    const Player* p = w().player((*ids)[k]);
                    ImGui::PushID(static_cast<int>(k));
                    if (ImGui::SmallButton(fmt("%s %d", p ? p->name().c_str() : "?", p ? static_cast<int>(std::lround(role_overall(w().pd, *p, slot.role))) : 0).c_str())) {
                        message = s->move_depth(P.id, slot.id, static_cast<int>(k), 0);
                        if (message.empty()) message = (p ? p->name() : "") + " starts at " + slot.id;
                    }
                    ImGui::PopID();
                    ImGui::SameLine();
                }
            ImGui::TableNextColumn();
            if (ov.count(P.id + "/" + slot.id) && ImGui::SmallButton("Staff pick")) message = s->clear_depth(P.id, slot.id);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Team: game plan

void App::game_plan()
{
    if (!planEditing) {
        planEdit = s->plan_choice();
        planEditing = true;
    }
    const auto ng = s->next_game();
    if (ng.week && !ng.released) ImGui::Text("Next game: %s %s (dates at the schedule release)", ng.home ? "vs" : "at", tname(ng.opponent).c_str());
    else if (ng.week) ImGui::Text("Next game: week %d, %s %s", ng.week, ng.home ? "vs" : "at", tname(ng.opponent).c_str());
    else ImGui::TextColored(kDim, "No regular-season game left this season.");
    ImGui::TextColored(kDim, "Each part you set is used for every game until you hand it back; the rest stays your staff's call.");
    ImGui::TextColored(kDim, "Your staff draw up their plan on game day; the table below shows the last one beside what was used.");
    ImGui::Dummy(ImVec2(0, 4));

    const PlanRecord* last = s->plan_records().empty() ? nullptr : &s->plan_records().back();
    bool changed = false;
    auto rate_row = [&](const char* label, const char* what, std::optional<double>& v, double staff, float lo, float hi) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(label);
        ImGui::TableNextColumn();
        ImGui::PushID(label);
        bool mine = v.has_value();
        if (ImGui::Checkbox("##mine", &mine)) {
            v = mine ? std::optional<double>(staff) : std::nullopt;
            changed = true;
        }
        ImGui::SameLine();
        if (v) {
            float pct = static_cast<float>(*v * 100.0);
            ImGui::SetNextItemWidth(260);
            if (ImGui::SliderFloat("##v", &pct, lo, hi, "%.0f%%")) v = std::round(pct) / 100.0;
            if (ImGui::IsItemDeactivatedAfterEdit()) changed = true; // saved when you let go
        } else {
            ImGui::TextColored(kDim, "staff decide");
        }
        ImGui::PopID();
        ImGui::TableNextColumn();
        if (last) ImGui::Text("%.0f%%", staff * 100.0);
        else ImGui::TextColored(kDim, "-");
        ImGui::TableNextColumn();
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%s", what);
        ImGui::PopStyleColor();
    };
    auto dial_row = [&](const char* label, const char* what, std::optional<int>& v, int staff) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(label);
        ImGui::TableNextColumn();
        ImGui::PushID(label);
        bool mine = v.has_value();
        if (ImGui::Checkbox("##mine", &mine)) {
            v = mine ? std::optional<int>(staff) : std::nullopt;
            changed = true;
        }
        ImGui::SameLine();
        if (v) {
            int d = *v;
            ImGui::SetNextItemWidth(260);
            if (ImGui::SliderInt("##v", &d, -3, 3, d < 0 ? "%+d safe" : d > 0 ? "%+d bold" : "0 even")) v = d;
            if (ImGui::IsItemDeactivatedAfterEdit()) changed = true;
        } else {
            ImGui::TextColored(kDim, "staff decide");
        }
        ImGui::PopID();
        ImGui::TableNextColumn();
        if (last) ImGui::Text("%+d", staff);
        else ImGui::TextColored(kDim, "-");
        ImGui::TableNextColumn();
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%s", what);
        ImGui::PopStyleColor();
    };

    GamePlan staff;
    TeamFile::PlanDials staffDials;
    if (last) {
        staff = last->staff;
        staffDials = last->staffDials;
    }
    if (ImGui::BeginTable("plan", 4, kTable | ImGuiTableFlags_ScrollY, ImVec2(0, 0))) {
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 150);
        ImGui::TableSetupColumn("Yours (tick to set)", ImGuiTableColumnFlags_WidthFixed, 330);
        ImGui::TableSetupColumn(last ? "Staff, last game" : "Staff", ImGuiTableColumnFlags_WidthFixed, 130);
        ImGui::TableSetupColumn("What reads it", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(kGold, "Calls");
        rate_row("Pass rate", "management: your offence's identity and how opponents read you (the sim calls its own plays)", planEdit.passRate,
                 staff.passRate, 30, 80);
        rate_row("Play action", "management: how opponents read you", planEdit.playAction, staff.playAction, 0, 50);
        rate_row("Blitz rate", "the sim: your defence's aggression (Cover 0, fire zones, Cover 1 robber)", planEdit.blitzRate, staff.blitzRate, 5,
                 60);
        rate_row("Man coverage", "the sim: man calls (Cover 1, 2-Man, Cover 0) against zone", planEdit.manRate, staff.manRate, 0, 80);
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(kGold, "Unit dials");
        dial_row("Quarterback", "the sim, through his tendencies: deep shots, aggression, scrambling; fewer throwaways", planEdit.qb,
                 staffDials.qb);
        dial_row("Defence", "the sim, through tendencies: aggression, ball hawking, shooting gaps, going for the sack", planEdit.defence,
                 staffDials.defence);
        dial_row("Ball carriers", "the sim, through tendencies: reaching for the line, seeking contact", planEdit.carriers, staffDials.carriers);
        dial_row("Returners", "the sim, through tendencies: fewer fair catches", planEdit.returners, staffDials.returners);
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(kGold, "Rotation");
        static const char* rots[] = {"keep_fresh", "normal", "grind"};
        static const char* rotNames[] = {"Keep fresh", "Normal", "Grind"};
        for (const char* grp : {"RB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S"}) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(grp);
            ImGui::TableNextColumn();
            ImGui::PushID(grp);
            auto it = planEdit.rotation.find(grp);
            bool mine = it != planEdit.rotation.end();
            const std::string staffRot = staff.rotation.count(grp) ? staff.rotation.at(grp) : "normal";
            if (ImGui::Checkbox("##mine", &mine)) {
                if (mine) planEdit.rotation[grp] = staffRot;
                else planEdit.rotation.erase(grp);
                changed = true;
            }
            ImGui::SameLine();
            if (mine) {
                int k = 1;
                for (int i = 0; i < 3; ++i)
                    if (planEdit.rotation[grp] == rots[i]) k = i;
                ImGui::SetNextItemWidth(260);
                if (ImGui::Combo("##r", &k, rotNames, 3)) {
                    planEdit.rotation[grp] = rots[k];
                    changed = true;
                }
            } else {
                ImGui::TextColored(kDim, "staff decide");
            }
            ImGui::PopID();
            ImGui::TableNextColumn();
            if (last) ImGui::TextUnformatted(staffRot == "keep_fresh" ? "Keep fresh" : staffRot == "grind" ? "Grind" : "Normal");
            else ImGui::TextColored(kDim, "-");
            ImGui::TableNextColumn();
            ImGui::PushStyleColor(ImGuiCol_Text, kDim);
            ImGui::TextWrapped("management: the starters' wear and the backups' share of snaps");
            ImGui::PopStyleColor();
        }
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextColored(kGold, "Featured");
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted("Featured players");
        ImGui::TableNextColumn();
        bool mine = planEdit.featured.has_value();
        if (ImGui::Checkbox("##featmine", &mine)) {
            planEdit.featured = mine ? std::optional<std::vector<std::string>>(staff.featured) : std::nullopt;
            changed = true;
        }
        ImGui::SameLine();
        if (mine) {
            // up to two of your skill players
            std::vector<const Player*> skill;
            for (const Player* p : w().on_team(me(), Status::Roster))
                if (p->group == "WR" || p->group == "TE" || p->group == "RB") skill.push_back(p);
            std::sort(skill.begin(), skill.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
            auto& f = *planEdit.featured;
            while (f.size() < 2) f.push_back("");
            for (std::size_t k = 0; k < 2; ++k) {
                ImGui::PushID(static_cast<int>(k));
                const Player* cur = w().player(f[k]);
                ImGui::SetNextItemWidth(160);
                if (ImGui::BeginCombo("##f", cur ? cur->name().c_str() : "(none)")) {
                    if (ImGui::Selectable("(none)", !cur)) { f[k].clear(); changed = true; }
                    for (const Player* p : skill)
                        if (ImGui::Selectable(fmt("%s %s %d", p->group.c_str(), p->name().c_str(), p->overall).c_str(), cur == p)) {
                            f[k] = p->id;
                            changed = true;
                        }
                    ImGui::EndCombo();
                }
                ImGui::PopID();
                if (k == 0) ImGui::SameLine();
            }
            f.erase(std::remove(f.begin(), f.end(), std::string()), f.end());
        } else {
            ImGui::TextColored(kDim, "staff decide");
        }
        ImGui::TableNextColumn();
        if (last) {
            std::string names;
            for (const auto& id : staff.featured) names += (names.empty() ? "" : ", ") + (w().player(id) ? w().player(id)->last : id);
            ImGui::TextUnformatted(names.c_str());
        } else {
            ImGui::TextColored(kDim, "-");
        }
        ImGui::TableNextColumn();
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("kept in the plan; nothing reads it yet (the sim has no featured-player field)");
        ImGui::PopStyleColor();
        ImGui::EndTable();
    }
    if (changed) {
        const std::string err = s->set_plan(planEdit);
        message = err.empty() ? (planEdit.empty() ? "Game plan: your staff decide everything" : "Game plan saved: used from your next game") : "Game plan: " + err;
        if (!err.empty()) planEdit = s->plan_choice();
    }
    ImGui::Dummy(ImVec2(0, 6));
    ImGui::BeginDisabled(planEdit.empty());
    if (ImGui::Button("Hand it all back to the staff")) {
        planEdit = PlanChoice{};
        s->set_plan(planEdit);
        message = "Game plan: your staff decide everything";
    }
    ImGui::EndDisabled();
    if (last && (last->used.blitzRate != last->staff.blitzRate || last->usedDials.qb != last->staffDials.qb || last->used.passRate != last->staff.passRate ||
                 last->used.manRate != last->staff.manRate)) {
        ImGui::SameLine();
        ImGui::TextColored(kDim, "Last game (week %d vs %s) used: pass %.0f%%, blitz %.0f%%, man %.0f%%, dials QB %+d / D %+d / carriers %+d / returners %+d",
                           last->week, last->opponent.c_str(), last->used.passRate * 100, last->used.blitzRate * 100, last->used.manRate * 100,
                           last->usedDials.qb, last->usedDials.defence, last->usedDials.carriers, last->usedDials.returners);
    }
}

void App::injuries()
{
    stop_banner();
    ImGui::Checkbox("Include reserve lists", &includeReserve);
    std::vector<const Player*> list;
    for (const Player* p : w().on_team(me(), Status::Roster))
        if (w().files.at(p->id).injuryGames > 0 || w().files.at(p->id).playingThrough) list.push_back(p);
    if (includeReserve)
        for (const Player* p : w().on_team(me(), Status::Reserve)) list.push_back(p);
    if (list.empty()) { ImGui::TextColored(kDim, "Nobody hurt."); return; }
    if (ImGui::BeginTable("inj", 8, kTable)) {
        for (const char* c : {"Name", "Pos", "Injury", "Type", "Tier", "Expected out", "List", "Note"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const Player* p : list) {
            const PlayerFile& f = w().files.at(p->id);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            player_link(p->id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f.injuryPart.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f.injuryType.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f.injuryTier.c_str());
            ImGui::TableNextColumn();
            if (f.injuryGames > 0) ImGui::Text("%.0f-%.0f games", f.injuryLo, f.injuryHi);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->status == Status::Reserve ? to_string(f.reserve) : "Active");
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", f.playingThrough ? "playing through it" : f.reinjuryUntil > w().today ? "re-injury window" : "");
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Staff, Scouting

void App::staff_chart()
{
    ImGui::TextColored(kDim, "Staff are AI-run in the prototype (hiring, duties and practice are delegated). Tick two of a kind to compare (#102); the bell follows (#101).");
    // whose staff: yours, or any club's (to compare across clubs)
    std::vector<std::string> clubs = {me()};
    for (const auto& t : w().L.teams)
        if (t.id != me()) clubs.push_back(t.id);
    staffTeam = std::clamp(staffTeam, 0, static_cast<int>(clubs.size()) - 1);
    ImGui::SetNextItemWidth(220);
    if (ImGui::BeginCombo("Club##staffclub", staffTeam == 0 ? "Yours" : tname(clubs[static_cast<std::size_t>(staffTeam)]).c_str())) {
        for (int i = 0; i < static_cast<int>(clubs.size()); ++i)
            if (ImGui::Selectable(i == 0 ? "Yours" : tname(clubs[static_cast<std::size_t>(i)]).c_str(), i == staffTeam)) staffTeam = i;
        ImGui::EndCombo();
    }
    const std::string club = clubs[static_cast<std::size_t>(staffTeam)];
    if (ImGui::BeginTable("staff", 6, kTable)) {
        for (const char* c : {"", "Name", "Role", "Age", "Fit for role", "Follow"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const auto& st : w().st.staff) {
            if (st.teamId != club) continue;
            ImGui::PushID(st.id.c_str());
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            bool on = std::find(cmpSel.begin(), cmpSel.end(), st.id) != cmpSel.end();
            if (ImGui::Checkbox("##cmp", &on)) {
                if (on) {
                    cmpSel.push_back(st.id);
                    if (cmpSel.size() > 2) cmpSel.erase(cmpSel.begin()); // two at a time, as for players
                } else cmpSel.erase(std::remove(cmpSel.begin(), cmpSel.end(), st.id), cmpSel.end());
            }
            ImGui::TableNextColumn();
            ImGui::Text("%s %s", st.first.c_str(), st.last.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(st.role.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", st.age);
            ImGui::TableNextColumn();
            if (club == me()) {
                auto it = st.roleFit.find(st.role);
                ImGui::Text("%.1f", it == st.roleFit.end() ? 0.0 : it->second);
            } else ImGui::TextColored(kDim, "(their club)");
            ImGui::TableNextColumn();
            follow_bell(st.id);
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
    if (cmpSel.size() == 2) { // #102: the side by side, as your club sees them
        ImGui::SeparatorText("Compare");
        const OJson c = s->compare(cmpSel[0], cmpSel[1]);
        if (c.contains("error")) ImGui::TextColored(kRed, "%s", c.at("error").get<std::string>().c_str());
        else if (ImGui::BeginTable("cmp", 3, kTable)) {
            ImGui::TableSetupColumn("");
            ImGui::TableSetupColumn(c.at("a").at("name").get<std::string>().c_str());
            ImGui::TableSetupColumn(c.at("b").at("name").get<std::string>().c_str());
            ImGui::TableHeadersRow();
            std::string cmpSection;
            for (const auto& r : c.at("rows")) {
                auto str = [](const OJson& x) { return x.is_string() ? x.get<std::string>() : x.dump(); };
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                if (r.at("section").get<std::string>() != cmpSection) {
                    cmpSection = r.at("section").get<std::string>();
                    ImGui::TextColored(kGold, "%s", cmpSection.c_str());
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                }
                ImGui::TextUnformatted(r.at("label").get<std::string>().c_str());
                const std::string better = r.at("better").get<std::string>();
                ImGui::TableNextColumn();
                ImGui::TextColored(better == "a" ? kGreen : ImVec4(1, 1, 1, 1), "%s", str(r.at("a")).c_str());
                ImGui::TableNextColumn();
                ImGui::TextColored(better == "b" ? kGreen : ImVec4(1, 1, 1, 1), "%s", str(r.at("b")).c_str());
            }
            ImGui::EndTable();
        }
    }
    if (club != me()) return;
    ImGui::SeparatorText("Who handles what");
    for (const auto& [duty, holders] : w().teams.at(me()).duties) {
        std::string h;
        for (const auto& id : holders)
            for (const auto& st : w().st.staff)
                if (st.id == id) h += (h.empty() ? "" : ", ") + st.first + " " + st.last;
        ImGui::BulletText("%s: %s", duty.c_str(), h.c_str());
    }
}

void App::staff_log()
{
    ImGui::TextColored(kDim, "Everything your staff decided for you (newest first).");
    const auto& log = s->staff_log();
    if (ImGui::BeginTable("slog", 2, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::TableSetupColumn("What", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin(static_cast<int>(log.size()));
        while (clip.Step())
            for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                const StaffNote& n = log[log.size() - 1 - static_cast<std::size_t>(i)];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", date_label(n.day).c_str());
                ImGui::TableNextColumn();
                ImGui::TextWrapped("%s", n.text.c_str());
            }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Transactions: expiring contracts

void App::expiring_screen()
{
    stop_banner();
    const auto list = s->expiring();
    const int stopDay = expiring_stop_day(w());
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("Players whose contracts end this league year. Decide each (re-sign, tag, tender, let walk) by the Expiring contracts stop "
                       "(%s); then your staff take their own word for the rest. Re-sign: your staff negotiate at the negotiating window (his "
                       "ask is below). Tag / tender: one year at the set price. Let walk: he leaves in free agency.",
                       date_label(stopDay).c_str());
    ImGui::PopStyleColor();
    if (list.empty()) {
        ImGui::TextColored(kDim, "No expiring contracts.");
        return;
    }
    int open = 0;
    for (const auto& e : list) open += e.decided.empty();
    ImGui::BeginDisabled(open == 0);
    if (ImGui::Button(fmt("Take the staff's word on the %d open", open).c_str())) {
        const int n = s->expiring_use_staff();
        message = fmt("%d decided by your staff's recommendation", n);
    }
    ImGui::EndDisabled();
    if (ImGui::BeginTable("expiring", 9, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Player", "Pos", "Age", "Ovr", "Class", "His ask", "Staff say", "Decided"}) ImGui::TableSetupColumn(c);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        for (const auto& e : list) {
            const Player* p = w().player(e.playerId);
            if (!p) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            player_link(p->id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->age);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->overall);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(e.freeAgentClass == "ufa" ? "UFA" : e.freeAgentClass == "rfa" ? "RFA" : e.freeAgentClass == "erfa" ? "ERFA" : e.freeAgentClass.c_str());
            ImGui::TableNextColumn();
            if (e.askApy > 0) ImGui::Text("%s x %d", money(e.askApy).c_str(), e.askYears);
            else ImGui::TextColored(kDim, "-");
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(e.choice.c_str());
            if (ImGui::IsItemHovered() && !e.why.empty()) ImGui::SetTooltip("%s\nvalue of a re-sign %.1f, tag %.1f, tender %.1f", e.why.c_str(), e.priceResign,
                                                                           e.priceTag, e.priceTender);
            ImGui::TableNextColumn();
            if (e.decided.empty()) ImGui::TextColored(kRed, "open");
            else ImGui::TextColored(kGreen, "%s", e.decided.c_str());
            ImGui::TableNextColumn();
            ImGui::PushID(p->id.c_str());
            if (ImGui::SmallButton("talk")) {
                negPlayer = p->id;
                negLoaded = false;
                negResult.clear();
                go("Transactions", "Negotiation");
            }
            ImGui::SameLine();
            for (const char* c : {"re-sign", "tag", "tender", "let walk"}) {
                if (ImGui::SmallButton(std::string(c) == "let walk" ? "walk" : c)) {
                    const std::string err = s->decide_expiring_contract(p->id, c);
                    message = err.empty() ? p->name() + ": " + c : p->name() + ": " + err;
                }
                ImGui::SameLine();
            }
            ImGui::NewLine();
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Transactions: negotiation

void App::negotiation()
{
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("Extend or re-sign one of your players: his agent's ask (and why), then your offer. Check asks whether he'd sign "
                       "(nothing happens); Offer makes it - he signs if he accepts. A lowball costs you reputation (hard ball).");
    ImGui::PopStyleColor();
    // the player: expiring first, then by contract end
    std::vector<std::pair<int, const Player*>> mine;
    for (const Player* p : w().on_team(me(), Status::Roster)) {
        auto c = w().contracts.find(p->id);
        mine.push_back({c == w().contracts.end() ? 0 : c->second.last_real_season(), p});
    }
    std::stable_sort(mine.begin(), mine.end(), [](const auto& a, const auto& b) { return a.first != b.first ? a.first < b.first : a.second->overall > b.second->overall; });
    const Player* cur = w().player(negPlayer);
    if (!cur || cur->teamId != me()) cur = nullptr;
    ImGui::SetNextItemWidth(420);
    if (ImGui::BeginCombo("Player", cur ? fmt("%s %s (%d)", cur->position.c_str(), cur->name().c_str(), cur->overall).c_str() : "(pick a player)")) {
        for (const auto& [last, p] : mine)
            if (ImGui::Selectable(fmt("%s %s (%d) - through %d", p->position.c_str(), p->name().c_str(), p->overall, last).c_str(), p == cur)) {
                negPlayer = p->id;
                negResult.clear();
                negLoaded = false;
            }
        ImGui::EndCombo();
    }
    if (!cur) return;
    auto c = w().contracts.find(cur->id);
    if (c != w().contracts.end())
        ImGui::Text("Now: %s a year through %d", money(c->second.apy()).c_str(), c->second.last_real_season());
    ImGui::TextColored(kDim, "Your cap room this season: %s (a deal has to fit it)", money(cap_room(w(), me(), cap_season(w()))).c_str());
    const Ask a = s->ask(cur->id, negOffer.promises);
    if (!negLoaded) { // start the offer at his ask
        negOffer = Offer{};
        negOffer.years = std::max(1, a.years);
        negOffer.apy = a.apy;
        negLoaded = true;
    }
    ImGui::SeparatorText("His ask");
    if (!a.willing) ImGui::TextColored(kRed, "He won't talk now: %s", a.why.c_str());
    else {
        ImGui::Text("%s a year for %d year%s", money(a.apy).c_str(), a.years, a.years == 1 ? "" : "s");
        if (a.guaranteed > 0) ImGui::Text("Guaranteed: %s (%s)", money(a.guaranteed).c_str(), a.band.c_str());
        if (!a.why.empty()) ImGui::TextColored(kDim, "%s", a.why.c_str());
        for (const auto& r : a.reasons)
            if (std::abs(r.share) >= 0.005) ImGui::BulletText("%s: %+.0f%%", r.key.c_str(), r.share * 100.0);
        if (!a.comparables.empty()) {
            std::string comp;
            for (const auto& x : a.comparables) {
                const Player* q = w().player(x); // a player id, or already words
                std::string t = x;
                if (q) {
                    auto qc = w().contracts.find(q->id);
                    t = q->position + " " + q->name() + (qc != w().contracts.end() ? " (" + money(qc->second.apy()) + " a year)" : "");
                }
                comp += (comp.empty() ? "" : "; ") + t;
            }
            ImGui::TextColored(kDim, "His agent points to: %s", comp.c_str());
        }
    }
    ImGui::SeparatorText("Your offer");
    float apyM = static_cast<float>(static_cast<double>(negOffer.apy) / 1e6);
    ImGui::SetNextItemWidth(200);
    if (ImGui::InputFloat("Per year ($M)", &apyM, 0.25f, 1.0f, "%.2f")) negOffer.apy = static_cast<Money>(std::max(0.0f, apyM) * 1e6);
    ImGui::SetNextItemWidth(200);
    ImGui::SliderInt("Years", &negOffer.years, 1, 6);
    static const char* shapes[] = {"cap_friendly", "even", "team_friendly", "max_guarantees"};
    static const char* shapeNames[] = {"Cap-friendly (back-loaded)", "Even", "Team-friendly", "Max guarantees"};
    int sh = 1;
    for (int i = 0; i < 4; ++i)
        if (negOffer.shape == shapes[i]) sh = i;
    ImGui::SetNextItemWidth(260);
    if (ImGui::Combo("Shape", &sh, shapeNames, 4)) negOffer.shape = shapes[sh];
    ImGui::SetNextItemWidth(200);
    ImGui::SliderInt("Void years", &negOffer.voidYears, 0, 4);
    for (const char* pr : {"start", "no_trade", "extension"}) {
        bool on = std::find(negOffer.promises.begin(), negOffer.promises.end(), pr) != negOffer.promises.end();
        if (ImGui::Checkbox(fmt("Promise: %s", std::string(pr) == "start" ? "he starts" : std::string(pr) == "no_trade" ? "no trade" : "a later extension").c_str(), &on)) {
            if (on) negOffer.promises.push_back(pr);
            else negOffer.promises.erase(std::remove(negOffer.promises.begin(), negOffer.promises.end(), std::string(pr)), negOffer.promises.end());
        }
        ImGui::SameLine();
    }
    ImGui::NewLine();
    if (ImGui::Button("Check", ImVec2(120, 0))) {
        const NegotiationResult r = s->check_offer(cur->id, negOffer);
        negResult = (r.accepted ? "He'd sign: " : "He wouldn't: ") + r.message;
    }
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.45f, 0.25f, 1));
    if (ImGui::Button("Offer", ImVec2(120, 0))) {
        const NegotiationResult r = s->offer_extension(cur->id, negOffer);
        negResult = r.accepted ? "Signed: " + cur->name() + fmt(", %d year%s at %s a year", negOffer.years, negOffer.years == 1 ? "" : "s", money(negOffer.apy).c_str())
                               : "No deal: " + r.message;
        negLoaded = !r.accepted; // a signed deal: the next ask starts fresh
    }
    ImGui::PopStyleColor();
    if (!negResult.empty()) ImGui::TextColored(negResult.rfind("Signed", 0) == 0 || negResult.rfind("He'd", 0) == 0 ? kGreen : kRed, "%s", negResult.c_str());
}

void App::draft_room()
{
    stop_banner();
    const DraftClock c = s->draft_clock();
    const int year = w().upcoming_draft_year();
    if (!c.live) {
        bool any = false;
        for (const auto& d : w().draftHistory) any = any || d.year == year;
        if (has_draft_today()) ImGui::TextColored(kDim, "Today's picks are all made. Continue goes on to the next day.");
        else ImGui::TextColored(kDim, "The draft room opens on draft days (the Draft stops: round 1, then rounds 2-3, then the rest).");
        if (!any) return;
    } else {
        const std::string owner = tname(c.owner);
        ImGui::TextColored(c.yours ? kGold : ImVec4(1, 1, 1, 1), "Round %d, pick %d: %s %s", c.round, c.number, owner.c_str(),
                           c.yours ? "- you're on the clock" : "on the clock");
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%d picks left today (round%s %s), %d of them yours. Next pick makes one pick; Finish today lets every team, yours "
                           "included, make the rest.",
                           c.left, c.firstRound == c.lastRound ? "" : "s",
                           (c.firstRound == c.lastRound ? std::to_string(c.firstRound) : fmt("%d-%d", c.firstRound, c.lastRound)).c_str(), c.yoursLeft);
        ImGui::PopStyleColor();
        if (!c.yours && c.yoursLeft > 0) {
            if (ImGui::Button("To my pick")) start_job("Picks until yours is on the clock", [this] { s->draft_to_mine(); });
            ImGui::SameLine();
        }
        if (c.yours) {
            if (ImGui::Button("Let my staff pick")) start_job("Your staff pick", [this] { s->draft_next(); });
            ImGui::SameLine();
        }
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.45f, 0.20f, 0.18f, 1));
        if (ImGui::Button("Finish today (staff pick for you)")) start_continue();
        ImGui::PopStyleColor();
    }
    if (!draftMsg.empty()) ImGui::TextColored(kRed, "%s", draftMsg.c_str());
    ImGui::Dummy(ImVec2(0, 4));
    const float h = ImGui::GetContentRegionAvail().y;
    const float wHalf = ImGui::GetContentRegionAvail().x * 0.55f;
    // your board
    ImGui::BeginChild("board", ImVec2(wHalf, h));
    ImGui::TextColored(kGold, "Your board");
    ImGui::SameLine();
    ImGui::TextColored(kDim, "(your scouts' order; players still there; Tier = his round grade, vs = the consensus rank minus yours)");
    // #38: the public rank of each prospect (read once per pick, not every frame)
    static int consDay = -1;
    static std::size_t consPicks = 0;
    static std::map<std::string, int> cons;
    if (consDay != w().today || consPicks != w().draftHistory.size()) {
        consDay = w().today;
        consPicks = w().draftHistory.size();
        cons.clear();
        for (const auto& e : consensus_on(w(), 0, -1)) cons[e.playerId] = e.rank;
    }
    if (ImGui::BeginTable("board", c.yours ? 10 : 9, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* col : {"#", "Player", "Pos", "Age", "Ovr", "Pot", "Tier", "vs", "Grade"}) ImGui::TableSetupColumn(col);
        if (c.yours) ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 64);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        int shown = 0;
        for (const auto& b : s->draft_board()) {
            const Player* p = w().player(b.playerId);
            if (!p) continue;
            if (++shown > 80) break;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%d", b.rank);
            ImGui::TableNextColumn();
            player_link(p->id);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->age);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->overall);
            ImGui::TableNextColumn();
            ImGui::Text("%d", p->potential(w().pd));
            ImGui::TableNextColumn();
            {
                const int tier = tier_of_value(w(), b.value);
                ImGui::TextUnformatted(tier <= 7 ? fmt("R%d", tier).c_str() : tier == 8 ? "PFA" : "-");
            }
            ImGui::TableNextColumn();
            {
                const int cr = cons.count(p->id) ? cons.at(p->id) : 0;
                if (cr > 0 && cr <= 200) ImGui::TextColored(cr - b.rank >= 15 ? kGold : kDim, "%+d", cr - b.rank);
                else ImGui::TextColored(kDim, "UR");
            }
            ImGui::TableNextColumn();
            if (c.yours) ImGui::TextUnformatted(s->pick_preview(p->id).letter.c_str()); // #76 Q6: your staff's grade before you confirm
            if (c.yours) {
                ImGui::TableNextColumn();
                ImGui::PushID(p->id.c_str());
                if (ImGui::SmallButton("Draft")) {
                    const std::string id = p->id;
                    start_job("Your pick", [this, id] {
                        const std::string err = s->draft_pick(id);
                        draftMsg = err.empty() ? "" : "Pick failed: " + err;
                    });
                }
                ImGui::PopID();
            }
        }
        ImGui::EndTable();
    }
    ImGui::EndChild();
    ImGui::SameLine();
    // the picks so far
    ImGui::BeginChild("picks", ImVec2(0, h));
    ImGui::TextColored(kGold, "The picks");
    if (ImGui::BeginTable("picks", 8, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* col : {"Pick", "Rd", "Team", "Player", "Pos", "Tag", "Grades", "Why"}) ImGui::TableSetupColumn(col);
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableHeadersRow();
        const auto& hist = w().draftHistory;
        for (auto it = hist.rbegin(); it != hist.rend(); ++it) {
            const auto& d = *it;
            if (d.year != year) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(d.team == me() ? kGold : ImVec4(1, 1, 1, 1), "%d", d.number);
            ImGui::TableNextColumn();
            ImGui::Text("%d", d.round);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(d.team.c_str());
            ImGui::TableNextColumn();
            player_link(d.playerId);
            ImGui::TableNextColumn();
            if (const Player* p = w().player(d.playerId)) ImGui::TextUnformatted(p->position.c_str());
            // #38 6: reach or steal against the consensus and your board; #76: the instant grades; #109: the reason
            ImGui::TableNextColumn();
            const PickTags tags = s->pick_tags_of(d);
            ImGui::TextColored(kDim, "%s%s%s", tags.consensus.c_str(), tags.yours.empty() ? "" : " / ", tags.yours.c_str());
            ImGui::TableNextColumn();
            std::string grades;
            if (const PickGrade* g = s->pick_grades(d.playerId))
                for (const auto& n : g->night) grades += (grades.empty() ? "" : " ") + n.grader.substr(0, 1) + ":" + n.letter;
            ImGui::TextUnformatted(grades.c_str());
            if (ImGui::IsItemHovered())
                if (const PickGrade* g = s->pick_grades(d.playerId)) {
                    std::string tip;
                    for (const auto& n : g->night) tip += n.grader + " " + n.letter + ": " + n.reason + "\n";
                    ImGui::SetTooltip("%s", tip.c_str());
                }
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", d.reason.c_str());
        }
        ImGui::EndTable();
    }
    ImGui::EndChild();
}

void App::draft_results()
{
    stop_banner();
    int year = 0;
    for (const auto& d : w().draftHistory) year = std::max(year, d.year);
    if (!year) { ImGui::TextColored(kDim, "No draft yet."); return; }
    ImGui::Text("The %d draft: the first round and your picks", year);
    // #76 your class's grades; #109 the analysts' mocks against what happened
    for (const ClassGrade* cg : team_classes(w(), me()))
        if (cg->year == year) {
            std::string line;
            for (const auto& n : cg->night) line += (line.empty() ? "" : ", ") + n.grader + " " + n.letter;
            ImGui::TextColored(kGold, "Your class on draft night: %s%s", line.c_str(), cg->locked ? (", 3-year hindsight " + cg->grade3).c_str() : "");
        }
    for (const auto& r : mock_track_records(w()))
        if (r.mocks > 0) ImGui::TextColored(kDim, "%s: %.1f of 32 first-rounders right, %.1f exact (%d drafts)", r.name.c_str(), r.right, r.exact, r.mocks);
    if (ImGui::BeginTable("draft", 8, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Pick", "Round", "Team", "Player", "Pos", "Note", "Grades", "Why"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const auto& d : w().draftHistory) {
            if (d.year != year || (d.team != me() && d.round > 1)) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(d.team == me() ? kGold : ImVec4(1, 1, 1, 1), "%d", d.number);
            ImGui::TableNextColumn();
            ImGui::Text("%d", d.round);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(d.team.c_str());
            ImGui::TableNextColumn();
            player_link(d.playerId);
            ImGui::TableNextColumn();
            if (const Player* p = w().player(d.playerId)) ImGui::TextUnformatted(p->position.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", d.note.c_str());
            ImGui::TableNextColumn();
            std::string grades;
            if (const PickGrade* g = pick_grade_of(w(), d.playerId)) {
                for (const auto& n : g->night) grades += (grades.empty() ? "" : " ") + n.grader.substr(0, 1) + ":" + n.letter;
                if (!g->career.empty()) grades += "  hindsight " + (g->locked ? g->grade3 : g->career);
            }
            ImGui::TextUnformatted(grades.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", d.reason.c_str());
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- Transactions

void App::free_agency()
{
    stop_banner();
    const int day = s->fa_bidding_day();
    const double within = w().faData.at("ask").value("acceptWithin", 0.03);
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    if (day >= 0)
        ImGui::TextWrapped("Free agency, day %d of %d. Make an offer: at the end of each day he signs with the best offer within reach of his ask "
                                 "(money and structure, then what he wants: role, coaching, contention, your reputation). Rivals raise when they see a "
                                 "contest. A player you bid on is yours: your staff bid for the rest.",
                           day, w().faData.value("activeDays", 40));
    else
        ImGui::TextWrapped("The main market is closed (it runs %d days from the league year's first day). Sign gives a player the contract the "
                                 "market sets for him now.",
                           w().faData.value("activeDays", 40));
    ImGui::PopStyleColor();
    const auto& outcomes = s->fa_outcomes();
    for (std::size_t i = outcomes.size() > 3 ? outcomes.size() - 3 : 0; i < outcomes.size(); ++i)
        ImGui::TextColored(outcomes[i].find("Signed") != std::string::npos ? kGreen : kGold, "%s", outcomes[i].c_str());
    std::vector<std::string> groups = {"All"};
    for (const auto& g : w().pd.groupOrder) groups.push_back(g);
    ImGui::SetNextItemWidth(140);
    if (ImGui::BeginCombo("Position", groups[static_cast<std::size_t>(faGroup)].c_str())) {
        for (int i = 0; i < static_cast<int>(groups.size()); ++i)
            if (ImGui::Selectable(groups[static_cast<std::size_t>(i)].c_str(), i == faGroup)) faGroup = i;
        ImGui::EndCombo();
    }
    std::vector<const Player*> fas;
    for (const auto& p : w().st.players)
        if (p.status == Status::FreeAgent && (faGroup == 0 || p.group == groups[static_cast<std::size_t>(faGroup)])) fas.push_back(&p);
    std::stable_sort(fas.begin(), fas.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
    Money out = 0;
    int nOut = 0;
    for (const auto& o : w().faOffers)
        if (o.team == me()) {
            out += o.apy;
            ++nOut;
        }
    ImGui::SameLine(0, 24);
    ImGui::Text("%zu free agents   Cap room %s; %d offer%s out (%s)", fas.size(), money(cap_room(w(), me(), cap_season(w()))).c_str(), nOut, nOut == 1 ? "" : "s",
                money(out).c_str());
    const float panel = day >= 0 ? 300.0f : 0.0f;
    if (ImGui::BeginTable("fa", 8, kTable, ImVec2(0, std::max(160.0f, ImGui::GetContentRegionAvail().y - panel)))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* c : {"Name", "Pos", "Age", "Ovr", "Last team", "His ask (from you)", "Your offer", ""}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin(static_cast<int>(fas.size()));
        while (clip.Step())
            for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                const Player* p = fas[static_cast<std::size_t>(i)];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                player_link(p->id);
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(p->position.c_str());
                ImGui::TableNextColumn();
                ImGui::Text("%d", p->age);
                ImGui::TableNextColumn();
                ImGui::Text("%d", p->overall);
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", w().files.at(p->id).lastTeam.c_str());
                ImGui::TableNextColumn();
                const Ask a = s->ask(p->id);
                if (a.apy > 0) ImGui::Text("%s x %d", money(a.apy).c_str(), std::max(1, a.years));
                else ImGui::TextColored(kDim, "-");
                ImGui::TableNextColumn();
                if (const FaOffer* o = s->fa_my_offer(p->id)) ImGui::TextColored(kGold, "%s x %d", money(o->apy).c_str(), o->years);
                else if (s->fa_held(p->id)) ImGui::TextColored(kDim, "withdrawn");
                ImGui::TableNextColumn();
                ImGui::PushID(p->id.c_str());
                if (day >= 0) {
                    if (ImGui::SmallButton(p->id == faPlayer ? "> open" : "Offer")) {
                        faPlayer = p->id;
                        faLoaded = false;
                        faResult.clear();
                    }
                } else if (ImGui::SmallButton("Sign")) {
                    const std::string name = p->name();
                    message = s->sign_free_agent(p->id);
                    if (message.empty()) message = "Signed " + name + ": " + money(w().contracts.at(p->id).apy()) + " a year";
                }
                ImGui::PopID();
            }
        ImGui::EndTable();
    }
    if (day < 0) return;
    // the offer panel
    const Player* cur = w().player(faPlayer);
    if (!cur || cur->status != Status::FreeAgent) {
        ImGui::TextColored(kDim, "Pick a player (Offer) to see his ask and who he's considering, and to make an offer.");
        if (!faResult.empty()) ImGui::TextColored(kGold, "%s", faResult.c_str());
        return;
    }
    const Ask a = s->ask(cur->id);
    const FaOffer* mine = s->fa_my_offer(cur->id);
    if (!faLoaded) {
        faOffer = Offer{};
        faOffer.years = mine ? mine->years : std::max(1, a.years);
        faOffer.apy = mine ? mine->apy : a.apy;
        faOffer.shape = mine ? mine->shape : "even";
        faOffer.voidYears = mine ? mine->voidYears : 0;
        faLoaded = true;
    }
    ImGui::SeparatorText(fmt("%s %s, %d, overall %d", cur->position.c_str(), cur->name().c_str(), cur->age, cur->overall).c_str());
    if (ImGui::BeginTable("faoffer", 2, ImGuiTableFlags_SizingStretchSame)) {
        ImGui::TableNextColumn();
        if (a.apy > 0) ImGui::Text("His ask from you: %s a year for %d year%s", money(a.apy).c_str(), std::max(1, a.years), a.years == 1 ? "" : "s");
        if (!a.why.empty()) ImGui::TextColored(kDim, "%s", a.why.c_str());
        ImGui::Text("Fit with you: %s   Interest: %s", overall_fit(w(), me(), cur->id).c_str(), interest_word(w(), me(), cur->id).c_str());
        const auto teams = teams_considering(w(), me(), cur->id);
        if (teams.empty()) ImGui::TextColored(kDim, "No offers in for him that you know of.");
        else {
            ImGui::Text("Teams he's considering (what your staff know):");
            for (const auto& c : teams) ImGui::BulletText("%s: %s", c.team == me() ? "You" : tname(c.team).c_str(), c.word.c_str());
        }
        if (mine) {
            const double pull = offer_pull(w(), *mine);
            ImGui::PushStyleColor(ImGuiCol_Text, pull >= 1.0 - within ? kGreen : kRed);
            if (pull >= 1.0 - within) ImGui::TextWrapped("Your offer is within his reach: he signs tonight unless a rival's pulls harder.");
            else ImGui::TextWrapped("Your offer is short of his reach (%.0f%%): his ask falls each day, but rivals may get there first.", pull * 100.0);
            ImGui::PopStyleColor();
        }
        ImGui::TableNextColumn();
        float apyM = static_cast<float>(static_cast<double>(faOffer.apy) / 1e6);
        ImGui::SetNextItemWidth(200);
        if (ImGui::InputFloat("Per year ($M)", &apyM, 0.25f, 1.0f, "%.2f")) faOffer.apy = static_cast<Money>(std::max(0.0f, apyM) * 1e6);
        ImGui::SetNextItemWidth(200);
        ImGui::SliderInt("Years", &faOffer.years, 1, 6);
        static const char* shapes[] = {"cap_friendly", "even", "team_friendly", "max_guarantees"};
        static const char* shapeNames[] = {"Cap-friendly (back-loaded)", "Even", "Team-friendly", "Max guarantees"};
        int sh = 1;
        for (int i = 0; i < 4; ++i)
            if (faOffer.shape == shapes[i]) sh = i;
        ImGui::SetNextItemWidth(260);
        if (ImGui::Combo("Shape", &sh, shapeNames, 4)) faOffer.shape = shapes[sh];
        ImGui::SetNextItemWidth(200);
        ImGui::SliderInt("Void years", &faOffer.voidYears, 0, 4);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.18f, 0.45f, 0.25f, 1));
        if (ImGui::Button(mine ? "Change offer" : "Make offer")) {
            const std::string err = s->fa_offer(cur->id, faOffer);
            faResult = err.empty() ? fmt("Offer out: %d year%s at %s a year", faOffer.years, faOffer.years == 1 ? "" : "s", money(faOffer.apy).c_str()) : err;
        }
        ImGui::PopStyleColor();
        ImGui::SameLine();
        ImGui::BeginDisabled(!mine);
        if (ImGui::Button("Withdraw")) {
            const std::string err = s->fa_withdraw(cur->id);
            faResult = err.empty() ? "Offer withdrawn (your staff stay off him this league year; other teams still bid)" : err;
        }
        ImGui::EndDisabled();
        ImGui::SameLine();
        const bool been = visited(w(), me(), cur->id);
        ImGui::BeginDisabled(been);
        if (ImGui::Button(been ? "Visited" : "Visit")) {
            const std::string err = s->fa_visit(cur->id);
            faResult = err.empty() ? "He accepted the visit: his interest in you rises" : "Visit: " + err;
        }
        ImGui::EndDisabled();
        if (!faResult.empty()) ImGui::TextWrapped("%s", faResult.c_str());
        ImGui::EndTable();
    }
}

void App::trades()
{
    stop_banner();
    if (w().afterTradeDeadline && w().part() == "regular") ImGui::TextColored(kRed, "The trade deadline has passed.");
    ImGui::SeparatorText("Offers to you");
    bool any = false;
    for (const auto& o : s->offers()) {
        if (!o.open && o.day < w().today - 30) continue;
        any = true;
        ImGui::PushID(o.id);
        std::string give, get;
        for (const auto& id : o.proposal.fromPlayers)
            if (const Player* p = w().player(id)) get += (get.empty() ? "" : ", ") + p->position + " " + p->name() + fmt(" (%d)", p->overall);
        for (const auto& id : o.proposal.toPlayers)
            if (const Player* p = w().player(id)) give += (give.empty() ? "" : ", ") + p->position + " " + p->name() + fmt(" (%d)", p->overall);
        for (const auto& pk : o.proposal.fromPicks) get += (get.empty() ? "" : ", ") + std::string("pick ") + pk;
        for (const auto& pk : o.proposal.toPicks) give += (give.empty() ? "" : ", ") + std::string("pick ") + pk;
        ImGui::TextColored(o.open ? kGold : kDim, "%s: you get %s; you give %s", tname(o.proposal.from).c_str(), get.c_str(), give.c_str());
        ImGui::TextColored(kDim, "  Staff: %s%s   %s", o.staffAccept ? "accept" : "reject", o.staffWhy.empty() ? "" : (" (" + o.staffWhy + ")").c_str(), o.status.c_str());
        if (o.open) {
            if (ImGui::SmallButton("Accept")) { message = s->accept_offer(o.id); if (message.empty()) message = "Trade done."; }
            ImGui::SameLine();
            if (ImGui::SmallButton("Reject")) message = s->reject_offer(o.id);
        }
        ImGui::PopID();
    }
    if (!any) ImGui::TextColored(kDim, "No offers.");
    ImGui::SeparatorText("Propose a trade");
    std::vector<std::string> others;
    for (const auto& t : w().L.teams)
        if (t.id != me()) others.push_back(t.id);
    tradeTeam = std::clamp(tradeTeam, 0, static_cast<int>(others.size()) - 1);
    const std::string them = others[static_cast<std::size_t>(tradeTeam)];
    ImGui::SetNextItemWidth(300);
    if (ImGui::BeginCombo("With", tname(them).c_str())) {
        for (int i = 0; i < static_cast<int>(others.size()); ++i)
            if (ImGui::Selectable(tname(others[static_cast<std::size_t>(i)]).c_str(), i == tradeTeam)) { tradeTeam = i; getSel.clear(); tradeResult.clear(); }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    if (ImGui::Button("Propose")) {
        TradeProposal t;
        t.to = them;
        t.fromPlayers.assign(giveSel.begin(), giveSel.end());
        t.toPlayers.assign(getSel.begin(), getSel.end());
        std::string res;
        const TradeValuation v = s->propose_trade(t, res);
        tradeResult = res.empty() ? "Accepted: trade done." : res;
        if (res.empty()) { giveSel.clear(); getSel.clear(); }
        else tradeResult += fmt("  (they value it: give %.1f, get %.1f)", v.give, v.get);
    }
    if (!tradeResult.empty()) ImGui::TextColored(kGold, "%s", tradeResult.c_str());
    const float half = ImGui::GetContentRegionAvail().x * 0.5f - 6;
    auto side = [&](const char* id, const std::string& team, std::set<std::string>& sel) {
        ImGui::BeginChild(id, ImVec2(half, ImGui::GetContentRegionAvail().y), ImGuiChildFlags_Borders);
        ImGui::TextColored(kGold, "%s", team == me() ? "You give" : ("You get from " + team).c_str());
        auto ps = w().on_team(team, Status::Roster);
        std::stable_sort(ps.begin(), ps.end(), [](const Player* a, const Player* b) { return a->overall > b->overall; });
        for (const Player* p : ps) {
            bool on = sel.count(p->id) > 0;
            if (ImGui::Checkbox(fmt("%s %s %d (%d)##%s", p->position.c_str(), p->name().c_str(), p->overall, p->age, p->id.c_str()).c_str(), &on)) {
                if (on) sel.insert(p->id);
                else sel.erase(p->id);
            }
        }
        ImGui::EndChild();
    };
    side("##give", me(), giveSel);
    ImGui::SameLine();
    side("##get", them, getSel);
}

void App::transaction_log()
{
    // #86: the one log, filtered - by club (a team page's Transactions tab is this opened on the club), type, the other
    // club, season and picks only; kinds in no type are your own club's business ("Other", your club only)
    std::vector<std::string> clubs;
    for (const auto& t : w().L.teams) clubs.push_back(t.id);
    auto club_label = [&](int i) { return i == 0 ? std::string("Your club") : i == 1 ? std::string("League-wide") : tname(clubs[static_cast<std::size_t>(i - 2)]); };
    auto other_label = [&](int i) { return i == 0 ? std::string("Any") : tname(clubs[static_cast<std::size_t>(i - 1)]); };
    const auto types = tx_types(w());
    ImGui::SetNextItemWidth(200);
    if (ImGui::BeginCombo("Club##tx", club_label(txTeam).c_str())) {
        for (int i = 0; i < static_cast<int>(clubs.size()) + 2; ++i)
            if (ImGui::Selectable(club_label(i).c_str(), i == txTeam)) txTeam = i;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(200);
    const std::string typeLabel = txType == 0 ? "Every type" : txType <= static_cast<int>(types.size()) ? types[static_cast<std::size_t>(txType - 1)].label : "Other";
    if (ImGui::BeginCombo("Type##tx", typeLabel.c_str())) {
        if (ImGui::Selectable("Every type", txType == 0)) txType = 0;
        for (int i = 0; i < static_cast<int>(types.size()); ++i)
            if (ImGui::Selectable(types[static_cast<std::size_t>(i)].label.c_str(), txType == i + 1)) txType = i + 1;
        if (ImGui::Selectable("Other (your club only)", txType == static_cast<int>(types.size()) + 1)) txType = static_cast<int>(types.size()) + 1;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(200);
    if (ImGui::BeginCombo("With##tx", other_label(txOther).c_str())) {
        for (int i = 0; i <= static_cast<int>(clubs.size()); ++i)
            if (ImGui::Selectable(other_label(i).c_str(), i == txOther)) txOther = i;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(90);
    ImGui::InputInt("Season (-1 all)", &txSeason, 0);
    ImGui::SameLine();
    ImGui::Checkbox("Picks only", &txPicks);
    TxFilter f;
    f.team = txTeam == 0 ? me() : txTeam == 1 ? std::string() : clubs[static_cast<std::size_t>(txTeam - 2)];
    f.type = txType == 0 ? "" : txType <= static_cast<int>(types.size()) ? types[static_cast<std::size_t>(txType - 1)].id : "other";
    f.other = txOther == 0 ? "" : clubs[static_cast<std::size_t>(txOther - 1)];
    f.season = txSeason;
    f.picksOnly = txPicks;
    f.max = 2000;
    if (!f.team.empty() && !f.other.empty() && (f.type.empty() || f.type == "trades")) {
        ImGui::TextColored(kGold, "%s", s->trades_summary(f.team, f.other).line.c_str());
        if (f.team == me()) {
            const std::string line = s->trade_history_line(f.other);
            if (!line.empty()) ImGui::TextColored(kDim, "On the trade screen: %s", line.c_str());
        }
    }
    const std::vector<TxRow> list = s->transactions(f);
    if (ImGui::BeginTable("tx", 5, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Date", "Club", "Kind", "Player", "Detail"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin(static_cast<int>(list.size()));
        while (clip.Step())
            for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                const TxRow& t = list[static_cast<std::size_t>(i)];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", date_label(t.day).c_str());
                ImGui::TableNextColumn();
                ImGui::Text("%s%s%s", t.team.c_str(), t.other.empty() ? "" : " / ", t.other.c_str());
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(t.kind.c_str());
                ImGui::TableNextColumn();
                ImGui::PushID(i);
                if (!t.playerId.empty()) player_link(t.playerId);
                ImGui::PopID();
                ImGui::TableNextColumn();
                if (!t.trade) {
                    ImGui::TextUnformatted(t.line.c_str());
                    continue;
                }
                // a deal: what each side gave, its GM, the signing grades and the hindsight grade, the winner picked out
                for (const TradeSide& sd : t.sides) {
                    std::string gave;
                    for (const auto& id : sd.players)
                        if (const Player* p = w().player(id)) gave += (gave.empty() ? "" : ", ") + p->position + " " + p->name();
                    for (const auto& id : sd.picks) gave += (gave.empty() ? "" : ", ") + std::string("pick ") + id;
                    std::string signing;
                    for (const auto& g : sd.signing) signing += (signing.empty() ? "" : " ") + g;
                    const bool won = t.winner == sd.team;
                    ImGui::TextColored(won ? kGreen : ImVec4(1, 1, 1, 1), "%s (%s) gave %s · at signing %s · hindsight %s%s", sd.team.c_str(), holder_name(w(), sd.gm).c_str(),
                                       gave.empty() ? "nothing" : gave.c_str(), signing.empty() ? "-" : signing.c_str(), sd.hindsight.empty() ? "-" : sd.hindsight.c_str(),
                                       sd.hindsight.empty() || sd.settled ? "" : " (running)");
                }
                if (t.winner == "even") ImGui::TextColored(kDim, "even");
            }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- League

void App::standings_screen(bool compact)
{
    const Standings& st = table();
    for (const auto& conf : w().L.conferences) {
        if (!compact) ImGui::SeparatorText(conf.name.c_str());
        for (const auto& div : w().L.divisions) {
            if (div.conferenceId != conf.id) continue;
            if (compact) {
                bool ours = false;
                for (const auto& t : div.teams) ours = ours || t == me();
                if (!ours) continue;
            }
            if (ImGui::BeginTable(div.id.c_str(), compact ? 3 : 8, ImGuiTableFlags_Borders | ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingFixedFit)) {
                ImGui::TableSetupColumn(div.name.c_str(), ImGuiTableColumnFlags_WidthFixed, compact ? 200.f : 260.f);
                for (const char* c : {"W-L-T", "Pct", "PF", "PA", "Div", "Conf", "Seed"}) {
                    if (compact && std::strcmp(c, "PF") == 0) break;
                    ImGui::TableSetupColumn(c);
                }
                ImGui::TableHeadersRow();
                std::vector<const TeamRecord*> rows;
                for (const auto& r : st.teams)
                    if (std::find(div.teams.begin(), div.teams.end(), r.teamId) != div.teams.end()) rows.push_back(&r);
                std::stable_sort(rows.begin(), rows.end(), [](const TeamRecord* a, const TeamRecord* b) { return a->divRank && b->divRank ? a->divRank < b->divRank : a->pct() > b->pct(); });
                for (const TeamRecord* r : rows) {
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::TextColored(r->teamId == me() ? kGold : ImVec4(1, 1, 1, 1), "%s", tname(r->teamId).c_str());
                    ImGui::TableNextColumn();
                    ImGui::Text("%d-%d-%d", r->w, r->l, r->t);
                    ImGui::TableNextColumn();
                    ImGui::Text("%.3f", r->pct());
                    if (compact) continue;
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", r->pf);
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", r->pa);
                    ImGui::TableNextColumn();
                    ImGui::Text("%d-%d", r->divW, r->divL);
                    ImGui::TableNextColumn();
                    ImGui::Text("%d-%d", r->confW, r->confL);
                    ImGui::TableNextColumn();
                    if (r->seed) ImGui::Text("%d", r->seed);
                }
                ImGui::EndTable();
            }
        }
    }
    if (!compact && !w().history.empty() && w().history.back().season == w().year.season && w().history.back().complete) {
        const auto& b = w().history.back().bracket;
        ImGui::SeparatorText("Playoffs");
        for (const auto& r : b.rounds) {
            ImGui::TextColored(kGold, "%s", r.name.c_str());
            for (const auto& g : r.games) ImGui::BulletText("%s %d at %s %d", tname(g.away).c_str(), g.awayScore, tname(g.home).c_str(), g.homeScore);
        }
        if (!b.champion.empty()) ImGui::TextColored(kGold, "Champion: %s", tname(b.champion).c_str());
    }
}

void App::schedule()
{
    const int weeks = static_cast<int>(w().year.weekGames.size());
    if (weeks == 0) { ImGui::TextColored(kDim, "No schedule yet."); return; }
    if (!schedule_released(w())) {
        // #132 Q6: before the release day the opponents are known (the formula) but not the dates
        int release = 0;
        for (const auto& e : w().year.events)
            if (e.id == "schedule_release") release = e.day;
        ImGui::TextColored(kDim, "The schedule is released on %s. Your opponents are set by the formula; the dates come then.", date_label(release).c_str());
        if (ImGui::BeginTable("opponents", 2, kTable)) {
            ImGui::TableSetupColumn("Home", ImGuiTableColumnFlags_WidthFixed, 300);
            ImGui::TableSetupColumn("Away", ImGuiTableColumnFlags_WidthFixed, 300);
            ImGui::TableHeadersRow();
            std::vector<std::string> home, away;
            for (const auto& g : w().season.schedule.games) {
                if (g.home == me()) home.push_back(tname(g.away));
                if (g.away == me()) away.push_back(tname(g.home));
            }
            std::sort(home.begin(), home.end());
            std::sort(away.begin(), away.end());
            for (std::size_t i = 0; i < std::max(home.size(), away.size()); ++i) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(i < home.size() ? home[i].c_str() : "");
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(i < away.size() ? away[i].c_str() : "");
            }
            ImGui::EndTable();
        }
        return;
    }
    schedWeek = std::clamp(schedWeek, 1, weeks);
    ImGui::SetNextItemWidth(200);
    ImGui::SliderInt("Week", &schedWeek, 1, weeks);
    ImGui::SameLine();
    if (ImGui::SmallButton("This week")) schedWeek = std::max(1, w().current_week());
    ImGui::SameLine();
    ImGui::TextColored(kDim, "%s", date_label(w().year.weekGames[static_cast<std::size_t>(schedWeek - 1)]).c_str());
    const bool lines = s->lines_on(); // #126: the book's line under the teams
    if (ImGui::BeginTable("sched", lines ? 5 : 4, kTable)) {
        ImGui::TableSetupColumn("Away", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupColumn("Home", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupColumn("Slot", ImGuiTableColumnFlags_WidthFixed, 120); // #132 Q2
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 80);
        if (lines) ImGui::TableSetupColumn("Line", ImGuiTableColumnFlags_WidthFixed, 360);
        ImGui::TableHeadersRow();
        for (const auto& g : w().season.schedule.games) {
            if (g.week != schedWeek) continue;
            const GameResult* r = nullptr;
            for (const auto& x : w().season.results)
                if (x.gameId == g.id) r = &x;
            ImGui::TableNextRow();
            const ImVec4 c = g.home == me() || g.away == me() ? kGold : ImVec4(1, 1, 1, 1);
            ImGui::TableNextColumn();
            ImGui::TextColored(c, "%s%s", tname(g.away).c_str(), r ? fmt("  %d", r->awayScore).c_str() : "");
            ImGui::TableNextColumn();
            ImGui::TextColored(c, "%s%s", tname(g.home).c_str(), r ? fmt("  %d", r->homeScore).c_str() : "");
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s%s", g.slot.c_str(), g.flexed ? " (flexed)" : "");
            ImGui::TableNextColumn();
            ImGui::PushID(g.id.c_str());
            if (r && s->engine().box(g.id) && ImGui::SmallButton("box score")) boxGame = g.id;
            ImGui::PopID();
            if (lines) {
                ImGui::TableNextColumn();
                if (const GameLine* l = s->line(g.id)) {
                    const std::string res = line_result_text(w(), *l), open = line_open_text(w(), *l);
                    ImGui::TextColored(r ? kDim : ImVec4(1, 1, 1, 1), "%s", (res.empty() ? line_text(w(), *l) : res).c_str());
                    if (!open.empty() && res.empty()) {
                        ImGui::SameLine();
                        ImGui::TextColored(kDim, "(%s)", open.c_str());
                    }
                    if (ImGui::IsItemHovered() || ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenBlockedByActiveItem)) {
                        std::string tip;
                        for (const auto& m : l->moves) tip += date_label(m.day).substr(0, 6) + "  " + m.why + "\n";
                        if (!l->weather.empty()) tip += "Forecast: " + l->weather + "\n";
                        char pub[64];
                        std::snprintf(pub, sizeof pub, "Bets on %s: %.0f %%", w().L.team(l->home).name.c_str(), 100.0 * l->publicHome);
                        tip += pub;
                        ImGui::SetTooltip("%s", tip.c_str());
                    }
                } else ImGui::TextColored(kDim, "-");
            }
        }
        ImGui::EndTable();
    }
}

// #126 the futures page: the book's preseason win totals, title and division odds (opened and now), graded at the
// season's end, beside the experts' preseason picks (#55, not built yet), and each team's record against the spread
void App::futures_screen()
{
    if (!s->lines_on()) { ImGui::TextColored(kDim, "Betting lines are off in this league (league setting)."); return; }
    const FuturesBoard* F = s->futures();
    if (!F) { ImGui::TextColored(kDim, "The book opens its futures the Monday before week 1."); return; }
    ImGui::TextColored(kGold, "%s futures, %d", book_name(w()).c_str(), F->season);
    ImGui::TextColored(kDim, "Opened %s, last moved %s. The experts' preseason picks (#55) aren't built yet.", date_label(F->openDay).c_str(), date_label(F->updatedDay).c_str());
    if (F->graded)
        ImGui::Text("Graded: champion %s; win totals %d over, %d under, %d push; off by %.1f wins a team", F->champion.empty() ? "-" : tname(F->champion).c_str(), F->overs, F->unders,
                    F->pushes, F->winTotalMiss);
    auto ml = [](int v) { return v > 0 ? "+" + std::to_string(v) : std::to_string(v); };
    if (ImGui::BeginTable("futures", 8, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 240);
        ImGui::TableSetupColumn("Win total", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Projected", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Title (opened)", ImGuiTableColumnFlags_WidthFixed, 130);
        ImGui::TableSetupColumn("Division (opened)", ImGuiTableColumnFlags_WidthFixed, 130);
        ImGui::TableSetupColumn("ATS", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("O/U", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("Result", ImGuiTableColumnFlags_WidthFixed, 140);
        ImGui::TableHeadersRow();
        std::vector<const FutureRow*> rows;
        for (const auto& r : F->rows) rows.push_back(&r);
        std::stable_sort(rows.begin(), rows.end(), [](const FutureRow* a, const FutureRow* b) { return a->titleChance > b->titleChance; });
        for (const FutureRow* r : rows) {
            const AtsRecord a = s->ats(r->team);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(r->team == me() ? kGold : ImVec4(1, 1, 1, 1), "%s", tname(r->team).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%.1f", r->winTotal);
            ImGui::TableNextColumn();
            ImGui::Text("%.1f", r->projWins);
            ImGui::TableNextColumn();
            ImGui::Text("%s (%s)", ml(r->titleOdds).c_str(), ml(r->titleOddsOpen).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%s (%s)", ml(r->divOdds).c_str(), ml(r->divOddsOpen).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d-%d-%d", a.covers, a.fails, a.pushes);
            ImGui::TableNextColumn();
            ImGui::Text("%d-%d-%d", a.overs, a.unders, a.ouPushes);
            ImGui::TableNextColumn();
            if (F->graded) ImGui::Text("%d wins, %s%s", r->wins, r->winTotalResult.c_str(), r->wonTitle ? ", champion" : r->wonDivision ? ", division" : "");
        }
        ImGui::EndTable();
    }
}

void App::news()
{
    // #118 search: news, the Transaction log and History, results grouped
    ImGui::SetNextItemWidth(320);
    if (ImGui::InputTextWithHint("##search", "Search a name, a team or a season", searchBuf, sizeof searchBuf, ImGuiInputTextFlags_EnterReturnsTrue)) searchFor = searchBuf;
    ImGui::SameLine();
    if (ImGui::Button("Search")) searchFor = searchBuf;
    if (!searchFor.empty()) {
        ImGui::SameLine();
        if (ImGui::SmallButton("Clear search")) { searchFor.clear(); searchBuf[0] = 0; }
        const auto hits = s->search(searchFor);
        if (hits.empty()) ImGui::TextColored(kDim, "Nothing found for \"%s\".", searchFor.c_str());
        std::string group;
        for (std::size_t i = 0; i < hits.size(); ++i) {
            const SearchHit& h = hits[i];
            if (h.group != group) ImGui::TextColored(kGold, "%s", (group = h.group).c_str());
            ImGui::PushID(static_cast<int>(i));
            if (w().player(h.id)) {
                ImGui::Bullet();
                player_link(h.id);
                ImGui::SameLine();
                ImGui::TextColored(kDim, "%s", h.text.c_str());
            } else ImGui::BulletText("%s%s", h.day >= 0 ? (date_label(h.day) + "  ").c_str() : "", h.text.c_str());
            ImGui::PopID();
        }
        ImGui::Separator();
    }
    // #118 the filters (remembered: each change goes to the session), Reset, the headline muting
    NewsPrefs np = s->news_prefs();
    bool changed = false;
    const auto groups = news_groups(w());
    ImGui::TextColored(kDim, "Groups (none ticked = all):");
    for (std::size_t i = 0; i < groups.size(); ++i) {
        bool on = np.groups.count(groups[i].id) > 0;
        if (i % 5 != 0) ImGui::SameLine();
        if (ImGui::Checkbox(groups[i].label.c_str(), &on)) {
            if (on) np.groups.insert(groups[i].id);
            else np.groups.erase(groups[i].id);
            changed = true;
        }
    }
    bool mine = np.team == me();
    if (ImGui::Checkbox("My team only", &mine)) { np.team = mine ? me() : ""; changed = true; }
    ImGui::SameLine();
    changed |= ImGui::Checkbox("My division", &np.myDivision);
    ImGui::SameLine();
    changed |= ImGui::Checkbox("My shortlists", &np.shortlists);
    ImGui::SameLine();
    changed |= ImGui::Checkbox("Following", &np.following);
    ImGui::SameLine();
    if (ImGui::SmallButton("Reset")) s->reset_news();
    if (changed) message = s->set_news_filters(np);
    if (ImGui::TreeNode("Keep out of my headlines (Home card, recap, tickers; your own team's news always shows)")) {
        std::vector<std::string> muted(np.muted.begin(), np.muted.end());
        bool mchanged = false;
        for (const auto& g : groups) {
            bool m = np.muted.count(g.id) > 0;
            if (ImGui::Checkbox(("##mute" + g.id).c_str(), &m)) {
                if (m) muted.push_back(g.id);
                else muted.erase(std::remove(muted.begin(), muted.end(), g.id), muted.end());
                mchanged = true;
            }
            ImGui::SameLine();
            ImGui::TextUnformatted(g.label.c_str());
        }
        if (mchanged) message = s->mute_headlines(muted);
        ImGui::TreePop();
    }
    std::map<std::string, std::string> label;
    for (const auto& g : groups) label[g.id] = g.label;
    if (ImGui::BeginTable("news", 4, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableSetupColumn("Group", ImGuiTableColumnFlags_WidthFixed, 150);
        ImGui::TableSetupColumn("Headline", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        int i = 0;
        for (const NewsRow& it : s->news(400)) {
            ++i;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", date_label(it.day).c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(it.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s%s", label[it.group].c_str(), it.rumour ? " (rumour)" : "");
            ImGui::TableNextColumn();
            ImGui::TextColored(it.tier == "headline" ? kGold : ImVec4(1, 1, 1, 1), "%s", it.headline.c_str());
            if (it.kind == "season_review") { // #124: the headline links to the review
                ImGui::SameLine();
                ImGui::PushID(static_cast<int>(i));
                if (ImGui::SmallButton("Read it")) { go("League", "Season review"); reviewSeason = 0; reviewTeam.clear(); }
                ImGui::PopID();
            }
        }
        ImGui::EndTable();
    }
}

// #124 the season in review: the tabs (the first a club's season, with the team picker), the almanac's seasons
void App::season_review_screen()
{
    const std::vector<int> seasons = s->season_reviews();
    if (seasons.empty()) { ImGui::TextColored(kDim, "The season in review opens the day after the awards."); return; }
    const std::string key = std::to_string(reviewSeason) + "|" + reviewTeam + "|" + std::to_string(w().today);
    if (key != reviewKey) { reviewPage = s->season_review(reviewSeason, reviewTeam); reviewKey = key; }
    if (!reviewPage.is_object()) return;
    const OJson& r = reviewPage;
    ImGui::SetNextItemWidth(120);
    if (ImGui::BeginCombo("Season", std::to_string(r.value("season", 0)).c_str())) {
        for (auto it = seasons.rbegin(); it != seasons.rend(); ++it)
            if (ImGui::Selectable(std::to_string(*it).c_str(), *it == r.value("season", 0))) reviewSeason = *it;
        ImGui::EndCombo();
    }
    ImGui::SameLine(0, 20);
    ImGui::SetNextItemWidth(260);
    const std::string team = r.value("team", "");
    if (ImGui::BeginCombo("Team", team.empty() ? "-" : tname(team).c_str())) {
        for (const auto& t : r.at("picker"))
            if (ImGui::Selectable(t.value("name", "").c_str(), t.value("id", "") == team)) reviewTeam = t.value("id", "");
        ImGui::EndCombo();
    }
    ImGui::TextColored(kGold, "%s", r.value("title", "").c_str());
    if (ImGui::BeginTabBar("##review")) {
        for (const auto& t : r.at("tabs")) {
            if (!ImGui::BeginTabItem((t.value("title", "") + "##" + t.value("id", "")).c_str())) continue;
            ImGui::BeginChild("##reviewTab", ImVec2(0, ImGui::GetContentRegionAvail().y));
            int k = 0;
            for (const auto& sec : t.at("sections")) {
                ImGui::SeparatorText(sec.value("title", "").c_str());
                if (sec.contains("note")) ImGui::TextColored(kDim, "%s", sec.value("note", "").c_str());
                for (const auto& c : sec.at("cards")) {
                    ImGui::PushID(k++);
                    ImGui::TextColored(kGold, "%s", c.value("title", "").c_str());
                    ImGui::TextWrapped("%s", c.value("blurb", "").c_str());
                    for (const auto& l : c.value("links", OJson::array()))
                        if (l.value("kind", "") == "player") { ImGui::SameLine(); player_link(l.value("id", "")); }
                    ImGui::PopID();
                }
            }
            if (ImGui::CollapsingHeader("Not built yet")) {
                for (const auto& n : r.at("notBuilt")) ImGui::BulletText("%s", n.get<std::string>().c_str());
            }
            ImGui::EndChild();
            ImGui::EndTabItem();
        }
        ImGui::EndTabBar();
    }
}

// News -> Voices (#56 posts, #121 the fans' lines and Monday talk radio, #122 community work), and your Q6 social media
// line and #122 community programme.
void App::voices()
{
    const std::string team = voicesLeague ? "" : me();
    ImGui::Checkbox("League (off: my team)", &voicesLeague);
    ImGui::SameLine(0, 30);
    ImGui::Text("Social media line: %s", social_line_label(w(), social_line(w(), me())).c_str());
    for (const char* l : {"open", "careful", "locked"}) {
        ImGui::SameLine();
        if (ImGui::SmallButton(fmt("%s##line", social_line_label(w(), l).c_str()).c_str())) {
            const std::string why = s->set_social_line(l);
            voicesMsg = why;
        }
    }
    ImGui::SameLine(0, 30);
    ImGui::Text("Community programme: %s", community_programme_choice(w(), me()).c_str());
    for (const char* c : {"run", "skip", "staff"}) {
        ImGui::SameLine();
        if (ImGui::SmallButton(fmt("%s##prog", c).c_str())) s->set_community_programme(c);
    }
    if (!voicesMsg.empty()) ImGui::TextColored(kRed, "%s", voicesMsg.c_str());
    const float h = ImGui::GetContentRegionAvail().y;
    ImGui::SeparatorText("Posts");
    if (ImGui::BeginTable("posts", 4, kTable, ImVec2(0, h * 0.45f))) {
        for (const char* c : {"Date", "Player", "Post", "After"}) ImGui::TableSetupColumn(c, std::string(c) == "Post" ? ImGuiTableColumnFlags_WidthStretch : 0);
        ImGui::TableHeadersRow();
        for (const Post* p : posts_feed(w(), team, 300)) {
            const Player* pl = w().player(p->playerId);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", date_label(p->day).c_str());
            ImGui::TableNextColumn();
            ImGui::PushID(static_cast<const void*>(p));
            if (pl) player_link(p->playerId);
            else ImGui::TextUnformatted(p->playerId.c_str());
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::TextColored(p->tone == "positive" ? ImVec4(1, 1, 1, 1) : p->tone == "neutral" ? kDim : kRed, "%s", p->text.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", p->cause.c_str());
        }
        ImGui::EndTable();
    }
    ImGui::SeparatorText("Fans");
    if (ImGui::BeginTable("fanlines", 4, kTable, ImVec2(0, h * 0.25f))) {
        for (const char* c : {"Date", "Team", "Fans", "Line"}) ImGui::TableSetupColumn(c, std::string(c) == "Line" ? ImGuiTableColumnFlags_WidthStretch : 0);
        ImGui::TableHeadersRow();
        for (const FanLine* f : fan_lines(w(), team, 200)) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", date_label(f->day).c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f->team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(f->type.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(f->moved >= 0 ? kGreen : kRed, "%s", f->text.c_str());
        }
        ImGui::EndTable();
    }
    if (const RadioShow* r = latest_radio(w(), me())) {
        ImGui::SeparatorText(fmt("Talk radio, %s", date_label(r->day).c_str()).c_str());
        for (const auto& c : r->calls) ImGui::TextWrapped("%s", c.second.c_str());
    }
    ImGui::SeparatorText("Community work this season");
    for (const CommunityEvent* e : community_events(w(), team, w().year.season)) ImGui::Text("%s  %s", date_label(e->day).c_str(), e->text.c_str());
}

// ---------------------------------------------------------------- pages

// #101 the bell: follow or unfollow anyone (a player, any staff member) or a team; "remind me in 14 days"
void App::follow_bell(const std::string& id)
{
    ImGui::PushID(("bell" + id).c_str());
    if (s->following(id)) {
        if (ImGui::SmallButton("Following (unfollow)")) message = s->unfollow(id);
    } else {
        if (ImGui::SmallButton("Follow")) message = s->follow(id);
        ImGui::SameLine();
        if (ImGui::SmallButton("Remind me in 14 days")) message = s->follow_remind(id, 14);
    }
    ImGui::PopID();
}

// League -> Following (#101): who you follow, a team to follow, the shortlist setting, the latest alerts.
void App::following_screen()
{
    ImGui::TextColored(kDim, "Alerts come only from public news and arrive as FYIs on your to-do list.");
    bool lists = w().follow.shortlists;
    if (ImGui::Checkbox("Tell me about everyone on my shortlists", &lists)) message = s->follow_shortlists(lists);
    std::vector<std::string> clubs;
    for (const auto& t : w().L.teams) clubs.push_back(t.id);
    followTeamPick = std::clamp(followTeamPick, 0, static_cast<int>(clubs.size()) - 1);
    ImGui::SetNextItemWidth(240);
    if (ImGui::BeginCombo("##followteam", tname(clubs[static_cast<std::size_t>(followTeamPick)]).c_str())) {
        for (int i = 0; i < static_cast<int>(clubs.size()); ++i)
            if (ImGui::Selectable(tname(clubs[static_cast<std::size_t>(i)]).c_str(), i == followTeamPick)) followTeamPick = i;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    follow_bell(clubs[static_cast<std::size_t>(followTeamPick)]);
    ImGui::SeparatorText("Following");
    if (s->follows().empty()) ImGui::TextColored(kDim, "Nobody yet: the bell is on every player page, the staff chart and here for teams.");
    for (const FollowEntry& e : s->follows()) {
        ImGui::PushID(e.id.c_str());
        if (e.kind == "team") ImGui::Text("%s", tname(e.id).c_str());
        else if (e.kind == "player") player_link(e.id);
        else if (const Staff* st = find_staff(w(), e.id)) ImGui::Text("%s %s (%s)", st->role.c_str(), st->name().c_str(), st->teamId.empty() ? "out of work" : st->teamId.c_str());
        else ImGui::TextColored(kDim, "%s (gone)", e.id.c_str());
        ImGui::SameLine();
        ImGui::TextColored(kDim, "since %s%s", date_label(e.since).c_str(), e.remindDay >= 0 ? (", reminder " + date_label(e.remindDay)).c_str() : "");
        ImGui::SameLine();
        if (ImGui::SmallButton("Unfollow")) message = s->unfollow(e.id);
        ImGui::PopID();
    }
    ImGui::SeparatorText("Latest alerts");
    const auto& alerts = s->follow_alerts();
    int n = 0;
    for (auto it = alerts.rbegin(); it != alerts.rend() && n < 40; ++it, ++n)
        ImGui::TextWrapped("%s  %s%s", date_label(it->day).c_str(), it->text.c_str(), it->shortlist ? " (shortlist)" : "");
    if (alerts.empty()) ImGui::TextColored(kDim, "No alerts yet.");
}

void App::player_page()
{
    const Player* p = w().player(player);
    if (!p) { ImGui::TextColored(kRed, "Unknown player %s", player.c_str()); return; }
    ImGui::TextColored(kGold, "%s", p->name().c_str());
    ImGui::SameLine();
    ImGui::Text("  %s · %d · %s · overall %d (potential %d) · %s", p->position.c_str(), p->age, p->teamId.empty() ? "no team" : tname(p->teamId).c_str(), p->overall,
                p->overallPotential, to_string(p->status));
    ImGui::TextColored(kDim, "%d'%d\" %d lb · %s · %s · %d years pro", p->body.heightIn / 12, p->body.heightIn % 12, p->body.weightLb, p->college.c_str(), p->archetype.c_str(), p->yearsPro);
    follow_bell(p->id); // #101
    for (const char* v : {"Ratings", "Contract", "Stats", "Game log", "Injuries", "Posts"}) {
        const bool cur = playerView == v;
        if (cur) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.40f, 0.65f, 1));
        if (ImGui::Button(v)) playerView = v;
        if (cur) ImGui::PopStyleColor();
        ImGui::SameLine();
    }
    ImGui::NewLine();
    if (playerView == "Ratings") {
        ImGui::TextColored(kDim, "True ratings (the prototype shows the truth; the fogged view is the real game's).");
        std::map<std::string, std::vector<int>> groups;
        std::vector<std::string> order;
        for (std::size_t i = 0; i < w().pd.ratings.size(); ++i) {
            const auto& d = w().pd.ratings[i];
            if (!groups.count(d.groupLabel)) order.push_back(d.groupLabel);
            groups[d.groupLabel].push_back(static_cast<int>(i));
        }
        if (ImGui::BeginTable("ratings", 4, ImGuiTableFlags_SizingStretchSame)) {
            for (const auto& g : order) {
                ImGui::TableNextColumn();
                ImGui::TextColored(kGold, "%s", g.c_str());
                for (int i : groups[g]) {
                    const int v = p->rating_i(i);
                    ImGui::TextColored(v >= 80 ? kGreen : v < 50 ? kDim : ImVec4(1, 1, 1, 1), "%3d  %s", v, w().pd.ratings[static_cast<std::size_t>(i)].label.c_str());
                }
            }
            ImGui::EndTable();
        }
        ImGui::SeparatorText("Tendencies");
        for (std::size_t i = 0; i < w().pd.tendencies.size() && i < p->tendencies.size(); ++i) {
            ImGui::Text("%3d  %s", p->tendencies[i], w().pd.tendencies[i].label.c_str());
            if (i % 4 != 3) ImGui::SameLine(static_cast<float>((i % 4 + 1) * 230));
        }
    } else if (playerView == "Contract") {
        auto c = w().contracts.find(p->id);
        if (c == w().contracts.end()) ImGui::TextColored(kDim, "No contract.");
        else {
            ImGui::Text("%s contract: %s a year, %zu years, total %s", c->second.kind.c_str(), money(c->second.apy()).c_str(), c->second.years.size(), money(c->second.total_value()).c_str());
            if (ImGui::BeginTable("con", 3, kTable)) {
                for (const char* h : {"Season", "Base", "Cap hit"}) ImGui::TableSetupColumn(h);
                ImGui::TableHeadersRow();
                for (const auto& y : c->second.years) {
                    ImGui::TableNextRow();
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", y.season);
                    ImGui::TableNextColumn();
                    ImGui::TextUnformatted(money(y.base).c_str());
                    ImGui::TableNextColumn();
                    ImGui::TextUnformatted(money(cap_hit(w(), c->second, y.season)).c_str());
                }
                ImGui::EndTable();
            }
        }
    } else if (playerView == "Stats" || playerView == "Game log") {
        player_stats(*p, playerView == "Game log");
    } else if (playerView == "Posts") { // #56: his recent posts
        const auto posts = player_posts(w(), p->id, 20);
        if (posts.empty()) ImGui::TextColored(kDim, "No posts.");
        for (const Post* x : posts) ImGui::TextWrapped("%s  \"%s\"  (after %s)", date_label(x->day).c_str(), x->text.c_str(), x->cause.c_str());
    } else {
        const PlayerFile& f = w().files.at(p->id);
        if (f.injuryGames > 0) ImGui::TextColored(kRed, "Hurt: %s (%s, %s): expected out %.0f-%.0f games", f.injuryPart.c_str(), f.injuryType.c_str(), f.injuryTier.c_str(), f.injuryLo, f.injuryHi);
        else ImGui::TextColored(kGreen, "Healthy%s", f.playingThrough ? " (playing through a minor injury)" : "");
        ImGui::Text("Season wear %.0f%% · fatigue %.0f%% · rust %.0f%%", 100 * f.wear, 100 * f.fatigue, 100 * f.rust);
        ImGui::Text("Concussions in the last three seasons: %zu", f.concussions.size());
        if (f.reinjuryUntil > w().today) ImGui::TextColored(kGold, "Re-injury window (%s) until %s", f.reinjuryPart.c_str(), date_label(f.reinjuryUntil).c_str());
    }
}

void App::box_score(const std::string& gameId)
{
    const SimBoxScore* b = s->engine().box(gameId);
    if (!b) { ImGui::TextColored(kDim, "No box score for this game (played before the sim took over, or by the placeholder)."); return; }
    ImGui::TextColored(kGold, "%s at %s%s", tname(b->away).c_str(), tname(b->home).c_str(), b->playoff ? "  (playoffs)" : fmt("  (week %d)", b->week).c_str());
    if (ImGui::BeginTable("q", 7, ImGuiTableFlags_Borders | ImGuiTableFlags_SizingFixedFit)) {
        for (const char* h : {"", "1", "2", "3", "4", "OT", "Final"}) ImGui::TableSetupColumn(h, ImGuiTableColumnFlags_WidthFixed, h[0] ? 50.f : 280.f);
        ImGui::TableHeadersRow();
        for (int side : {1, 0}) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(tname(side ? b->away : b->home).c_str());
            for (int q = 0; q < 5; ++q) {
                ImGui::TableNextColumn();
                ImGui::Text("%d", b->quarters[static_cast<std::size_t>(side)][static_cast<std::size_t>(q)]);
            }
            ImGui::TableNextColumn();
            ImGui::TextColored(kGold, "%d", b->score[static_cast<std::size_t>(side)]);
        }
        ImGui::EndTable();
    }
    if (b->tieBroken) ImGui::TextColored(kDim, "Tied after overtime with ties off: settled by the bridge (a regular-season overtime can end tied in the sim).");
    const auto& A = b->stats[1];
    const auto& H = b->stats[0];
    auto row = [](const char* what, const std::string& a, const std::string& h) {
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(a.c_str());
        ImGui::TableNextColumn();
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%s", what);
        ImGui::PopStyleColor();
        ImGui::TableNextColumn();
        ImGui::TextUnformatted(h.c_str());
    };
    auto n = [](int v) { return std::to_string(v); };
    auto top = [](fsim::Scalar s) { const int t = static_cast<int>(s); return fmt("%d:%02d", t / 60, t % 60); };
    ImGui::BeginChild("##teamstats", ImVec2(ImGui::GetContentRegionAvail().x * 0.42f, 0), ImGuiChildFlags_AutoResizeY);
    if (ImGui::BeginTable("ts", 3, ImGuiTableFlags_RowBg | ImGuiTableFlags_SizingStretchSame)) {
        row("Total yards", n(A.pass_yards + A.rush_yards), n(H.pass_yards + H.rush_yards));
        row("Passing", fmt("%d/%d %d", A.completions, A.pass_att, A.pass_yards), fmt("%d/%d %d", H.completions, H.pass_att, H.pass_yards));
        row("Rushing", fmt("%d-%d", A.rush_att, A.rush_yards), fmt("%d-%d", H.rush_att, H.rush_yards));
        row("First downs", n(A.first_downs), n(H.first_downs));
        row("Third downs", fmt("%d/%d", A.third_conv, A.third_att), fmt("%d/%d", H.third_conv, H.third_att));
        row("Fourth downs", fmt("%d/%d", A.fourth_conv, A.fourth_att), fmt("%d/%d", H.fourth_conv, H.fourth_att));
        row("Turnovers", n(A.interceptions + A.fumbles_lost), n(H.interceptions + H.fumbles_lost));
        row("Sacks allowed", fmt("%d-%d", A.sacks, A.sack_yards), fmt("%d-%d", H.sacks, H.sack_yards));
        row("Penalties", fmt("%d-%d", A.penalties, A.penalty_yards), fmt("%d-%d", H.penalties, H.penalty_yards));
        row("Field goals", fmt("%d/%d", A.fg_made, A.fg_att), fmt("%d/%d", H.fg_made, H.fg_att));
        row("Punts", n(A.punts), n(H.punts));
        row("Time of possession", top(A.possession_time), top(H.possession_time));
        ImGui::EndTable();
    }
    ImGui::EndChild();
    ImGui::SameLine();
    ImGui::BeginChild("##plays", ImVec2(0, 330), ImGuiChildFlags_Borders);
    ImGui::TextColored(kGold, "Key plays");
    for (const auto& k : b->keyPlays) ImGui::TextWrapped("%s", k.c_str());
    ImGui::EndChild();
    box_players(*b);
}

// ---------------------------------------------------------------- stats tables (box scores, player pages, the data hub)

// One section's table: rows (a player link, or a label) with the section's columns; sorted by its key when asked.
void App::stat_table(const char* id, const StatCat& c, std::vector<StatRow> rows, bool sortByKey, std::size_t maxRows)
{
    rows.erase(std::remove_if(rows.begin(), rows.end(), [&](const StatRow& r) { return !c.has(r.line); }), rows.end());
    if (rows.empty()) return;
    if (sortByKey) std::stable_sort(rows.begin(), rows.end(), [&](const StatRow& a, const StatRow& b) { return c.key(a.line) > c.key(b.line); });
    if (maxRows && rows.size() > maxRows) rows.resize(maxRows);
    const int ncol = static_cast<int>(c.cols.size()) + 1;
    if (!ImGui::BeginTable(id, ncol, ImGuiTableFlags_RowBg | ImGuiTableFlags_BordersInnerH | ImGuiTableFlags_SizingFixedFit)) return;
    ImGui::TableSetupColumn(c.name, ImGuiTableColumnFlags_WidthStretch);
    for (const auto& col : c.cols) ImGui::TableSetupColumn(col.head);
    ImGui::TableHeadersRow();
    for (std::size_t i = 0; i < rows.size(); ++i) {
        const StatRow& r = rows[i];
        ImGui::TableNextRow();
        ImGui::TableNextColumn();
        ImGui::PushID(static_cast<int>(i));
        if (!r.playerId.empty()) player_link(r.playerId);
        else ImGui::TextUnformatted(r.label.c_str());
        if (!r.playerId.empty() && !r.label.empty()) {
            ImGui::SameLine();
            ImGui::TextColored(kDim, "%s", r.label.c_str());
        }
        ImGui::PopID();
        for (const auto& col : c.cols) {
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(col.value(r.line).c_str());
        }
    }
    ImGui::EndTable();
}

// The box score's player stats: each section for both teams, away then home.
void App::box_players(const SimBoxScore& b)
{
    for (int side : {1, 0}) {
        ImGui::BeginChild(side ? "##pa" : "##ph", ImVec2(ImGui::GetContentRegionAvail().x * (side ? 0.5f : 1.0f) - 4, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
        ImGui::TextColored(kGold, "%s", tname(side ? b.away : b.home).c_str());
        std::vector<StatRow> rows;
        for (const auto& pl : b.players[static_cast<std::size_t>(side)]) rows.push_back({pl.playerId.empty() ? "Stand-ins (no backup on the roster)" : "", pl.playerId, pl.line});
        for (const auto& c : stat_cats()) stat_table(fmt("%s%d", c.name, side).c_str(), c, rows, true, 0);
        ImGui::EndChild();
        if (side) ImGui::SameLine();
    }
}

// The seasons the sim has stats for, newest first.
std::vector<int> App::stat_seasons() const
{
    std::set<int> ys;
    for (const auto& [id, b] : s->engine().boxes) ys.insert(b.season);
    return {ys.rbegin(), ys.rend()};
}

void App::season_combo(const char* label, int& season)
{
    const auto seasons = stat_seasons();
    if (seasons.empty()) return;
    if (std::find(seasons.begin(), seasons.end(), season) == seasons.end()) season = seasons.front();
    ImGui::SetNextItemWidth(120);
    if (ImGui::BeginCombo(label, std::to_string(season).c_str())) {
        for (int y : seasons)
            if (ImGui::Selectable(std::to_string(y).c_str(), y == season)) season = y;
        ImGui::EndCombo();
    }
}

// A player's stats: a season's line in each section he has numbers in (one row a season), or one season's games.
void App::player_stats(const Player& p, bool gameLog)
{
    if (!gameLog) {
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("From the sim's games, one row a season (regular season and playoffs).");
    ImGui::PopStyleColor();
        const auto it = s->engine().seasonStats.find(p.id);
        if (it == s->engine().seasonStats.end()) {
            ImGui::TextColored(kDim, "No games in the sim yet.");
            return;
        }
        std::vector<StatRow> rows;
        StatRow career{"Career", "", {}};
        for (const auto& [season, ss] : it->second) {
            rows.push_back({fmt("%d %s (%d g)", season, ss.team.c_str(), ss.games), "", ss.line});
            add_stat_line(career.line, ss.line);
        }
        if (rows.size() > 1) rows.push_back(career);
        for (const auto& c : stat_cats()) stat_table(fmt("ps%s", c.name).c_str(), c, rows, false, 0);
        return;
    }
    season_combo("Season", logSeason);
    std::vector<const SimBoxScore*> games;
    for (const auto& [id, b] : s->engine().boxes)
        if (b.season == logSeason)
            for (const auto& side : b.players)
                for (const auto& pl : side)
                    if (pl.playerId == p.id) games.push_back(&b);
    std::stable_sort(games.begin(), games.end(), [](const SimBoxScore* a, const SimBoxScore* b) {
        return a->playoff != b->playoff ? b->playoff : a->week < b->week;
    });
    if (games.empty()) {
        ImGui::TextColored(kDim, "No sim games for him in %d.", logSeason);
        return;
    }
    std::vector<StatRow> rows;
    for (const SimBoxScore* b : games) {
        const std::size_t side = [&] {
            for (const auto& pl : b->players[0])
                if (pl.playerId == p.id) return std::size_t(0);
            return std::size_t(1);
        }();
        const std::string opp = side == 0 ? b->away : b->home;
        const int us = b->score[side], them = b->score[1 - side];
        StatRow r{fmt("%s %s %s %s %d-%d", b->playoff ? "PO" : fmt("Wk %d", b->week).c_str(), side == 0 ? "vs" : "at", opp.c_str(), us > them ? "W" : us < them ? "L" : "T", us, them), "", {}};
        for (const auto& pl : b->players[side])
            if (pl.playerId == p.id) add_stat_line(r.line, pl.line);
        rows.push_back(r);
    }
    for (const auto& c : stat_cats()) stat_table(fmt("gl%s", c.name).c_str(), c, rows, false, 0);
}

// ---------------------------------------------------------------- Data hub: leaders

void App::leaders_screen()
{
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("League leaders from the sim's games (the data hub's Stats area, #14 D2). Rates need half the leader's volume to qualify.");
    ImGui::PopStyleColor();
    season_combo("Season", leaderSeason);
    ImGui::SameLine();
    ImGui::Checkbox("Your team only", &leadersMine);
    ImGui::SameLine();
    ImGui::Checkbox("Playoffs too", &leadersPlayoffs);
    if (stat_seasons().empty()) {
        ImGui::TextColored(kDim, "No sim games yet.");
        return;
    }
    // this season's totals (regular season, or with the playoffs), and the team he played for
    std::map<std::string, std::pair<std::string, fsim::StatLine>> tot;
    for (const auto& [id, b] : s->engine().boxes) {
        if (b.season != leaderSeason || (b.playoff && !leadersPlayoffs)) continue;
        for (std::size_t side = 0; side < 2; ++side)
            for (const auto& pl : b.players[side]) {
                if (pl.playerId.empty()) continue; // stand-ins
                auto& t = tot[pl.playerId];
                t.first = side == 0 ? b.home : b.away;
                add_stat_line(t.second, pl.line);
            }
    }
    ImGui::BeginChild("##leaders", ImVec2(0, 0));
    const float colW = (ImGui::GetContentRegionAvail().x - 16) / 3.0f;
    int k = 0;
    for (const auto& c : leader_cats()) {
        int most = 0;
        if (c.volume)
            for (const auto& [id, t] : tot) most = std::max(most, c.volume(t.second));
        std::vector<std::tuple<double, std::string, std::string>> list;
        for (const auto& [id, t] : tot) {
            if (leadersMine && t.first != me()) continue;
            if (c.volume && (c.volume(t.second) == 0 || c.volume(t.second) * 2 < most)) continue;
            const double v = c.value(t.second);
            if (v > 0) list.push_back({v, id, t.first});
        }
        std::stable_sort(list.begin(), list.end(), [](const auto& a, const auto& b) { return std::get<0>(a) > std::get<0>(b); });
        if (k % 3) ImGui::SameLine();
        ImGui::BeginChild(fmt("##lc%d", k).c_str(), ImVec2(colW, 0), ImGuiChildFlags_Borders | ImGuiChildFlags_AutoResizeY);
        ImGui::TextColored(kGold, "%s", c.name);
        if (ImGui::BeginTable(fmt("lt%d", k).c_str(), 4, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
            ImGui::TableSetupColumn("#");
            ImGui::TableSetupColumn("Player", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Team");
            ImGui::TableSetupColumn("");
            for (std::size_t i = 0; i < list.size() && i < 10; ++i) {
                const auto& [v, id, team] = list[i];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%zu", i + 1);
                ImGui::TableNextColumn();
                ImGui::PushID(static_cast<int>(i));
                player_link(id);
                ImGui::PopID();
                ImGui::TableNextColumn();
                ImGui::TextColored(team == me() ? kGold : kDim, "%s", team.c_str());
                ImGui::TableNextColumn();
                if (c.decimal) ImGui::Text("%.1f", v);
                else ImGui::Text("%.0f", v);
            }
            if (list.empty()) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "-");
            }
            ImGui::EndTable();
        }
        ImGui::EndChild();
        ++k;
    }
    ImGui::EndChild();
}

// ---------------------------------------------------------------- Data hub: team stats and ranks

void App::team_stats_screen()
{
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("Team stats from the sim's games, a game each (click a heading to sort; ranks are 1 = best).");
    ImGui::PopStyleColor();
    season_combo("Season", teamSeason);
    ImGui::SameLine();
    ImGui::Checkbox("Playoffs too", &leadersPlayoffs);
    struct T {
        int g = 0, w = 0, l = 0, t = 0, pf = 0, pa = 0, yds = 0, pass = 0, rush = 0, allowed = 0, to = 0, take = 0, third = 0, thirdAtt = 0, pen = 0;
        double top = 0;
    };
    std::map<std::string, T> by;
    for (const auto& [id, b] : s->engine().boxes) {
        if (b.season != teamSeason || (b.playoff && !leadersPlayoffs)) continue;
        for (std::size_t side = 0; side < 2; ++side) {
            const auto& me_ = b.stats[side];
            const auto& op = b.stats[1 - side];
            T& t = by[side == 0 ? b.home : b.away];
            t.g++;
            const int us = b.score[side], them = b.score[1 - side];
            (us > them ? t.w : us < them ? t.l : t.t)++;
            t.pf += us;
            t.pa += them;
            t.pass += me_.pass_yards;
            t.rush += me_.rush_yards;
            t.yds += me_.pass_yards + me_.rush_yards;
            t.allowed += op.pass_yards + op.rush_yards;
            t.to += me_.interceptions + me_.fumbles_lost;
            t.take += op.interceptions + op.fumbles_lost;
            t.third += me_.third_conv;
            t.thirdAtt += me_.third_att;
            t.pen += me_.penalty_yards;
            t.top += static_cast<double>(me_.possession_time);
        }
    }
    if (by.empty()) {
        ImGui::TextColored(kDim, "No sim games yet.");
        return;
    }
    // columns: value a game (or a rate); higher is better unless `low`
    struct Col {
        const char* head;
        bool low;
        double (*v)(const T&);
        const char* f;
    };
    static const Col cols[] = {
        {"Pts/G", false, [](const T& t) { return double(t.pf) / t.g; }, "%.1f"},
        {"Allowed", true, [](const T& t) { return double(t.pa) / t.g; }, "%.1f"},
        {"Yds/G", false, [](const T& t) { return double(t.yds) / t.g; }, "%.1f"},
        {"Pass", false, [](const T& t) { return double(t.pass) / t.g; }, "%.1f"},
        {"Rush", false, [](const T& t) { return double(t.rush) / t.g; }, "%.1f"},
        {"Yds allowed", true, [](const T& t) { return double(t.allowed) / t.g; }, "%.1f"},
        {"Giveaways", true, [](const T& t) { return double(t.to); }, "%.0f"},
        {"Takeaways", false, [](const T& t) { return double(t.take); }, "%.0f"},
        {"3rd down", false, [](const T& t) { return t.thirdAtt ? 100.0 * t.third / t.thirdAtt : 0.0; }, "%.0f%%"},
        {"Pen yds/G", true, [](const T& t) { return double(t.pen) / t.g; }, "%.1f"},
        {"TOP/G", false, [](const T& t) { return t.top / t.g / 60.0; }, "%.1f min"},
    };
    constexpr int nc = static_cast<int>(sizeof cols / sizeof cols[0]);
    std::vector<std::pair<std::string, T>> rows(by.begin(), by.end());
    // ranks per column
    std::map<std::string, std::array<int, nc>> rank;
    for (int c = 0; c < nc; ++c) {
        std::vector<std::pair<double, std::string>> v;
        for (const auto& [team, t] : rows) v.push_back({cols[c].low ? -cols[c].v(t) : cols[c].v(t), team});
        std::stable_sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.first > b.first; });
        for (std::size_t i = 0; i < v.size(); ++i) rank[v[i].second][static_cast<std::size_t>(c)] = static_cast<int>(i) + 1;
    }
    if (ImGui::BeginTable("teamstats", nc + 2, kTable | ImGuiTableFlags_Sortable | ImGuiTableFlags_ScrollX | ImGuiTableFlags_SizingFixedFit, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(1, 1);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_NoSort);
        ImGui::TableSetupColumn("Record", ImGuiTableColumnFlags_NoSort);
        for (int c = 0; c < nc; ++c) ImGui::TableSetupColumn(cols[c].head, c == 0 ? ImGuiTableColumnFlags_DefaultSort | ImGuiTableColumnFlags_PreferSortDescending : ImGuiTableColumnFlags_PreferSortDescending);
        ImGui::TableHeadersRow();
        if (ImGuiTableSortSpecs* sp = ImGui::TableGetSortSpecs(); sp && sp->SpecsCount > 0) {
            const int c = sp->Specs[0].ColumnIndex - 2;
            const bool desc = sp->Specs[0].SortDirection == ImGuiSortDirection_Descending;
            if (c >= 0 && c < nc)
                std::stable_sort(rows.begin(), rows.end(), [&](const auto& a, const auto& b) {
                    return desc ? cols[c].v(a.second) > cols[c].v(b.second) : cols[c].v(a.second) < cols[c].v(b.second);
                });
        }
        for (const auto& [team, t] : rows) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(team == me() ? kGold : ImVec4(1, 1, 1, 1), "%s", tname(team).c_str());
            ImGui::TableNextColumn();
            ImGui::Text(t.t ? "%d-%d-%d" : "%d-%d", t.w, t.l, t.t);
            for (int c = 0; c < nc; ++c) {
                ImGui::TableNextColumn();
                ImGui::Text(cols[c].f, cols[c].v(t));
                ImGui::SameLine();
                ImGui::TextColored(kDim, "(%d)", rank[team][static_cast<std::size_t>(c)]);
            }
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- main

struct Args {
    std::string config = "stage4-8", team, screen, view, shot, save, load;
    std::uint64_t seed = 2027;
    int stops = 0, width = 1600, height = 900, picks = 0, toWeek = 0;
    bool toMine = false, planShot = false, toExpiring = false, toFa = false;
    bool shotMode = false;
};

void style()
{
    ImGuiStyle& st = ImGui::GetStyle();
    st.FontScaleMain = 1.25f;
    st.WindowRounding = 0;
    st.FrameRounding = 3;
    st.CellPadding = ImVec2(6, 3);
    st.ItemSpacing = ImVec2(8, 6);
}

} // namespace

int main(int argc, char** argv)
{
    Args a;
    for (int i = 1; i < argc; ++i) {
        const std::string k = argv[i];
        auto val = [&]() { return i + 1 < argc ? std::string(argv[++i]) : std::string(); };
        if (k == "--config") a.config = val();
        else if (k == "--seed") a.seed = std::strtoull(val().c_str(), nullptr, 10);
        else if (k == "--team") a.team = val();
        else if (k == "--stops") a.stops = std::atoi(val().c_str());
        else if (k == "--screen") a.screen = val();
        else if (k == "--view") a.view = val();
        else if (k == "--shot") { a.shot = val(); a.shotMode = true; }
        else if (k == "--save") a.save = val();
        else if (k == "--picks") a.picks = std::atoi(val().c_str());
        else if (k == "--to-my-pick") a.toMine = true;
        else if (k == "--plan") a.planShot = true;
        else if (k == "--to-expiring") a.toExpiring = true;
        else if (k == "--to-fa") a.toFa = true;
        else if (k == "--to-week") a.toWeek = std::atoi(val().c_str());
        else if (k == "--load") a.load = val();
        else if (k == "--size") { a.width = std::atoi(val().c_str()); a.height = std::atoi(val().c_str()); }
    }
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT | FLAG_VSYNC_HINT);
    SetTraceLogLevel(LOG_WARNING);
    InitWindow(a.width, a.height, "Football Sim - UI prototype");
    SetTargetFPS(60);
    SetExitKey(KEY_NULL);
    rlImGuiSetup(true);
    ImGui::GetIO().IniFilename = nullptr; // no imgui.ini next to the exe: the frame is fixed
    style();

    App app;
    if (a.shotMode) {
        // A screenshot check: everything synchronous, then one picture
        SessionOptions o;
        o.config = a.config;
        o.seed = a.seed;
        o.team = a.team;
        if (!a.load.empty()) {
            std::string err;
            app.s = GameSession::load(a.load, err);
            if (!app.s) {
                std::fprintf(stderr, "load failed: %s\n", err.c_str());
                return 2;
            }
            app.on_stop();
            app.message = "Loaded: " + a.load;
        } else {
            app.s = std::make_unique<GameSession>(o);
            app.go("Home", "Calendar");
        }
        for (int k = 0; k < a.stops; ++k) {
            app.s->advance();
            app.on_stop();
        }
        if (a.toExpiring) {
            app.s->fast_forward(expiring_stop_day(app.w()));
            app.on_stop();
        }
        if (a.toWeek > 0) {
            // the stats check: the season simmed through week N (the day after its games)
            const auto& wg = app.w().year.weekGames;
            if (static_cast<int>(wg.size()) >= a.toWeek) app.s->fast_forward(wg[static_cast<std::size_t>(a.toWeek - 1)] + 1);
            app.on_stop();
        }
        if (a.toFa) {
            // the free-agency check: opening day played, then an offer at his ask to the best free agent you can afford
            app.s->fast_forward(app.w().year.nextStart);
            app.s->advance();
            app.on_stop();
            std::vector<const Player*> fas;
            for (const auto& p : app.w().st.players)
                if (p.status == Status::FreeAgent && p.age <= 32) fas.push_back(&p);
            std::stable_sort(fas.begin(), fas.end(), [](const Player* x, const Player* y) { return x->overall > y->overall; });
            const Money room = cap_room(app.w(), app.me(), cap_season(app.w()));
            for (const Player* p : fas) {
                const Ask k = app.s->ask(p->id);
                if (k.apy <= 0 || k.apy * 2 > room) continue;
                Offer bid;
                bid.years = std::max(1, k.years);
                bid.apy = k.apy;
                if (app.s->fa_offer(p->id, bid).empty()) {
                    app.faPlayer = p->id;
                    break;
                }
            }
        }
        // the draft room check: picks made, or picks up to yours
        for (int k = 0; k < a.picks; ++k) app.s->draft_next();
        if (a.toMine) app.s->draft_to_mine();
        if (a.planShot) {
            // the game plan check: a plan of yours (blitz, man, the QB dial, the backs' rotation)
            PlanChoice c;
            c.blitzRate = 0.45;
            c.manRate = 0.20;
            c.qb = 2;
            c.rotation["RB"] = "keep_fresh";
            app.s->set_plan(c);
        }
        if (!a.save.empty()) {
            const std::string err = app.s->save(a.save);
            if (!err.empty()) {
                std::fprintf(stderr, "save failed: %s\n", err.c_str());
                return 2;
            }
        }
        app.stopTime = -10;
        if (!a.screen.empty()) {
            const auto slash = a.screen.find('/');
            app.go(a.screen.substr(0, slash), slash == std::string::npos ? "" : a.screen.substr(slash + 1));
            if (app.screen.empty()) app.screen = "Calendar";
        }
        if (!a.view.empty()) {
            if (app.screen == "Recap") app.recapView = a.view;
            else if (a.view.rfind("player:", 0) == 0) {
                // the starting QB's page
                const auto& chart = app.w().teams.at(app.me()).depth.chart;
                app.player = chart.at("base_off").at("QB").front();
                app.playerView = a.view.substr(7);
            } else if (a.view == "box" && app.s->last_game()) app.boxGame = app.s->last_game()->gameId;
            else if (a.view == "detail") app.keepDetail = true;
            else if (a.view == "saves") app.saveOpen = app.keepSaves = true;
            else if (a.view == "neg") {
                // the negotiation check: the best player whose deal ends first
                const Player* best = nullptr;
                int bestEnd = 1 << 30;
                for (const Player* p : app.w().on_team(app.me(), Status::Roster)) {
                    auto c = app.w().contracts.find(p->id);
                    const int end = c == app.w().contracts.end() ? 1 << 30 : c->second.last_real_season();
                    if (end < bestEnd || (end == bestEnd && best && p->overall > best->overall)) { bestEnd = end; best = p; }
                }
                if (best) app.negPlayer = best->id;
            }
        }
    }
    int frames = 0;
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(Color{24, 26, 31, 255});
        rlImGuiBegin();
        app.frame();
        rlImGuiEnd();
        if (a.shotMode && ++frames == 4) {
            Image img = LoadImageFromScreen();
            ExportImage(img, a.shot.c_str());
            UnloadImage(img);
            EndDrawing();
            break;
        }
        EndDrawing();
    }
    if (app.s) app.s->stop_request = true;
    if (app.worker.joinable()) app.worker.join();
    rlImGuiShutdown();
    CloseWindow();
    return 0;
}
