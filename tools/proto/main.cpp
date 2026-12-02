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
#include "footballmgmt/fa_engine.h"
#include "footballmgmt/free_agency.h"
#include "footballmgmt/game_session.h"
#include "footballmgmt/hub.h"
#include "footballmgmt/hub_play.h"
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
    {"Team", {"Roster", "Depth chart", "Game plan", "Injuries", "Reports"}}, // Reports: the opponent and practice reports (#14 C5)
    {"Staff", {"Staff chart", "Staff log"}},
    {"Scouting", {"Draft room", "Draft results"}},
    {"Transactions", {"Expiring contracts", "Negotiation", "Free agency", "Trades", "Transaction log"}},
    {"League", {"Standings", "Schedule and results", "News"}},
    {"Data hub", {"Stats", "Advanced"}}, // #14 Part C: Stats (traditional) and Advanced (the catalogue)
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
    int logSeason = 0;
    // the data hub (#14 Part C)
    std::string hubStats = "Leaders", hubAdv = "Player card";
    int hubSeason = 0;               // 0 = the default (C4: last season's while this one fills in)
    bool hubCareer = false;          // leaders: every season added up
    std::string hubTeam, hubPlayer;  // the subject of the team tabs / the player card ("" = yours / the first)
    int hubMetric = 0;               // the leaderboard's metric (catalogue index)
    std::string hubGroup;            // the leaderboard's position group ("" = all)
    bool hubSmall = false, hubMine = false, hubRecGame = false;
    std::string hubTidTeam, hubTidTag;
    char hubTidText[64] = "";
    int hubBoxWeek = -1;             // the box scores tab's week (0 = the playoffs, -1 = the latest)
    int hubPctSeason = -1, hubPctWeek = -2, hubPctDay = -1; // a season's ranking, cached
    long long hubPctPlays = -1;
    AnPercentiles hubPct;
    std::vector<nlohmann::json> hubViews; // saved views (saves/hub-views.cfg)
    bool hubViewsLoaded = false;
    char hubViewName[48] = "";
    bool leadersMine = false, leadersPlayoffs = false;
    // screens' state
    int depthPkg = 0;
    bool includeReserve = false, myNewsOnly = false;
    int faGroup = 0, schedWeek = 1, tradeTeam = 1;
    std::set<std::string> giveSel, getSel;
    std::string tradeResult, confirmRelease;
    // #14 C5-C7: the reports, the recap's win probability, search by any stat or metric
    std::string reportView = "Opponent";
    HubFilter faFilter, tradeFilter;
    int tradeFindGroup = 0;
    bool tradeFindOpen = false;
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
    int hub_season();
    const AnPercentiles& hub_pct(int season);
    void hub_season_bar(bool careerOption);
    void hub_views_bar();
    void hub_tabs(const std::vector<const char*>& tabs, std::string& cur);
    bool team_combo(const char* label, std::string& team);
    void dh_stats();
    void dh_advanced();
    void dh_splits();
    void dh_game_logs();
    void dh_records();
    void dh_box_scores();
    void dh_card_block(const char* title, const std::vector<std::pair<std::size_t, std::string>>& rows, const AnPercentiles& P, double warRange);
    void dh_player_card(const std::string& id, int season);
    void dh_player_cards();
    void dh_team_dashboard();
    void dh_leaderboards();
    void dh_tidbits();
    void reports_screen();
    void recap_wp();
    void director_note(bool brief = false);
    bool stat_filter(const char* id, HubFilter& f);
    void stat_cell(const HubFilter& f, int season, const AnPercentiles& P, const std::string& playerId);
    void player_tidbit_lines(const std::string& playerId, std::size_t most);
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
    void news();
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
    else if (screen == "Reports") reports_screen();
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
    else if (screen == "Stats") dh_stats();
    else if (screen == "Advanced") dh_advanced();
    else if (screen == "Schedule and results") schedule();
    else if (screen == "News") news();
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
    if (ng.week) ImGui::Text("Next game: week %d, %s %s (%s)", ng.week, ng.home ? "vs" : "at", tname(ng.opponent).c_str(), record(ng.opponent).c_str());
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
    for (const char* v : {"Our game", "Win probability", "Scores", "Standings", "Around the league"}) {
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
    } else if (recapView == "Win probability") {
        recap_wp();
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
        for (std::size_t i = w().news.size(); i > 0 && n < 30; --i) {
            const NewsItem& it = w().news[i - 1];
            if (it.day < w().today - 8) break;
            if (it.tier != "headline") continue;
            ImGui::BulletText("%s", it.headline.c_str());
            ++n;
        }
        if (!n) ImGui::TextColored(kDim, "No headlines.");
        ImGui::SeparatorText("Notable injuries (upcoming opponents first)");
        const std::string opp = s->next_game().opponent;
        std::vector<const Player*> hurt;
        for (const auto& p : w().st.players)
            if (!p.teamId.empty() && p.status == Status::Roster && w().files.at(p.id).injuryGames >= 2 && p.overall >= 72) hurt.push_back(&p);
        std::stable_sort(hurt.begin(), hurt.end(), [&](const Player* a, const Player* b) { return (a->teamId == opp) > (b->teamId == opp) || ((a->teamId == opp) == (b->teamId == opp) && a->overall > b->overall); });
        for (std::size_t i = 0; i < hurt.size() && i < 12; ++i) {
            const PlayerFile& f = w().files.at(hurt[i]->id);
            ImGui::BulletText("%s %s %s (%d): out about %.0f-%.0f games", hurt[i]->teamId.c_str(), hurt[i]->position.c_str(), hurt[i]->name().c_str(), hurt[i]->overall, f.injuryLo, f.injuryHi);
        }
        ImGui::SeparatorText("Transactions this week");
        n = 0;
        for (std::size_t i = w().log.size(); i > 0 && n < 20; --i) {
            const Transaction& t = w().log[i - 1];
            if (t.day < w().today - 8) break;
            if (t.kind != "trade" && t.kind != "sign" && t.kind != "claim") continue;
            const Player* p = w().player(t.playerId);
            ImGui::BulletText("%s: %s %s%s", t.teamId.c_str(), t.kind.c_str(), p ? (p->position + " " + p->name()).c_str() : "", t.detail.empty() ? "" : (" (" + t.detail + ")").c_str());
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
    if (ng.week) ImGui::Text("Next game: week %d, %s %s", ng.week, ng.home ? "vs" : "at", tname(ng.opponent).c_str());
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
    ImGui::TextColored(kDim, "Staff are AI-run in the prototype (hiring, duties and practice are delegated).");
    if (ImGui::BeginTable("staff", 4, kTable)) {
        for (const char* c : {"Name", "Role", "Age", "Fit for role"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        for (const auto& st : w().st.staff) {
            if (st.teamId != me()) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::Text("%s %s", st.first.c_str(), st.last.c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(st.role.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", st.age);
            ImGui::TableNextColumn();
            auto it = st.roleFit.find(st.role);
            ImGui::Text("%.1f", it == st.roleFit.end() ? 0.0 : it->second);
        }
        ImGui::EndTable();
    }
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
    ImGui::TextColored(kDim, "(your scouts' order; players still there)");
    if (ImGui::BeginTable("board", c.yours ? 7 : 6, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* col : {"#", "Player", "Pos", "Age", "Ovr", "Pot"}) ImGui::TableSetupColumn(col);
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
    if (ImGui::BeginTable("picks", 5, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* col : {"Pick", "Rd", "Team", "Player", "Pos"}) ImGui::TableSetupColumn(col);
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
    if (ImGui::BeginTable("draft", 6, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Pick", "Round", "Team", "Player", "Pos", "Note"}) ImGui::TableSetupColumn(c);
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
    // #14 C7: search by any stat or metric (the season the data hub opens on: last season's in the offseason)
    const int fSeason = hub_season();
    const AnPercentiles& fP = hub_pct(fSeason);
    std::vector<const Player*> fas;
    for (const auto& p : w().st.players)
        if (p.status == Status::FreeAgent && (faGroup == 0 || p.group == groups[static_cast<std::size_t>(faGroup)]) &&
            (!faFilter.on() || hub_passes(w(), fP, fSeason, p.id, faFilter)))
            fas.push_back(&p);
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
    stat_filter("fafilter", faFilter);
    const float panel = day >= 0 ? 300.0f : 0.0f;
    if (faFilter.on()) {
        ImGui::SameLine();
        ImGui::TextColored(kDim, "on %d's numbers (a player with none - a rookie, no snaps - is left out)", fSeason);
    }
    if (ImGui::BeginTable("fa", 9, kTable, ImVec2(0, std::max(160.0f, ImGui::GetContentRegionAvail().y - panel)))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* c : {"Name", "Pos", "Age", "Ovr", "Last team"}) ImGui::TableSetupColumn(c);
        ImGui::TableSetupColumn(faFilter.on() ? fmt("Filter (%d)", fSeason).c_str() : "Filter");
        for (const char* c : {"His ask (from you)", "Your offer", ""}) ImGui::TableSetupColumn(c);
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
                stat_cell(faFilter, fSeason, fP, p->id);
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
        player_tidbit_lines(cur->id, 2); // #14 C5: Scouting and Contract tidbits in the search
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
    std::vector<std::string> others;
    for (const auto& t : w().L.teams)
        if (t.id != me()) others.push_back(t.id);
    // #14 C7: the trade finder - every other club's players by any stat or metric
    ImGui::SetNextItemOpen(tradeFindOpen, ImGuiCond_Always);
    tradeFindOpen = ImGui::CollapsingHeader("Trade finder: search the league by any stat or metric");
    if (tradeFindOpen) {
        std::vector<std::string> groups = {"All"};
        for (const auto& g : w().pd.groupOrder) groups.push_back(g);
        tradeFindGroup = std::clamp(tradeFindGroup, 0, static_cast<int>(groups.size()) - 1);
        ImGui::SetNextItemWidth(120);
        if (ImGui::BeginCombo("##tfpos", groups[static_cast<std::size_t>(tradeFindGroup)].c_str())) {
            for (int i = 0; i < static_cast<int>(groups.size()); ++i)
                if (ImGui::Selectable(groups[static_cast<std::size_t>(i)].c_str(), i == tradeFindGroup)) tradeFindGroup = i;
            ImGui::EndCombo();
        }
        ImGui::SameLine();
        stat_filter("tradefilter", tradeFilter);
        const int fSeason = hub_season();
        const AnPercentiles& fP = hub_pct(fSeason);
        struct Hit {
            const Player* p;
            double v;
            float pct;
        };
        std::vector<Hit> hits;
        if (tradeFilter.on()) {
            bool low = false;
            for (const auto& st : hub_stats(w()))
                if (st.key == tradeFilter.key) low = st.lowBetter;
            for (const auto& p : w().st.players) {
                if (p.status != Status::Roster || p.teamId.empty() || p.teamId == me()) continue;
                if (tradeFindGroup > 0 && p.group != groups[static_cast<std::size_t>(tradeFindGroup)]) continue;
                if (!hub_passes(w(), fP, fSeason, p.id, tradeFilter)) continue;
                Hit h{&p, 0, -1};
                hub_stat_value(w(), fP, fSeason, p.id, tradeFilter.key, h.v, h.pct);
                hits.push_back(h);
            }
            std::stable_sort(hits.begin(), hits.end(), [&](const Hit& a, const Hit& b) {
                if (a.pct != b.pct) return a.pct > b.pct;
                return low ? a.v < b.v : a.v > b.v;
            });
            ImGui::SameLine();
            ImGui::TextColored(kDim, "%zu player%s (%d's numbers)", hits.size(), hits.size() == 1 ? "" : "s", fSeason);
        } else ImGui::TextColored(kDim, "Pick a stat or metric to search every other club's roster.");
        const float rows = std::min(9.0f, static_cast<float>(hits.size()) + 1.0f);
        if (!hits.empty() && ImGui::BeginTable("tfind", 7, kTable | ImGuiTableFlags_SizingStretchProp, ImVec2(0, rows * ImGui::GetFrameHeight() + 6))) {
            ImGui::TableSetupScrollFreeze(0, 1);
            ImGui::TableSetupColumn("Name", ImGuiTableColumnFlags_WidthFixed, 190);
            ImGui::TableSetupColumn("Pos", ImGuiTableColumnFlags_WidthFixed, 70);
            ImGui::TableSetupColumn("Age", ImGuiTableColumnFlags_WidthFixed, 35);
            ImGui::TableSetupColumn("Ovr", ImGuiTableColumnFlags_WidthFixed, 35);
            ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 45);
            ImGui::TableSetupColumn("Filter", ImGuiTableColumnFlags_WidthFixed, 150);
            ImGui::TableSetupColumn("Your director", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableHeadersRow();
            const bool director = director_quality(w(), me()) >= 0;
            ImGuiListClipper clip;
            clip.Begin(static_cast<int>(hits.size()));
            while (clip.Step())
                for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                    const Player* p = hits[static_cast<std::size_t>(i)].p;
                    ImGui::TableNextRow();
                    ImGui::PushID(p->id.c_str());
                    ImGui::TableNextColumn();
                    player_link(p->id);
                    ImGui::TableNextColumn();
                    ImGui::TextUnformatted(p->position.c_str());
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", p->age);
                    ImGui::TableNextColumn();
                    ImGui::Text("%d", p->overall);
                    ImGui::TableNextColumn();
                    if (ImGui::SmallButton(p->teamId.c_str())) {
                        // open the proposal with his club, him on the get side
                        for (int k = 0; k < static_cast<int>(others.size()); ++k)
                            if (others[static_cast<std::size_t>(k)] == p->teamId) tradeTeam = k;
                        getSel = {p->id};
                        tradeResult.clear();
                    }
                    if (ImGui::IsItemHovered()) ImGui::SetTooltip("Propose a trade for him with %s", tname(p->teamId).c_str());
                    ImGui::TableNextColumn();
                    stat_cell(tradeFilter, fSeason, fP, p->id);
                    ImGui::TableNextColumn();
                    if (!director) ImGui::TextColored(kDim, "no director");
                    else {
                        const auto tb = player_tidbits(w(), me(), p->id);
                        if (tb.empty()) ImGui::TextColored(kDim, "-");
                        else {
                            ImGui::TextColored(kGold, "%s:", tb.front().tag.c_str());
                            ImGui::SameLine();
                            ImGui::TextUnformatted(tb.front().text.c_str());
                            if (ImGui::IsItemHovered()) {
                                std::string all;
                                for (const auto& t : tb) all += t.tag + ": " + t.text + "\n";
                                ImGui::SetTooltip("%s", all.c_str());
                            }
                        }
                    }
                    ImGui::PopID();
                }
            ImGui::EndTable();
        }
    }
    ImGui::SeparatorText("Propose a trade");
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
    std::vector<const Transaction*> list;
    for (const auto& t : w().log)
        if (t.teamId == me() && t.kind != "event") list.push_back(&t);
    if (ImGui::BeginTable("tx", 4, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        for (const char* c : {"Date", "Kind", "Player", "Detail"}) ImGui::TableSetupColumn(c);
        ImGui::TableHeadersRow();
        ImGuiListClipper clip;
        clip.Begin(static_cast<int>(list.size()));
        while (clip.Step())
            for (int i = clip.DisplayStart; i < clip.DisplayEnd; ++i) {
                const Transaction& t = *list[list.size() - 1 - static_cast<std::size_t>(i)];
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", date_label(t.day).c_str());
                ImGui::TableNextColumn();
                ImGui::TextUnformatted(t.kind.c_str());
                ImGui::TableNextColumn();
                ImGui::PushID(i);
                if (!t.playerId.empty()) player_link(t.playerId);
                ImGui::PopID();
                ImGui::TableNextColumn();
                ImGui::TextUnformatted((t.line.empty() ? t.detail : t.line).c_str());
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
    schedWeek = std::clamp(schedWeek, 1, weeks);
    ImGui::SetNextItemWidth(200);
    ImGui::SliderInt("Week", &schedWeek, 1, weeks);
    ImGui::SameLine();
    if (ImGui::SmallButton("This week")) schedWeek = std::max(1, w().current_week());
    ImGui::SameLine();
    ImGui::TextColored(kDim, "%s", date_label(w().year.weekGames[static_cast<std::size_t>(schedWeek - 1)]).c_str());
    if (ImGui::BeginTable("sched", 3, kTable)) {
        ImGui::TableSetupColumn("Away", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupColumn("Home", ImGuiTableColumnFlags_WidthFixed, 300);
        ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed, 80);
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
            ImGui::PushID(g.id.c_str());
            if (r && s->engine().box(g.id) && ImGui::SmallButton("box score")) boxGame = g.id;
            ImGui::PopID();
        }
        ImGui::EndTable();
    }
}

void App::news()
{
    ImGui::Checkbox("My team only", &myNewsOnly);
    if (ImGui::BeginTable("news", 3, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupColumn("Date", ImGuiTableColumnFlags_WidthFixed, 110);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableSetupColumn("Headline", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        int n = 0;
        for (std::size_t i = w().news.size(); i > 0 && n < 400; --i) {
            const NewsItem& it = w().news[i - 1];
            if (myNewsOnly && it.team != me()) continue;
            ++n;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", date_label(it.day).c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(it.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(it.tier == "headline" ? kGold : ImVec4(1, 1, 1, 1), "%s", it.headline.c_str());
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- pages

void App::player_page()
{
    const Player* p = w().player(player);
    if (!p) { ImGui::TextColored(kRed, "Unknown player %s", player.c_str()); return; }
    ImGui::TextColored(kGold, "%s", p->name().c_str());
    ImGui::SameLine();
    ImGui::Text("  %s · %d · %s · overall %d (potential %d) · %s", p->position.c_str(), p->age, p->teamId.empty() ? "no team" : tname(p->teamId).c_str(), p->overall,
                p->overallPotential, to_string(p->status));
    ImGui::TextColored(kDim, "%d'%d\" %d lb · %s · %s · %d years pro", p->body.heightIn / 12, p->body.heightIn % 12, p->body.weightLb, p->college.c_str(), p->archetype.c_str(), p->yearsPro);
    player_tidbit_lines(p->id, 3); // #14 C5: his Scouting and Contract tidbits, as your director sees them
    for (const char* v : {"Ratings", "Contract", "Stats", "Game log", "Card", "Injuries"}) {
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
    } else if (playerView == "Card") {
        if (!w().analytics.on) ImGui::TextColored(kDim, "No sim games yet: his card starts with the first game.");
        else {
            hub_season_bar(false);
            dh_player_card(p->id, hub_season());
        }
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
    hub_season_bar(true);
    const int leaderSeason = hub_season();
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
        if ((!hubCareer && b.season != leaderSeason) || (b.playoff && !leadersPlayoffs)) continue;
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
    hub_season_bar(false);
    const int teamSeason = hub_season();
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

// ---------------------------------------------------------------- Data hub (#14 Part C: C1-C4)

namespace {

// Percentile colours (D2b): red low, grey the middle, blue high (percentiles are already flipped where lower is
// better); style metrics a neutral colour.
ImVec4 pct_colour(float pct, bool style)
{
    if (style) return ImVec4(0.62f, 0.56f, 0.82f, 1);
    const ImVec4 red{0.86f, 0.30f, 0.27f, 1}, grey{0.55f, 0.55f, 0.58f, 1}, blue{0.28f, 0.52f, 0.92f, 1};
    const float t = std::clamp(pct / 100.f, 0.f, 1.f);
    const ImVec4& a = t < 0.5f ? red : grey;
    const ImVec4& b = t < 0.5f ? grey : blue;
    const float u = t < 0.5f ? t * 2 : (t - 0.5f) * 2;
    return ImVec4(a.x + (b.x - a.x) * u, a.y + (b.y - a.y) * u, a.z + (b.z - a.z) * u, 1);
}

// A percentile bar: the track, the filled share, the number on it. Below the threshold: an empty track.
void pct_bar(float pct, bool style, float width = 130)
{
    ImDrawList* d = ImGui::GetWindowDrawList();
    const ImVec2 p = ImGui::GetCursorScreenPos();
    const float h = ImGui::GetTextLineHeight();
    d->AddRectFilled(p, ImVec2(p.x + width, p.y + h), IM_COL32(52, 54, 60, 255), 3);
    if (pct >= 0) {
        const ImVec4 c = pct_colour(pct, style);
        d->AddRectFilled(p, ImVec2(p.x + width * std::clamp(pct, 2.f, 100.f) / 100.f, p.y + h), ImGui::ColorConvertFloat4ToU32(c), 3);
        char b[8];
        std::snprintf(b, sizeof b, "%.0f", pct);
        d->AddText(ImVec2(p.x + 4, p.y), IM_COL32(255, 255, 255, 235), b);
    }
    ImGui::Dummy(ImVec2(width, h));
}

ImVec4 band_colour(const std::string& band)
{
    if (band == "Skill") return ImVec4(0.45f, 0.70f, 0.95f, 1);
    if (band == "Luck") return ImVec4(0.85f, 0.55f, 0.70f, 1);
    return ImVec4(0.90f, 0.75f, 0.40f, 1); // Production
}

std::string ordinal_s(int n)
{
    const int t = n % 100;
    const char* suf = (t >= 11 && t <= 13) ? "th" : n % 10 == 1 ? "st" : n % 10 == 2 ? "nd" : n % 10 == 3 ? "rd" : "th";
    return std::to_string(n) + suf;
}

std::string split_label(const std::string& k)
{
    static const std::map<std::string, std::string> L = {
        {"home", "Home"}, {"away", "Away"}, {"q1", "1st quarter"}, {"q2", "2nd quarter"}, {"q3", "3rd quarter"}, {"q4", "4th quarter"},
        {"ot", "Overtime"}, {"d1", "1st down"}, {"d2", "2nd down"}, {"d3", "3rd down"}, {"d4", "4th down"}, {"redzone", "Red zone"},
        {"3rd:short", "3rd and short (1-3)"}, {"3rd:mid", "3rd and medium (4-6)"}, {"3rd:long", "3rd and long (7+)"},
        {"win", "In wins"}, {"loss", "In losses"}};
    if (const auto it = L.find(k); it != L.end()) return it->second;
    if (k.rfind("vs:", 0) == 0) return "vs " + k.substr(3);
    return k;
}

int split_order(const std::string& k)
{
    static const std::vector<std::string> o = {"home", "away", "q1", "q2", "q3", "q4", "ot", "d1", "d2", "d3", "d4", "3rd:short", "3rd:mid", "3rd:long", "redzone", "win", "loss"};
    const auto it = std::find(o.begin(), o.end(), k);
    return it == o.end() ? 100 : static_cast<int>(it - o.begin());
}

std::string hub_views_path(const std::string& dir) { return dir + "/hub-views.cfg"; }

} // namespace

int App::hub_season()
{
    const int def = hub_default_season(w());
    if (hubSeason == 0) return def;
    const auto seasons = hub_seasons(w());
    if (std::find(seasons.begin(), seasons.end(), hubSeason) == seasons.end()) hubSeason = 0;
    return hubSeason ? hubSeason : def;
}

const AnPercentiles& App::hub_pct(int season)
{
    const AnalyticsStore& A = w().analytics;
    if (hubPctSeason != season || hubPctPlays != A.plays || hubPctWeek != A.now.week || hubPctDay != w().today) {
        hubPct = hub_percentiles(w(), season);
        hubPctSeason = season;
        hubPctPlays = A.plays;
        hubPctWeek = A.now.week;
        hubPctDay = w().today;
    }
    return hubPct;
}

// The season row every hub tab shares (C4): the season shown, and while this season fills in, why it's last season's.
void App::hub_season_bar(bool careerOption)
{
    const auto seasons = hub_seasons(w());
    if (seasons.empty()) return;
    const int shown = hub_season();
    const int def = hub_default_season(w());
    ImGui::SetNextItemWidth(130);
    const std::string label = hubCareer && careerOption ? "Career" : std::to_string(shown);
    if (ImGui::BeginCombo("Season", label.c_str())) {
        for (int y : seasons)
            if (ImGui::Selectable(std::to_string(y).c_str(), y == shown && !(hubCareer && careerOption))) {
                hubSeason = y == def ? 0 : y;
                hubCareer = false;
            }
        if (careerOption && ImGui::Selectable("Career (every season)", hubCareer)) hubCareer = true;
        ImGui::EndCombo();
    }
    const int now = seasons.front();
    if (shown != now && !(hubCareer && careerOption)) {
        ImGui::SameLine();
        if (hubSeason == 0)
            ImGui::TextColored(kGold, "Last season's numbers: %d has %d game%s in (this season shows from its week %d).", now, hub_games_in(w(), now),
                               hub_games_in(w(), now) == 1 ? "" : "s", kHubOpenGames);
        else ImGui::TextColored(kDim, "A past season.");
        ImGui::SameLine();
        if (ImGui::SmallButton(fmt("Show %d", now).c_str())) {
            hubSeason = now;
            hubCareer = false;
        }
    } else if (hubSeason != 0 && hubSeason != def) {
        ImGui::SameLine();
        if (ImGui::SmallButton("Back to the default")) hubSeason = 0;
    }
}

// Saved views: the hub's tab, season and filters under a name (kept beside the saves).
void App::hub_views_bar()
{
    if (!hubViewsLoaded) {
        hubViewsLoaded = true;
        if (std::FILE* f = std::fopen(hub_views_path(saves_dir()).c_str(), "rb")) {
            std::string txt;
            char buf[4096];
            for (std::size_t n; (n = std::fread(buf, 1, sizeof buf, f)) > 0;) txt.append(buf, n);
            std::fclose(f);
            const nlohmann::json j = nlohmann::json::parse(txt, nullptr, false);
            if (j.is_array()) hubViews = j;
        }
    }
    ImGui::SetNextItemWidth(170);
    if (ImGui::BeginCombo("##views", "Saved views")) {
        if (hubViews.empty()) ImGui::TextColored(kDim, "None yet: set a tab and filters, then Save view.");
        for (std::size_t i = 0; i < hubViews.size(); ++i) {
            const nlohmann::json& v = hubViews[i];
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::Selectable(v.value("name", "view").c_str())) {
                go("Data hub", v.value("screen", "Stats"));
                hubStats = v.value("stats", hubStats);
                hubAdv = v.value("adv", hubAdv);
                hubSeason = v.value("season", 0);
                hubCareer = v.value("career", false);
                hubTeam = v.value("team", "");
                hubPlayer = v.value("player", "");
                const int mi = an_metric_index(w(), v.value("metric", ""));
                hubMetric = mi < 0 ? hubMetric : mi;
                hubGroup = v.value("group", "");
                hubSmall = v.value("small", false);
                hubMine = v.value("mine", false);
                hubTidTeam = v.value("tidTeam", "");
                hubTidTag = v.value("tidTag", "");
                hubRecGame = v.value("recGame", false);
            }
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(150);
    ImGui::InputTextWithHint("##viewname", "view name", hubViewName, sizeof hubViewName);
    ImGui::SameLine();
    if (ImGui::SmallButton("Save view") && hubViewName[0]) {
        const auto& defs = an_metrics(w());
        nlohmann::json v = {{"name", hubViewName}, {"screen", screen}, {"stats", hubStats}, {"adv", hubAdv}, {"season", hubSeason}, {"career", hubCareer},
                            {"team", hubTeam}, {"player", hubPlayer}, {"metric", hubMetric < static_cast<int>(defs.size()) ? defs[static_cast<std::size_t>(hubMetric)].id : ""},
                            {"group", hubGroup}, {"small", hubSmall}, {"mine", hubMine}, {"tidTeam", hubTidTeam}, {"tidTag", hubTidTag}, {"recGame", hubRecGame}};
        bool replaced = false;
        for (auto& x : hubViews)
            if (x.value("name", "") == hubViewName) { x = v; replaced = true; }
        if (!replaced) hubViews.push_back(v);
        std::error_code ec;
        std::filesystem::create_directories(saves_dir(), ec);
        if (std::FILE* f = std::fopen(hub_views_path(saves_dir()).c_str(), "wb")) {
            const std::string out = nlohmann::json(hubViews).dump(2);
            std::fwrite(out.data(), 1, out.size(), f);
            std::fclose(f);
            message = std::string("View saved: ") + hubViewName;
        }
        hubViewName[0] = 0;
    }
}

void App::hub_tabs(const std::vector<const char*>& tabs, std::string& cur)
{
    for (const char* t : tabs) {
        const bool on = cur == t;
        if (on) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.40f, 0.65f, 1));
        if (ImGui::Button(t)) cur = t;
        if (on) ImGui::PopStyleColor();
        ImGui::SameLine();
    }
    ImGui::NewLine();
}

// C1/C2: the Stats tab - the traditional numbers.
void App::dh_stats()
{
    hub_tabs({"Leaders", "Team stats", "Splits", "Game logs", "Records", "Box scores"}, hubStats);
    hub_views_bar();
    ImGui::Separator();
    if (hubStats == "Leaders") leaders_screen();
    else if (hubStats == "Team stats") team_stats_screen();
    else if (hubStats == "Splits") dh_splits();
    else if (hubStats == "Game logs") dh_game_logs();
    else if (hubStats == "Records") dh_records();
    else dh_box_scores();
}

// C1/C3: the Advanced tab - the catalogue's metrics with percentile bars.
void App::dh_advanced()
{
    hub_tabs({"Player card", "Team dashboard", "Leaderboards", "Tidbits"}, hubAdv);
    hub_views_bar();
    ImGui::Separator();
    if (!w().analytics.on) {
        ImGui::TextColored(kDim, "No sim games yet: the advanced numbers start with the first game.");
        return;
    }
    if (hubAdv == "Player card") dh_player_cards();
    else if (hubAdv == "Team dashboard") dh_team_dashboard();
    else if (hubAdv == "Leaderboards") dh_leaderboards();
    else dh_tidbits();
}

bool App::team_combo(const char* label, std::string& team)
{
    if (team.empty()) team = me();
    bool changed = false;
    ImGui::SetNextItemWidth(220);
    if (ImGui::BeginCombo(label, tname(team).c_str())) {
        for (const auto& t : w().L.teams)
            if (ImGui::Selectable(t.fullName.c_str(), t.id == team)) {
                team = t.id;
                changed = true;
            }
        ImGui::EndCombo();
    }
    return changed;
}

// C2 splits: a team's offence by situation (B1's splits; the regular season), with the league rank of each EPA a play.
void App::dh_splits()
{
    hub_season_bar(false);
    ImGui::SameLine();
    team_combo("Team", hubTeam);
    const int season = hub_season();
    const auto ts = w().analytics.teams.find(season);
    if (ts == w().analytics.teams.end() || !ts->second.count(hubTeam)) {
        ImGui::TextColored(kDim, "No sim games for this team in %d.", season);
        return;
    }
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("The offence by situation, regular season. EPA = expected points added a play (the models' exact numbers); success = a play "
                       "that keeps the drive on schedule. Rank: EPA a play against the league's same split (1 = best).");
    ImGui::PopStyleColor();
    const auto& mine = ts->second.at(hubTeam).splits;
    std::vector<std::string> keys;
    for (const auto& [k, sp] : mine) keys.push_back(k);
    std::stable_sort(keys.begin(), keys.end(), [](const std::string& a, const std::string& b) {
        const int x = split_order(a), y = split_order(b);
        return x != y ? x < y : a < b;
    });
    if (ImGui::BeginTable("splits", 8, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(1, 1);
        for (const char* h : {"Split", "Plays", "Yds/play", "EPA/play", "Rank", "Success", "1st downs", "TD"}) ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        for (const auto& k : keys) {
            const AnSplit& sp = mine.at(k);
            if (sp.plays <= 0) continue;
            const double epa = sp.epa / sp.plays;
            int rank = 1, of = 0;
            for (const auto& [tid, t] : ts->second)
                if (const auto it = t.splits.find(k); it != t.splits.end() && it->second.plays > 0) {
                    ++of;
                    rank += it->second.epa / it->second.plays > epa;
                }
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(split_label(k).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", sp.plays);
            ImGui::TableNextColumn();
            ImGui::Text("%.1f", sp.yards / sp.plays);
            ImGui::TableNextColumn();
            ImGui::TextColored(epa >= 0 ? kGreen : kRed, "%+.2f", epa);
            ImGui::TableNextColumn();
            if (k.rfind("vs:", 0) == 0) ImGui::TextColored(kDim, "-");
            else ImGui::TextColored(kDim, "%d of %d", rank, of);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f%%", 100.0 * sp.success / sp.plays);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", sp.firsts);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", sp.tds);
        }
        ImGui::EndTable();
    }
}

// C2 game logs: a team's games (a row opens the box score); a player's are on his page.
void App::dh_game_logs()
{
    hub_season_bar(false);
    ImGui::SameLine();
    team_combo("Team", hubTeam);
    const int season = hub_season();
    ImGui::TextColored(kDim, "A player's game log is on his page (Game log). Click a game for its box score.");
    const auto ts = w().analytics.teams.find(season);
    if (ts == w().analytics.teams.end() || !ts->second.count(hubTeam) || ts->second.at(hubTeam).log.empty()) {
        ImGui::TextColored(kDim, "No game log for this team in %d (logs are kept for this season and last).", season);
        return;
    }
    const auto& log = ts->second.at(hubTeam).log;
    if (ImGui::BeginTable("teamlog", 11, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* h : {"Week", "Opponent", "Result", "Plays", "Pass %", "Off EPA/play", "Success", "Def EPA/play", "3rd conv", "Giveaways", "Takeaways"})
            ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        for (std::size_t i = 0; i < log.size(); ++i) {
            const AnTeamGame& g = log[i];
            const TCounts& c = g.c;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            // the box score: the sim game of that week between the two
            std::string boxId;
            for (const auto& [id, b] : s->engine().boxes)
                if (b.season == season && (g.week == 0 ? b.playoff : (!b.playoff && b.week == g.week)) &&
                    ((b.home == hubTeam && b.away == g.opp) || (b.away == hubTeam && b.home == g.opp)))
                    boxId = id;
            ImGui::PushID(static_cast<int>(i));
            if (ImGui::Selectable(g.week ? fmt("Wk %d", g.week).c_str() : "PO", false, ImGuiSelectableFlags_SpanAllColumns) && !boxId.empty()) boxGame = boxId;
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::Text("%s %s", g.home ? "vs" : "at", g.opp.c_str());
            ImGui::TableNextColumn();
            const char* r = g.pointsFor > g.pointsAgainst ? "W" : g.pointsFor < g.pointsAgainst ? "L" : "T";
            ImGui::TextColored(*r == 'W' ? kGreen : *r == 'L' ? kRed : kDim, "%s %d-%d", r, g.pointsFor, g.pointsAgainst);
            const double op = at(c, TC::off_plays), dp = at(c, TC::def_plays), pr = at(c, TC::off_pass) + at(c, TC::off_run);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", op);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f%%", pr > 0 ? 100.0 * at(c, TC::off_pass) / pr : 0.0);
            ImGui::TableNextColumn();
            ImGui::TextColored(at(c, TC::off_epa) >= 0 ? kGreen : kRed, "%+.2f", op > 0 ? at(c, TC::off_epa) / op : 0.0);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f%%", op > 0 ? 100.0 * at(c, TC::off_success) / op : 0.0);
            ImGui::TableNextColumn();
            ImGui::TextColored(at(c, TC::def_epa) <= 0 ? kGreen : kRed, "%+.2f", dp > 0 ? at(c, TC::def_epa) / dp : 0.0);
            ImGui::TableNextColumn();
            ImGui::Text("%.0f of %.0f", at(c, TC::third_conv), at(c, TC::d3_n));
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", at(c, TC::turnovers));
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", at(c, TC::takeaways));
        }
        ImGui::EndTable();
    }
}

// C2 records: season bests over every stored season; single-game bests over the games whose logs are kept.
void App::dh_records()
{
    if (ImGui::RadioButton("Season", !hubRecGame)) hubRecGame = false;
    ImGui::SameLine();
    if (ImGui::RadioButton("Single game", hubRecGame)) hubRecGame = true;
    ImGui::SameLine();
    ImGui::Checkbox("Your team only", &hubMine);
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped(hubRecGame ? "Single-game bests from the games the league keeps logs for (this season and last)."
                                  : "Season bests over every season played in the sim (playoffs included).");
    ImGui::PopStyleColor();
    const auto rec = hub_records(w(), hubRecGame, hubMine ? me() : "");
    if (rec.empty()) {
        ImGui::TextColored(kDim, "No sim games yet.");
        return;
    }
    if (ImGui::BeginTable("records", hubRecGame ? 5 : 4, kTable)) {
        ImGui::TableSetupColumn("Record");
        ImGui::TableSetupColumn("Value");
        ImGui::TableSetupColumn("Player", ImGuiTableColumnFlags_WidthFixed, 200);
        ImGui::TableSetupColumn("Season");
        if (hubRecGame) ImGui::TableSetupColumn("Game");
        ImGui::TableHeadersRow();
        for (std::size_t i = 0; i < rec.size(); ++i) {
            const HubRecord& r = rec[i];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kGold, "%s", r.stat.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%.0f", r.value);
            ImGui::TableNextColumn();
            ImGui::PushID(static_cast<int>(i));
            player_link(r.playerId);
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::Text("%d %s", r.season, r.team.c_str());
            if (hubRecGame) {
                ImGui::TableNextColumn();
                ImGui::Text("%s vs %s", r.week ? fmt("Wk %d", r.week).c_str() : "Playoffs", r.opp.c_str());
            }
        }
        ImGui::EndTable();
    }
}

// C2 box scores: a week's games; a row opens the box score.
void App::dh_box_scores()
{
    hub_season_bar(false);
    const int season = hub_season();
    std::set<int> weeks;
    bool playoffs = false;
    for (const auto& [id, b] : s->engine().boxes)
        if (b.season == season) {
            if (b.playoff) playoffs = true;
            else weeks.insert(b.week);
        }
    if (weeks.empty() && !playoffs) {
        ImGui::TextColored(kDim, "No sim games in %d.", season);
        return;
    }
    if (hubBoxWeek != 0 && !weeks.count(hubBoxWeek)) hubBoxWeek = weeks.empty() ? 0 : *weeks.rbegin();
    ImGui::SameLine();
    ImGui::SetNextItemWidth(120);
    if (ImGui::BeginCombo("Week", hubBoxWeek ? fmt("Week %d", hubBoxWeek).c_str() : "Playoffs")) {
        for (int wk : weeks)
            if (ImGui::Selectable(fmt("Week %d", wk).c_str(), wk == hubBoxWeek)) hubBoxWeek = wk;
        if (playoffs && ImGui::Selectable("Playoffs", hubBoxWeek == 0)) hubBoxWeek = 0;
        ImGui::EndCombo();
    }
    if (ImGui::BeginTable("boxes", 4, kTable)) {
        for (const char* h : {"Away", "", "Home", ""}) ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        for (const auto& [id, b] : s->engine().boxes) {
            if (b.season != season || (hubBoxWeek == 0 ? !b.playoff : (b.playoff || b.week != hubBoxWeek))) continue;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::PushID(id.c_str());
            const bool ours = b.home == me() || b.away == me();
            if (ImGui::Selectable(tname(b.away).c_str(), ours, ImGuiSelectableFlags_SpanAllColumns)) boxGame = id;
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::Text("%d", b.score[1]);
            ImGui::TableNextColumn();
            ImGui::Text("at %s", tname(b.home).c_str());
            ImGui::TableNextColumn();
            ImGui::Text("%d", b.score[0]);
        }
        ImGui::EndTable();
    }
}

// One block of a card: each metric's number, percentile bar, rank and band tag.
void App::dh_card_block(const char* title, const std::vector<std::pair<std::size_t, std::string>>& rows, const AnPercentiles& P, double warRange)
{
    const auto& defs = an_metrics(w());
    ImGui::SeparatorText(title);
    if (rows.empty()) {
        ImGui::TextColored(kDim, "-");
        return;
    }
    if (ImGui::BeginTable(title, 5, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
        ImGui::TableSetupColumn("Metric", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthFixed, 75);
        ImGui::TableSetupColumn("Percentile", ImGuiTableColumnFlags_WidthFixed, 115);
        ImGui::TableSetupColumn("Rank", ImGuiTableColumnFlags_WidthFixed, 118);
        ImGui::TableSetupColumn("Band", ImGuiTableColumnFlags_WidthFixed, 100);
        for (const auto& [mi, id] : rows) {
            const MetricDef& m = defs[mi];
            const float v = P.val.at(id)[mi], pct = P.pct.at(id)[mi];
            const bool small = pct < 0;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(small ? kDim : ImVec4(1, 1, 1, 1), "%s", m.name.c_str());
            if (ImGui::IsItemHovered())
                ImGui::SetTooltip("%s\n%s - %s\n%s is better%s\nSample: %s, ranked from %.0f", m.name.c_str(), m.group.c_str(), m.band.c_str(),
                                  m.better == "style" ? "Neither" : m.better == "low" ? "Lower" : "Higher", m.better == "style" ? " (a style: ranked highest first)" : "",
                                  m.sample.c_str(), m.threshold);
            ImGui::TableNextColumn();
            ImGui::TextColored(small ? kDim : ImVec4(1, 1, 1, 1), "%s", an_format(m, v).c_str());
            if (m.id == "war" && warRange > 0 && ImGui::IsItemHovered()) ImGui::SetTooltip("WAR's range is fixed: -%.2f to +%.2f wins.", warRange, warRange);
            ImGui::TableNextColumn();
            pct_bar(pct, m.better == "style", 110);
            ImGui::TableNextColumn();
            if (small) ImGui::TextColored(kDim, "small sample");
            else ImGui::TextColored(kDim, "%s of %d", ordinal_s(P.rank.at(id)[mi]).c_str(), P.of.at(id)[mi]);
            ImGui::TableNextColumn();
            ImGui::TextColored(band_colour(m.band), "%s", m.band.c_str()); // a style metric: its bar's neutral colour
        }
        ImGui::EndTable();
    }
}

// C3 the player card (D2b): Style, Efficiency, Value, Small sample; his tidbits under it.
void App::dh_player_card(const std::string& id, int season)
{
    const Player* p = w().player(id);
    const AnPercentiles& P = hub_pct(season);
    const auto& defs = an_metrics(w());
    if (!p) return;
    const auto pv = P.val.find(id);
    const std::string group = an_group_of(w(), id);
    ImGui::TextColored(kGold, "%s", p->name().c_str());
    ImGui::SameLine();
    ImGui::TextColored(kDim, " %s · ranked with %s · %d", p->position.c_str(), group.empty() ? "no group (not ranked)" : group.c_str(), season);
    if (pv == P.val.end()) {
        ImGui::TextColored(kDim, "No numbers for him in %d.", season);
        return;
    }
    std::map<std::string, std::vector<std::pair<std::size_t, std::string>>> blocks;
    for (std::size_t mi = 0; mi < defs.size() && mi < pv->second.size(); ++mi) {
        if (defs[mi].team || std::isnan(pv->second[mi])) continue;
        blocks[hub_block(defs[mi], P.pct.at(id)[mi] >= 0)].push_back({mi, id});
    }
    for (const auto& b : hub_player_blocks()) dh_card_block(b.c_str(), blocks[b], P, an_war_range(w()));
    // his tidbits: your director's reports on him, and his Scouting / Contract read this week
    ImGui::SeparatorText("Tidbits");
    if (director_quality(w(), me()) < 0) {
        ImGui::TextColored(kDim, "No director of analytics: no tidbits (every number above is still here).");
        return;
    }
    auto tb = hub_tidbits(w(), me(), "", id);
    std::vector<Tidbit> fresh;
    if (season == w().analytics.now.season) fresh = player_tidbits(w(), me(), id);
    int n = 0;
    for (const Tidbit& t : fresh) {
        ImGui::TextColored(kGold, "[%s]", t.tag.c_str());
        ImGui::SameLine();
        ImGui::TextWrapped("%s", t.text.c_str());
        ++n;
    }
    for (const Tidbit* t : tb) {
        if (n >= 5) break;
        if (t->season != season) continue;
        ImGui::TextColored(kGold, "[%s]", t->tag.c_str());
        ImGui::SameLine();
        ImGui::TextWrapped("%s (%d week %d)", t->text.c_str(), t->season, t->week);
        ++n;
    }
    if (n == 0) ImGui::TextColored(kDim, "Your director has nothing on him yet.");
}

void App::dh_player_cards()
{
    hub_season_bar(false);
    ImGui::SameLine();
    team_combo("Team", hubTeam);
    const int season = hub_season();
    // the team's players with numbers that season: by position group (QB first), most snaps first within it
    static const std::vector<std::string> order = {"QB", "RB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S", "K", "P", ""};
    auto gi = [&](const std::string& id) {
        const auto it = std::find(order.begin(), order.end(), an_group_of(w(), id));
        return static_cast<int>(it - order.begin());
    };
    std::vector<std::pair<float, std::string>> list;
    if (const auto ps = w().analytics.players.find(season); ps != w().analytics.players.end())
        for (const auto& [id, pl] : ps->second)
            if (pl.team == hubTeam) list.push_back({at(pl.c, PC::snaps), id});
    std::sort(list.begin(), list.end(), [&](const auto& a, const auto& b) {
        const int x = gi(a.second), y = gi(b.second);
        return x != y ? x < y : a.first != b.first ? a.first > b.first : a.second < b.second;
    });
    if (list.empty()) {
        ImGui::TextColored(kDim, "No numbers for this team in %d.", season);
        return;
    }
    if (hubPlayer.empty() || std::none_of(list.begin(), list.end(), [&](const auto& x) { return x.second == hubPlayer; })) hubPlayer = list.front().second;
    ImGui::BeginChild("##cardlist", ImVec2(260, 0), ImGuiChildFlags_Borders);
    for (const auto& [snaps, id] : list) {
        const Player* p = w().player(id);
        if (!p) continue;
        ImGui::PushID(id.c_str());
        const std::string g = an_group_of(w(), id);
        if (ImGui::Selectable(fmt("%-4s %s", g.empty() ? p->position.c_str() : g.c_str(), p->name().c_str()).c_str(), id == hubPlayer)) hubPlayer = id;
        ImGui::PopID();
    }
    ImGui::EndChild();
    ImGui::SameLine();
    ImGui::BeginChild("##card", ImVec2(0, 0));
    dh_player_card(hubPlayer, season);
    if (ImGui::SmallButton("Open his page")) {
        player = hubPlayer;
        playerView = "Ratings";
    }
    ImGui::EndChild();
}

// C3 the team dashboard: Efficiency, Tendencies, Luck, Coaching (ranked against every team).
void App::dh_team_dashboard()
{
    hub_season_bar(false);
    ImGui::SameLine();
    team_combo("Team", hubTeam);
    const int season = hub_season();
    const AnPercentiles& P = hub_pct(season);
    const std::string id = "team:" + hubTeam;
    const auto pv = P.val.find(id);
    if (pv == P.val.end()) {
        ImGui::TextColored(kDim, "No numbers for this team in %d.", season);
        return;
    }
    const auto& defs = an_metrics(w());
    ImGui::TextColored(kGold, "%s", tname(hubTeam).c_str());
    ImGui::SameLine();
    ImGui::TextColored(kDim, " %d · ranked against all %zu teams", season, w().L.teams.size());
    std::map<std::string, std::vector<std::pair<std::size_t, std::string>>> blocks;
    for (std::size_t mi = 0; mi < defs.size() && mi < pv->second.size(); ++mi)
        if (defs[mi].team && !std::isnan(pv->second[mi])) blocks[hub_block(defs[mi], true)].push_back({mi, id});
    ImGui::BeginChild("##dash", ImVec2(0, 0));
    for (const auto& b : hub_team_blocks()) dh_card_block(b.c_str(), blocks[b], P, 0);
    ImGui::EndChild();
}

// C3 leaderboards: any metric, by rank, qualified first (the minimum sample), small samples on request.
void App::dh_leaderboards()
{
    const auto& defs = an_metrics(w());
    if (defs.empty()) return;
    hubMetric = std::clamp(hubMetric, 0, static_cast<int>(defs.size()) - 1);
    hub_season_bar(false);
    ImGui::SameLine();
    ImGui::SetNextItemWidth(300);
    const MetricDef* m = &defs[static_cast<std::size_t>(hubMetric)];
    if (ImGui::BeginCombo("Metric", m->name.c_str(), ImGuiComboFlags_HeightLarge)) {
        std::vector<std::string> groups;
        for (const auto& d : defs)
            if (std::find(groups.begin(), groups.end(), d.group) == groups.end()) groups.push_back(d.group);
        for (const auto& g : groups) {
            ImGui::SeparatorText(g.c_str());
            for (std::size_t i = 0; i < defs.size(); ++i)
                if (defs[i].group == g && ImGui::Selectable(defs[i].name.c_str(), static_cast<int>(i) == hubMetric)) {
                    hubMetric = static_cast<int>(i);
                    hubGroup.clear();
                }
        }
        ImGui::EndCombo();
    }
    m = &defs[static_cast<std::size_t>(hubMetric)];
    if (!m->team) {
        ImGui::SameLine();
        ImGui::SetNextItemWidth(90);
        if (ImGui::BeginCombo("Group", hubGroup.empty() ? "All" : hubGroup.c_str())) {
            if (ImGui::Selectable("All", hubGroup.empty())) hubGroup.clear();
            for (const auto& g : m->who)
                if (ImGui::Selectable(g.c_str(), g == hubGroup)) hubGroup = g;
            ImGui::EndCombo();
        }
    }
    ImGui::Checkbox("Small samples", &hubSmall);
    ImGui::SameLine();
    ImGui::Checkbox("Your team only", &hubMine);
    const int season = hub_season();
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("%s · %s · %s is better · ranked from %.0f %s%s", m->group.c_str(), m->band.c_str(),
                       m->better == "style" ? "neither (a style)" : m->better == "low" ? "lower" : "higher", m->threshold, m->sample.c_str(),
                       m->team ? "" : " · players rank within their position group");
    ImGui::PopStyleColor();
    auto rows = hub_leaderboard(w(), hub_pct(season), *m, season, hubGroup, hubSmall);
    if (hubMine) rows.erase(std::remove_if(rows.begin(), rows.end(), [&](const HubRow& r) { return r.team != me(); }), rows.end());
    if (rows.empty()) {
        ImGui::TextColored(kDim, "Nobody has the sample yet (tick Small samples to see who's close).");
        return;
    }
    if (ImGui::BeginTable("board", 7, kTable, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        for (const char* h : {"#", m->team ? "Team" : "Player", "Team", "Group", "Value", "Percentile (in his group)", "Sample"}) ImGui::TableSetupColumn(h);
        ImGui::TableHeadersRow();
        int place = 0;
        for (std::size_t i = 0; i < rows.size() && i < 200; ++i) {
            const HubRow& r = rows[i];
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            if (r.qualified) ImGui::TextColored(kDim, "%d", ++place);
            else ImGui::TextColored(kDim, "-");
            ImGui::TableNextColumn();
            ImGui::PushID(static_cast<int>(i));
            if (m->team) ImGui::TextColored(r.team == me() ? kGold : ImVec4(1, 1, 1, 1), "%s", tname(r.team).c_str());
            else player_link(r.id);
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::TextColored(r.team == me() ? kGold : kDim, "%s", r.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", r.group.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(r.qualified ? ImVec4(1, 1, 1, 1) : kDim, "%s", an_format(*m, r.value).c_str());
            ImGui::TableNextColumn();
            pct_bar(r.pct, m->better == "style");
            ImGui::TableNextColumn();
            ImGui::TextColored(r.qualified ? kDim : kRed, "%.0f / %.0f", r.sample, m->threshold);
        }
        ImGui::EndTable();
    }
}

// C3 the Tidbits list: your director's (opponent and practice reports) and the writer's public ones.
void App::dh_tidbits()
{
    const bool director = director_quality(w(), me()) >= 0;
    ImGui::SetNextItemWidth(220);
    if (ImGui::BeginCombo("On team", hubTidTeam.empty() ? "Any team" : tname(hubTidTeam).c_str())) {
        if (ImGui::Selectable("Any team", hubTidTeam.empty())) hubTidTeam.clear();
        for (const auto& t : w().L.teams)
            if (ImGui::Selectable(t.fullName.c_str(), t.id == hubTidTeam)) hubTidTeam = t.id;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(130);
    if (ImGui::BeginCombo("Tag", hubTidTag.empty() ? "Any tag" : hubTidTag.c_str())) {
        if (ImGui::Selectable("Any tag", hubTidTag.empty())) hubTidTag.clear();
        for (const char* t : {"Game plan", "Self-scout", "Scouting", "Contract", "Regression"})
            if (ImGui::Selectable(t, hubTidTag == t)) hubTidTag = t;
        ImGui::EndCombo();
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(160);
    ImGui::InputTextWithHint("##tidname", "player name", hubTidText, sizeof hubTidText);
    if (!director) ImGui::TextColored(kGold, "No director of analytics: only the writer's public numbers below (hire a director for report tidbits).");
    else ImGui::TextColored(kDim, "Your director's report tidbits (his quality %.0f %%) and the analytics writer's public ones.", 100 * director_quality(w(), me()));
    std::string needle = hubTidText;
    std::transform(needle.begin(), needle.end(), needle.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    const auto list = hub_tidbits(w(), me(), hubTidTeam, "", hubTidTag);
    if (ImGui::BeginTable("tidbits", 5, kTable | ImGuiTableFlags_SizingStretchProp, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("When", ImGuiTableColumnFlags_WidthFixed, 80);
        ImGui::TableSetupColumn("Tag", ImGuiTableColumnFlags_WidthFixed, 85);
        ImGui::TableSetupColumn("From", ImGuiTableColumnFlags_WidthFixed, 120);
        ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed, 170);
        ImGui::TableSetupColumn("Tidbit", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        int shown = 0;
        for (const Tidbit* t : list) {
            const bool team = t->subject.rfind("team:", 0) == 0;
            const Player* p = team ? nullptr : w().player(t->subject);
            if (!needle.empty()) {
                if (!p) continue;
                std::string nm = p->name();
                std::transform(nm.begin(), nm.end(), nm.begin(), [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
                if (nm.find(needle) == std::string::npos) continue;
            }
            if (++shown > 300) break;
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%d wk %d", t->season, t->week);
            ImGui::TableNextColumn();
            ImGui::TextColored(kGold, "%s", t->tag.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", t->where == "writer" ? "The writer" : t->where == "opponent" ? "Opponent rpt" : t->where == "practice" ? "Practice rpt" : "Your director");
            ImGui::TableNextColumn();
            ImGui::PushID(shown);
            if (team) ImGui::TextUnformatted(tname(t->subject.substr(5)).c_str());
            else player_link(t->subject);
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", t->text.c_str());
        }
        if (shown == 0) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "None.");
        }
        ImGui::EndTable();
    }
}

// ---------------------------------------------------------------- #14 C5-C7: reports, game day, search

// C6: who writes your reports and gives game-day advice (or that nobody does).
void App::director_note(bool brief)
{
    const double q = director_quality(w(), me());
    if (q < 0) {
        ImGui::PushStyleColor(ImGuiCol_Text, kGold);
        ImGui::TextWrapped("No director of analytics: no tidbits and no game-day advice. Every number is still public (hire one on the staff chart).");
        ImGui::PopStyleColor();
        return;
    }
    const Staff* d = analytics_director(w(), me());
    if (brief) {
        ImGui::TextColored(kDim, "Director of analytics: %s, quality %.0f %%.", d ? d->name().c_str() : "?", 100 * q);
        return;
    }
    ImGui::PushStyleColor(ImGuiCol_Text, kDim);
    ImGui::TextWrapped("Director of analytics: %s, quality %.0f %% (his fit x the film and analytics facility). Quality sets how many tidbits "
                       "he writes (about 2-5 a report), how well he picks them, how often he reads luck as skill, and how much context he adds.",
                       d ? d->name().c_str() : "?", 100 * q);
    ImGui::PopStyleColor();
}

void App::player_tidbit_lines(const std::string& playerId, std::size_t most)
{
    if (!w().analytics.on) return;
    auto dim = [](const char* t) {
        ImGui::PushStyleColor(ImGuiCol_Text, kDim);
        ImGui::TextWrapped("%s", t);
        ImGui::PopStyleColor();
    };
    if (director_quality(w(), me()) < 0) {
        dim("No director of analytics: no scouting or contract tidbits on him.");
        return;
    }
    const auto tb = player_tidbits(w(), me(), playerId);
    if (tb.empty()) {
        dim("Your director has nothing on him (no number of his stands out).");
        return;
    }
    for (std::size_t i = 0; i < tb.size() && i < most; ++i) {
        ImGui::TextColored(kGold, "Director (%s):", tb[i].tag.c_str());
        ImGui::SameLine();
        ImGui::TextWrapped("%s", tb[i].text.c_str());
    }
}

// C5: the opponent report's Tidbits and the practice report's Tendencies.
void App::reports_screen()
{
    stop_banner();
    for (const char* v : {"Opponent", "Practice"}) {
        const bool cur = reportView == v;
        if (cur) ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.25f, 0.40f, 0.65f, 1));
        if (ImGui::Button(v)) reportView = v;
        if (cur) ImGui::PopStyleColor();
        ImGui::SameLine();
    }
    ImGui::NewLine();
    director_note();
    const bool director = director_quality(w(), me()) >= 0;
    auto tidbit_table = [&](const char* id, const std::vector<const Tidbit*>& list) {
        if (!ImGui::BeginTable(id, 3, (kTable & ~ImGuiTableFlags_ScrollY) | ImGuiTableFlags_SizingStretchProp)) return;
        ImGui::TableSetupColumn("Tag", ImGuiTableColumnFlags_WidthFixed, 90);
        ImGui::TableSetupColumn("On", ImGuiTableColumnFlags_WidthFixed, 190);
        ImGui::TableSetupColumn("Tidbit", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableHeadersRow();
        int n = 0;
        for (const Tidbit* t : list) {
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(t->tag == "Regression" ? ImVec4(0.85f, 0.55f, 0.70f, 1) : kGold, "%s", t->tag.c_str());
            ImGui::TableNextColumn();
            ImGui::PushID(n++);
            if (t->subject.rfind("team:", 0) == 0) ImGui::TextUnformatted(tname(t->subject.substr(5)).c_str());
            else player_link(t->subject);
            ImGui::PopID();
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", t->text.c_str());
        }
        ImGui::EndTable();
    };
    if (reportView == "Opponent") {
        const auto ng = s->next_game();
        if (ng.opponent.empty()) {
            ImGui::TextColored(kDim, "No game ahead: the opponent report comes with the next game on the schedule.");
            return;
        }
        ImGui::SeparatorText(fmt("Opponent report: %s %s, week %d", ng.home ? "vs" : "at", tname(ng.opponent).c_str(), ng.week).c_str());
        // the public numbers: the opponent's most striking team metrics
        if (w().analytics.on) {
            const int season = hub_season();
            const AnPercentiles& P = hub_pct(season);
            const std::string key = "team:" + ng.opponent;
            const auto v = P.val.find(key);
            if (v != P.val.end()) {
                const auto& defs = an_metrics(w());
                const auto& pc = P.pct.at(key);
                std::vector<std::size_t> idx;
                for (std::size_t i = 0; i < defs.size() && i < v->second.size(); ++i)
                    if (defs[i].team && !std::isnan(v->second[i]) && pc[i] >= 0) idx.push_back(i);
                std::stable_sort(idx.begin(), idx.end(), [&](std::size_t a, std::size_t b) { return std::abs(pc[a] - 50) > std::abs(pc[b] - 50); });
                if (idx.size() > 8) idx.resize(8);
                ImGui::TextColored(kDim, "Their most striking numbers, %d (public: every club sees these):", season);
                if (ImGui::BeginTable("oppnums", 4, ImGuiTableFlags_SizingFixedFit | ImGuiTableFlags_RowBg)) {
                    ImGui::TableSetupColumn("Metric", ImGuiTableColumnFlags_WidthFixed, 400);
                    ImGui::TableSetupColumn("Value", ImGuiTableColumnFlags_WidthFixed, 80);
                    ImGui::TableSetupColumn("Percentile", ImGuiTableColumnFlags_WidthFixed, 115);
                    ImGui::TableSetupColumn("Band", ImGuiTableColumnFlags_WidthFixed, 100);
                    for (std::size_t i : idx) {
                        const MetricDef& m = defs[i];
                        ImGui::TableNextRow();
                        ImGui::TableNextColumn();
                        ImGui::TextUnformatted(m.name.c_str());
                        ImGui::TableNextColumn();
                        ImGui::TextUnformatted(an_format(m, v->second[i]).c_str());
                        ImGui::TableNextColumn();
                        pct_bar(pc[i], m.better == "style", 110);
                        ImGui::TableNextColumn();
                        ImGui::TextColored(band_colour(m.band), "%s", m.band.c_str());
                    }
                    ImGui::EndTable();
                }
            }
        }
        ImGui::SeparatorText("Tidbits");
        if (!director) {
            ImGui::TextColored(kDim, "No director: no tidbits.");
            return;
        }
        int week = 0;
        const auto list = hub_report(w(), me(), "opponent", ng.opponent, &week);
        if (list.empty()) ImGui::TextColored(kDim, "None yet: your director writes it after each week's games, on the next opponent.");
        else {
            ImGui::TextColored(kDim, "Written after week %d. Regression: a luck number he flags as likely to fall back.", week);
            tidbit_table("opptid", list);
        }
    } else {
        ImGui::SeparatorText("Practice report: Tendencies (your own team, as your director reads the numbers)");
        int week = 0;
        if (!director) ImGui::TextColored(kDim, "No director: no tendencies.");
        else {
            const auto list = hub_report(w(), me(), "practice", "", &week);
            if (list.empty()) ImGui::TextColored(kDim, "None yet: your director writes it after each week's games.");
            else {
                ImGui::TextColored(kDim, "Written after week %d.", week);
                tidbit_table("practid", list);
            }
        }
        // the practice notes (#25): the latest week's reads on your players, the notable first
        int latest = -1;
        for (const auto& n : w().teams.at(me()).practiceNotes)
            if (n.season == w().year.season) latest = std::max(latest, n.week);
        std::vector<const PracticeNote*> notes;
        for (const auto& n : w().teams.at(me()).practiceNotes) {
            const Player* p = w().player(n.playerId);
            if (n.season == w().year.season && n.week == latest && p && p->teamId == me()) notes.push_back(&n);
        }
        std::stable_sort(notes.begin(), notes.end(), [](const PracticeNote* a, const PracticeNote* b) { return a->notable > b->notable; });
        ImGui::SeparatorText(latest < 0 ? "Practice notes" : latest == 0 ? "Practice notes (camp)" : fmt("Practice notes, week %d", latest).c_str());
        if (notes.empty()) ImGui::TextColored(kDim, "No practice notes yet this season.");
        else if (ImGui::BeginTable("pnotes", 3, kTable | ImGuiTableFlags_SizingStretchProp, ImVec2(0, ImGui::GetContentRegionAvail().y))) {
            ImGui::TableSetupScrollFreeze(0, 1);
            ImGui::TableSetupColumn("Player", ImGuiTableColumnFlags_WidthFixed, 200);
            ImGui::TableSetupColumn("Practice", ImGuiTableColumnFlags_WidthFixed, 230);
            ImGui::TableSetupColumn("Note", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableHeadersRow();
            int n = 0;
            for (const PracticeNote* x : notes) {
                ImGui::TableNextRow();
                ImGui::TableNextColumn();
                ImGui::PushID(n++);
                player_link(x->playerId);
                ImGui::PopID();
                ImGui::TableNextColumn();
                ImGui::TextColored(kDim, "%s", x->participation.c_str());
                ImGui::TableNextColumn();
                ImGui::TextColored(x->notable ? kGold : ImVec4(1, 1, 1, 1), "%s", x->note.c_str());
            }
            ImGui::EndTable();
        }
    }
}

// C6: the last game's win probability, the plays that swung it and the 4th-down calls against the model.
void App::recap_wp()
{
    const GameResult* gr = s->last_game();
    const SimBoxScore* b = gr ? s->engine().box(gr->gameId) : nullptr;
    if (!b) {
        ImGui::TextColored(kDim, "No game yet.");
        return;
    }
    const GameWp g = hub_game_wp(w(), *b, 8);
    if (g.home.empty()) {
        ImGui::TextColored(kDim, "No play records for this game (seasons before last keep only the box score).");
        return;
    }
    const bool homeMe = b->home == me();
    auto mine = [&](double home) { return homeMe ? home : 1.0 - home; };
    ImGui::Text("%s %d, %s %d", tname(b->away).c_str(), b->score[1], tname(b->home).c_str(), b->score[0]);
    ImGui::SameLine();
    ImGui::TextColored(kDim, "  your win probability before every play (the public model%s)", g.fitted ? "" : "; not fitted yet: placeholders");
    // the graph: 50 % across the middle, the quarters marked, the key plays numbered
    {
        const float W = ImGui::GetContentRegionAvail().x - 10, H = 160;
        const ImVec2 o = ImGui::GetCursorScreenPos();
        ImDrawList* d = ImGui::GetWindowDrawList();
        d->AddRectFilled(o, ImVec2(o.x + W, o.y + H), IM_COL32(30, 32, 38, 255), 4);
        const float x0 = o.x + 34, x1 = o.x + W - 8;
        const std::size_t n = g.home.size();
        auto X = [&](std::size_t i) { return x0 + (x1 - x0) * (n > 1 ? static_cast<float>(i) / static_cast<float>(n - 1) : 0.f); };
        auto Y = [&](double p) { return o.y + 8 + (H - 16) * static_cast<float>(1.0 - p); };
        for (double t : {0.25, 0.5, 0.75}) d->AddLine(ImVec2(x0, Y(t)), ImVec2(x1, Y(t)), t == 0.5 ? IM_COL32(120, 120, 130, 255) : IM_COL32(60, 62, 70, 255));
        d->AddText(ImVec2(o.x + 4, Y(1) - 2), IM_COL32(150, 150, 160, 255), "100");
        d->AddText(ImVec2(o.x + 8, Y(0.5) - 7), IM_COL32(150, 150, 160, 255), "50");
        d->AddText(ImVec2(o.x + 14, Y(0) - 12), IM_COL32(150, 150, 160, 255), "0");
        for (std::size_t i = 1; i < n; ++i)
            if (g.quarter[i] != g.quarter[i - 1]) {
                d->AddLine(ImVec2(X(i), o.y + 4), ImVec2(X(i), o.y + H - 4), IM_COL32(70, 72, 82, 255));
                const std::string q = g.quarter[i] >= 5 ? "OT" : fmt("Q%d", g.quarter[i]);
                d->AddText(ImVec2(X(i) + 3, o.y + 4), IM_COL32(150, 150, 160, 255), q.c_str());
            }
        for (std::size_t i = 1; i < n; ++i) {
            const double a = mine(g.home[i - 1]), c = mine(g.home[i]);
            const ImU32 col = c >= 0.5 ? IM_COL32(90, 150, 240, 255) : IM_COL32(225, 95, 85, 255);
            d->AddLine(ImVec2(X(i - 1), Y(a)), ImVec2(X(i), Y(c)), col, 2.0f);
        }
        for (std::size_t k = 0; k < g.swings.size(); ++k) {
            const auto i = static_cast<std::size_t>(g.swings[k].play) + 1;
            const ImVec2 c(X(i), Y(mine(g.home[i])));
            d->AddCircleFilled(c, 7, IM_COL32(230, 190, 80, 255));
            const std::string lbl = std::to_string(k + 1);
            d->AddText(ImVec2(c.x - 3.5f, c.y - 7), IM_COL32(20, 20, 20, 255), lbl.c_str());
        }
        ImGui::Dummy(ImVec2(W, H));
    }
    auto clk = [](int q, int c) { return fmt("%s %d:%02d", q >= 5 ? "OT" : fmt("Q%d", q).c_str(), c / 600, (c / 10) % 60); };
    ImGui::SeparatorText("Key plays (by how far they swung your win probability)");
    if (ImGui::BeginTable("swings", 5, (kTable & ~ImGuiTableFlags_ScrollY) | ImGuiTableFlags_SizingStretchProp)) {
        ImGui::TableSetupColumn("#", ImGuiTableColumnFlags_WidthFixed, 22);
        ImGui::TableSetupColumn("When", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 45);
        ImGui::TableSetupColumn("Play", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("Your WP", ImGuiTableColumnFlags_WidthFixed, 160);
        ImGui::TableHeadersRow();
        for (std::size_t k = 0; k < g.swings.size(); ++k) {
            const WpSwing& x = g.swings[k];
            const double a = mine(x.before), c = mine(x.after);
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kGold, "%zu", k + 1);
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", clk(x.quarter, x.clock).c_str());
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(x.team.c_str());
            ImGui::TableNextColumn();
            ImGui::TextWrapped("%s", x.text.c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(c > a ? kGreen : kRed, "%.0f %% -> %.0f %% (%+.0f)", 100 * a, 100 * c, 100 * (c - a));
        }
        ImGui::EndTable();
    }
    // the advice setting and the 4th-down review
    ImGui::SeparatorText("4th downs: the call against the model");
    director_note(true);
    const bool director = director_quality(w(), me()) >= 0;
    ImGui::BeginDisabled(!director);
    bool on = director && s->advice_on();
    if (ImGui::Checkbox("Game-day advice from your director, in games you run", &on)) s->set_advice_on(on);
    ImGui::EndDisabled();
    if (ImGui::IsItemHovered(ImGuiHoveredFlags_AllowWhenDisabled))
        ImGui::SetTooltip("The 3D game shows his line at each of your 4th downs, 2-point tries and timeouts. Your head coach ran this game\n"
                          "(his own judgement decided), so the gold lines are what your director would have said.");
    ImGui::SameLine();
    ImGui::TextColored(kDim, "(gold: what he'd have said on your calls; * the model's pick)");
    if (g.decisions.empty()) {
        ImGui::TextColored(kDim, "No 4th-down calls in this game.");
        return;
    }
    if (ImGui::BeginTable("fourths", 6, kTable | ImGuiTableFlags_SizingStretchProp, ImVec2(0, std::max(120.0f, ImGui::GetContentRegionAvail().y)))) {
        ImGui::TableSetupScrollFreeze(0, 1);
        ImGui::TableSetupColumn("When", ImGuiTableColumnFlags_WidthFixed, 70);
        ImGui::TableSetupColumn("Team", ImGuiTableColumnFlags_WidthFixed, 45);
        ImGui::TableSetupColumn("Situation", ImGuiTableColumnFlags_WidthFixed, 160);
        ImGui::TableSetupColumn("Call", ImGuiTableColumnFlags_WidthFixed, 75);
        ImGui::TableSetupColumn("The model: each option's win probability for the side with the ball", ImGuiTableColumnFlags_WidthStretch);
        ImGui::TableSetupColumn("WP lost", ImGuiTableColumnFlags_WidthFixed, 60);
        ImGui::TableHeadersRow();
        for (const WpDecision& x : g.decisions) {
            const bool ours = x.team == me();
            ImGui::TableNextRow();
            ImGui::TableNextColumn();
            ImGui::TextColored(kDim, "%s", clk(x.quarter, x.clock).c_str());
            ImGui::TableNextColumn();
            ImGui::TextColored(ours ? kGold : ImVec4(1, 1, 1, 1), "%s", x.team.c_str());
            ImGui::TableNextColumn();
            ImGui::Text("4th & %d, %s %d", x.distance, x.yardline < 50 ? "own" : "their", x.yardline < 50 ? x.yardline : 100 - x.yardline);
            ImGui::TableNextColumn();
            ImGui::TextUnformatted(x.chose.c_str());
            ImGui::TableNextColumn();
            std::string opts;
            for (const auto& o : x.model.options) {
                const std::string ch = o.chance >= 0 ? fmt(" (%.0f %% to %s)", 100 * o.chance, o.option == "go" ? "convert" : "make") : "";
                opts += fmt("%s%s%s %.0f %%%s", opts.empty() ? "" : "    ", o.option == x.model.pick ? "* " : "", o.option.c_str(), 100 * o.wp, ch.c_str());
            }
            ImGui::TextUnformatted(opts.c_str());
            if (ours && director && s->advice_on()) ImGui::TextColored(kGold, "%s", x.line.c_str());
            ImGui::TableNextColumn();
            if (x.wpLost > 0.0005) ImGui::TextColored(x.wpLost >= 0.02 ? kRed : kGold, "%.1f %%", 100 * x.wpLost);
            else ImGui::TextColored(kGreen, "-");
        }
        ImGui::EndTable();
    }
}

// C7: a stat or metric filter (free agency, the trade finder): pick the number, the test, the bar.
bool App::stat_filter(const char* id, HubFilter& f)
{
    ImGui::PushID(id);
    bool changed = false;
    const auto& stats = hub_stats(w());
    const HubStat* cur = nullptr;
    for (const auto& st : stats)
        if (st.key == f.key) cur = &st;
    ImGui::SetNextItemWidth(260);
    if (ImGui::BeginCombo("##stat", cur ? cur->name.c_str() : "Filter by any stat or metric", ImGuiComboFlags_HeightLarge)) {
        if (ImGui::Selectable("No filter", !cur)) {
            f = HubFilter{};
            changed = true;
        }
        std::string group;
        for (const auto& st : stats) {
            if (st.group != group) {
                group = st.group;
                ImGui::SeparatorText(group.c_str());
            }
            ImGui::PushID(st.key.c_str());
            if (ImGui::Selectable(st.name.c_str(), cur == &st)) {
                f.key = st.key;
                f.atMost = false;
                f.min = 0;
                f.minPct = st.metric ? 75.0f : -1.0f;
                changed = true;
            }
            ImGui::PopID();
        }
        ImGui::EndCombo();
    }
    if (cur) {
        ImGui::SameLine();
        int mode = f.minPct >= 0 ? 2 : f.atMost ? 1 : 0;
        const char* modes[] = {"at least", "at most", "percentile at least"};
        ImGui::SetNextItemWidth(205);
        if (ImGui::Combo("##mode", &mode, modes, cur->metric ? 3 : 2)) {
            f.atMost = mode == 1;
            f.minPct = mode == 2 ? std::max(f.minPct, 75.0f) : -1.0f;
            changed = true;
        }
        ImGui::SameLine();
        ImGui::SetNextItemWidth(110);
        if (f.minPct >= 0) changed |= ImGui::SliderFloat("##pct", &f.minPct, 0, 99, "%.0f");
        else changed |= ImGui::InputDouble("##min", &f.min, 0, 0, "%.2f");
    }
    ImGui::PopID();
    return changed;
}

void App::stat_cell(const HubFilter& f, int season, const AnPercentiles& P, const std::string& playerId)
{
    double v = 0;
    float pct = -1;
    if (!f.on() || !hub_stat_value(w(), P, season, playerId, f.key, v, pct)) {
        ImGui::TextColored(kDim, "-");
        return;
    }
    if (f.key.rfind("m:", 0) == 0) {
        const MetricDef& m = an_metrics(w())[static_cast<std::size_t>(an_metric_index(w(), f.key.substr(2)))];
        ImGui::TextUnformatted(an_format(m, v).c_str());
        ImGui::SameLine(0, 6);
        pct_bar(pct, m.better == "style", 60);
    } else ImGui::Text("%.0f", v);
}

// ---------------------------------------------------------------- main

struct Args {
    std::string config = "stage4-8", team, screen, view, shot, save, load;
    std::uint64_t seed = 2027;
    int stops = 0, width = 1600, height = 900, picks = 0, toWeek = 0;
    bool toMine = false, planShot = false, toExpiring = false, toFa = false;
    bool shotMode = false;
    bool noDirector = false; // the shot check: your director of analytics gone (the "no director" states, #14 C6)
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
        else if (k == "--no-director") a.noDirector = true;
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
        if (a.noDirector)
            for (auto& st : app.s->w().st.staff)
                if (st.teamId == app.me() && st.role == "Director of analytics") st.leaving = true;
        if (!a.screen.empty()) {
            const auto slash = a.screen.find('/');
            app.go(a.screen.substr(0, slash), slash == std::string::npos ? "" : a.screen.substr(slash + 1));
            if (app.screen.empty()) app.screen = "Calendar";
        }
        if (!a.view.empty()) {
            if (a.view.rfind("tidbits:", 0) == 0) {
                // the best-rated player your director has tidbits on (the C5 page check)
                const Player* best = nullptr;
                for (const auto& p : app.w().st.players)
                    if (p.status == Status::Roster && (!best || p.overall > best->overall) && !player_tidbits(app.w(), app.me(), p.id).empty()) best = &p;
                if (best) app.player = best->id;
                app.playerView = a.view.substr(8);
            } else if (a.view.rfind("player:", 0) == 0) {
                // the starting QB's page (over whatever screen the stop opened)
                const auto& chart = app.w().teams.at(app.me()).depth.chart;
                app.player = chart.at("base_off").at("QB").front();
                app.playerView = a.view.substr(7);
            } else if (app.screen == "Recap") app.recapView = a.view;
            else if (app.screen == "Reports") app.reportView = a.view;
            else if (a.view.rfind("filter:", 0) == 0) {
                // filter:<key>:<min percentile>, e.g. filter:m:epa_db:75 (free agency and the trade finder)
                const std::string rest = a.view.substr(7);
                const auto c = rest.rfind(':');
                HubFilter f;
                f.key = rest.substr(0, c);
                f.minPct = std::stof(rest.substr(c + 1));
                app.faFilter = app.tradeFilter = f;
                app.tradeFindOpen = true;
            }
            else if (app.screen == "Stats") app.hubStats = a.view;
            else if (app.screen == "Advanced") app.hubAdv = a.view;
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
