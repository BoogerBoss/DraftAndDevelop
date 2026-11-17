#pragma once

#include <map>
#include <string>
#include <vector>

#include "footballmgmt/data.h"

namespace fmgmt {

// Calendar dates for the dated league year (Topics 3-6). A day is a plain integer: days since
// 1970-01-01 (proleptic Gregorian), so date maths is integer maths and never touches a wall clock.

struct CivilDate {
    int year = 1970, month = 1, day = 1;
};

int day_number(int year, int month, int day);
CivilDate civil(int dayNumber);
int weekday(int dayNumber);                 // 0 = Sunday ... 6 = Saturday
std::string date_label(int dayNumber);      // "Mar 11 2027"
std::string iso_date(int dayNumber);        // "2027-03-11"

struct YearEvent {
    std::string id, name;
    int day = 0; // day number
};

// One league year's dates, resolved from data/league/year.json and the rules.
struct LeagueYearDates {
    int season = 0;                  // league year Y (season Y is played Sep Y - Feb Y+1)
    int start = 0, nextStart = 0;    // first day of league years Y and Y+1
    int opener = 0;                  // first regular-season Sunday
    std::vector<YearEvent> events;   // sorted by day, then data order
    std::vector<int> preseasonGames; // days
    std::vector<int> weekGames;      // regular-season week w (1-based) -> day, index w-1
    std::vector<int> playoffRounds;  // round r -> day (the last one is the championship)
    int tradeDeadline = 0;
    int injuryReportOffset = 3;

    int day_of(const std::string& eventId) const; // throws if unknown
    std::vector<const YearEvent*> on(int day) const;
    // Which part of the year a day is in: "offseason", "preseason", "regular", "playoffs" or "postseason".
    std::string part(int day) const;
    int week_of(int day) const; // regular-season week whose game day is on or after `day` (1-based), 0 outside
};

struct YearData {
    int startMonth = 3, startDay = 11;
    struct Ev {
        std::string id, name, anchor;
        int month = 0, day = 0, offset = 0;
        bool weekendToMonday = false;
    };
    std::vector<Ev> events;
    int lastPreseasonOffset = -16, tradeDeadlineDayAfterGame = 2, championshipGapWeeks = 2, injuryReportDayAfterGame = 3;
};
YearData load_year_data(const DataDir& dir);

// Resolves league year `season`: preseasonGames / regularWeeks / playoffRounds / tradeDeadlineWeek come
// from the rules and the schedule.
LeagueYearDates resolve_year(const YearData& yd, int season, int preseasonGames, int regularWeeks, int playoffRounds, int tradeDeadlineWeek);

} // namespace fmgmt
