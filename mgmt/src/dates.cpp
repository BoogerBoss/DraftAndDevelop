#include "footballmgmt/dates.h"

#include <algorithm>

namespace fmgmt {

// Howard Hinnant's days_from_civil / civil_from_days.
int day_number(int y, int m, int d)
{
    y -= m <= 2;
    const int era = (y >= 0 ? y : y - 399) / 400;
    const unsigned yoe = static_cast<unsigned>(y - era * 400);
    const unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + static_cast<unsigned>(d) - 1;
    const unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int>(doe) - 719468;
}

CivilDate civil(int z)
{
    z += 719468;
    const int era = (z >= 0 ? z : z - 146096) / 146097;
    const unsigned doe = static_cast<unsigned>(z - era * 146097);
    const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    const int y = static_cast<int>(yoe) + era * 400;
    const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
    const unsigned mp = (5 * doy + 2) / 153;
    const unsigned d = doy - (153 * mp + 2) / 5 + 1;
    const unsigned m = mp < 10 ? mp + 3 : mp - 9;
    return {y + (m <= 2), static_cast<int>(m), static_cast<int>(d)};
}

int weekday(int z) { return ((z % 7) + 11) % 7; } // 1970-01-01 was a Thursday (4)

std::string date_label(int z)
{
    static const char* months[] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
    const CivilDate c = civil(z);
    return std::string(months[c.month - 1]) + " " + std::to_string(c.day) + " " + std::to_string(c.year);
}

std::string iso_date(int z)
{
    const CivilDate c = civil(z);
    char buf[16];
    std::snprintf(buf, sizeof buf, "%04d-%02d-%02d", c.year, c.month, c.day);
    return buf;
}

int LeagueYearDates::day_of(const std::string& id) const
{
    for (const auto& e : events)
        if (e.id == id) return e.day;
    throw DataError("league year: unknown event '" + id + "'");
}

std::vector<const YearEvent*> LeagueYearDates::on(int day) const
{
    std::vector<const YearEvent*> out;
    for (const auto& e : events)
        if (e.day == day) out.push_back(&e);
    return out;
}

std::string LeagueYearDates::part(int day) const
{
    const int camp = day_of("camp");
    if (day < camp) return "offseason";
    if (day < opener) return "preseason";
    if (!weekGames.empty() && day <= weekGames.back() + 1) return "regular";
    if (!playoffRounds.empty() && day <= playoffRounds.back() + 1) return "playoffs";
    return "postseason";
}

int LeagueYearDates::week_of(int day) const
{
    for (std::size_t i = 0; i < weekGames.size(); ++i)
        if (day <= weekGames[i] && day > weekGames[i] - 7) return static_cast<int>(i) + 1;
    return 0;
}

YearData load_year_data(const DataDir& dir)
{
    const Json j = dir.load("league/year.json");
    Problems p("league/year.json");
    YearData y;
    y.startMonth = j.at("leagueYearStart").at("month");
    y.startDay = j.at("leagueYearStart").at("day");
    for (const auto& e : j.at("events")) {
        YearData::Ev ev;
        ev.id = get_str(e, "id", p);
        ev.name = get_str(e, "name", p);
        ev.anchor = get_str(e, "anchor", p);
        ev.month = e.value("month", 0);
        ev.day = e.value("day", 0);
        ev.offset = e.value("offset", 0);
        ev.weekendToMonday = e.value("weekendToMonday", false);
        if (ev.anchor != "leagueYear" && ev.anchor != "nextLeagueYear" && ev.anchor != "opener" && ev.anchor != "fixed") p.add(ev.id + ": unknown anchor " + ev.anchor);
        if (ev.anchor == "fixed" && (ev.month < 1 || ev.month > 12 || ev.day < 1 || ev.day > 31)) p.add(ev.id + ": fixed dates need month and day");
        y.events.push_back(ev);
    }
    for (const char* need : {"league_year", "draft", "udfa", "camp", "cutdown", "waivers_ps", "season_end", "june1", "tag_deadline", "negotiating_window"}) {
        bool found = false;
        for (const auto& e : y.events) found = found || e.id == need;
        if (!found) p.add(std::string("missing required event '") + need + "'");
    }
    y.lastPreseasonOffset = get_int(j, "lastPreseasonOffset", p);
    y.tradeDeadlineDayAfterGame = get_int(j, "tradeDeadlineDayAfterGame", p);
    y.championshipGapWeeks = get_int(j, "championshipGapWeeks", p);
    y.injuryReportDayAfterGame = get_int(j, "injuryReportDayAfterGame", p);
    p.throw_if_any();
    return y;
}

LeagueYearDates resolve_year(const YearData& yd, int season, int preseasonGames, int regularWeeks, int playoffRounds, int tradeDeadlineWeek)
{
    LeagueYearDates L;
    L.season = season;
    L.start = day_number(season, yd.startMonth, yd.startDay);
    L.nextStart = day_number(season + 1, yd.startMonth, yd.startDay);
    // opener: the Sunday after the first Monday of September
    int d = day_number(season, 9, 1);
    while (weekday(d) != 1) ++d;
    L.opener = d + 6;
    // #18: a longer season (more games, a second bye) starts earlier so its playoffs come before the season's end
    for (const auto& e : yd.events)
        if (e.id == "season_end" && e.anchor == "nextLeagueYear")
            while (regularWeeks > 0 && L.opener + 7 * regularWeeks >= L.nextStart + e.offset) L.opener -= 7;
    for (const auto& e : yd.events) {
        int day = 0;
        if (e.anchor == "leagueYear") day = L.start + e.offset;
        else if (e.anchor == "nextLeagueYear") day = L.nextStart + e.offset;
        else if (e.anchor == "opener") day = L.opener + e.offset;
        else day = day_number(season, e.month, e.day) + e.offset;
        if (e.weekendToMonday) {
            if (weekday(day) == 6) day += 2;
            else if (weekday(day) == 0) day += 1;
        }
        L.events.push_back({e.id, e.name, day});
    }
    std::stable_sort(L.events.begin(), L.events.end(), [](const YearEvent& a, const YearEvent& b) { return a.day < b.day; });
    for (int i = preseasonGames - 1; i >= 0; --i) L.preseasonGames.push_back(L.opener + yd.lastPreseasonOffset - 7 * i);
    for (int w = 0; w < regularWeeks; ++w) L.weekGames.push_back(L.opener + 7 * w);
    int last = L.weekGames.empty() ? L.opener : L.weekGames.back();
    for (int r = 0; r < playoffRounds; ++r) {
        last += 7 * (r + 1 == playoffRounds ? yd.championshipGapWeeks : 1);
        L.playoffRounds.push_back(last);
    }
    if (tradeDeadlineWeek >= 1 && tradeDeadlineWeek <= regularWeeks) L.tradeDeadline = L.weekGames[static_cast<std::size_t>(tradeDeadlineWeek - 1)] + yd.tradeDeadlineDayAfterGame;
    L.injuryReportOffset = yd.injuryReportDayAfterGame;
    return L;
}

} // namespace fmgmt
