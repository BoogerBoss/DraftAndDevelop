#pragma once

// Group 8 (M0, approved 2026-11-26; docs/handoffs/group8-m0-person-plan.md): the person layer's shared pieces. A player
// who goes into coaching keeps his id; his person layer is copied once at retirement (staff_career.h). The pieces here
// exist once, in one form, for players and staff alike.

#include <map>
#include <set>
#include <string>
#include <vector>

namespace fmgmt {

// MG27: one dated mood reason (Topic 5 S3): a true size that fades to nothing over fadeDays. Players' morale and,
// since #13, staff morale (S1: one word for both) use it.
struct MoodReason {
    int day = 0, fadeDays = 28;
    std::string kind, cause, team;
    double size = 0;
    double vented = 0; // #6: the share that no longer counts toward pressure (a break aired it)
};

// #13 / #68: one past or present job. `team` is a club id; a job away from the league (college, a playing career
// elsewhere) has an empty team and a `place` ("a mid-level college"). `to` = 0: he still holds it.
struct CareerJob {
    int from = 0, to = 0;   // seasons
    std::string team, role, place;
    std::string note;       // a short line of what happened ("unit ranked 4th", "fired")
};

// ---- #16 your career (group 8 M3). Data: data/owner/career.json, data/owner/interviews.json. API: seat.h.

// One head-of-football seat a person held (you, or an AI GM): the resume's row (section 5). Updated at each of the
// club's reviews; `to` = 0 while he holds it. A league-start GM's past seats are generated (`generated`).
struct SeatTerm {
    std::string person, team;         // person: "you" or a staff id
    int from = 0, to = 0;             // seasons
    int fromDay = -1, endDay = -1;    // the days he took and left the seat (-1 unknown: a generated past)
    int lastSeason = -1;              // the last season its review was counted
    int devStarts = 0;                // the club's own draft picks who started 8+ games, summed by season
    int seasons = 0, wins = 0, losses = 0, ties = 0, divTitles = 0, trips = 0, playoffWins = 0, confTitles = 0, titles = 0;
    double baseShare = 0.5;           // the club's win share the season before he arrived (the turnaround's base)
    std::vector<double> shares;       // his seasons' win shares, oldest first
    int primaryMet = 0, primaryN = 0, secondaryMet = 0, secondaryN = 0, visionsMet = 0, visionsN = 0;
    double deadSum = 0;               // dead money, % of the cap, summed by season
    double capSpaceAtExit = -1, commitAtExit = -1, ageAtExit = -1; // cap space and next year's commitments ($M), roster age
    int eoy = 0, hirePicks = 0;       // Executive of the Year; staff-hire picks earned
    std::vector<std::string> hcHired; // head coaches he hired
    std::string ended, endLine;       // fired | not_renewed | resigned | left | retired ("" while in the seat)
    bool generated = false;
};

// You (#16): the President of Football Operations. `active` = a human career (false in the soaks, which play every
// club as AI); `proxy` = the soak's scripted you (section Soak checks), who goes through the market but never takes a
// seat. Your reputation uses the one ladder (R2); your pay comes from the club's staff budget (Q3 as Rob changed it).
struct You {
    bool active = false, proxy = false, retired = false;
    std::string name = "You", background;  // background: a label only (R11)
    std::string team;                      // "" out of work
    double reputation = 6.5;
    long long salary = 0;
    int contractEnd = 0, seatSince = 0, seatSinceDay = 0; // seasons; the day you took the seat
    double earningsM = 0;
    int firedSeason = -1, outSince = -1;   // the season you were last fired; the first season out of work (-1 employed)
    int cyclesOut = 0;                     // hiring cycles without a job
    bool directDue = false;                // the guarantee: the next open seat (the least attractive) offers you the job
    int slips = 0;                         // out-of-the-game reputation slips taken
    bool interviewedThisCycle = false;
    bool seeking = true;                   // out of work and looking (false: sitting the cycle out)
    std::set<std::string> interest;        // openings you asked about this cycle
    std::set<std::string> conditions;      // your offer's conditions at this club: keep_him | own_coach | owner_say
    std::vector<CareerJob> career;
    std::map<int, std::map<std::string, double>> tags; // personal reputation patterns by season (03 R4, across clubs)
    // soak (the proxy): fired in a cycle, interviewed in it, hired within `cycles`
    int proxyFiredCycle = -1, proxyCycles = 0;
    // seats opened in the proxy's current cycle (a cycle with none doesn't count); seats opened on Black Monday itself
    // (owners' reviews run before the cycle starts that day) belong to the next cycle
    int proxySeatsInCycle = 0, proxySeatsNext = 0;
    // #99 the "just hired" start (seat.h start_just_hired): the save opened on Black Monday with you out of work. The
    // cycle's season (-1 none), the seat that guarantees you an offer, its offer, and the question asked when you
    // decline your last offer (sit out a season, or take the guaranteed one).
    int justHiredSeason = -1;
    std::string guaranteeTeam;
    int guaranteeOffer = -1;
    bool guaranteeAsked = false;
    // #100 your earnings by club ($M; the legacy page's "the clubs that paid them") and the send-off when you retire
    std::map<std::string, double> earningsByTeam;
    int retiredSeason = -1;
    std::vector<std::string> sendOff;
};

// A club's search for its head of football (section 4): opens the day after its season ends; interviews, a
// shortlist, an offer with a deadline, the next man on a refusal.
struct SeatSearch {
    int id = 0, season = 0, opened = -1;   // opened: the day interviews began (-1 waiting for the club's season to end)
    std::string team, why, interim;        // why: fired | retired | not_renewed | left; interim: the acting head (a staff id)
    int stage = 0;                         // 0 waiting, 1 first interviews, 2 second, 3 offer out, 4 done
    std::vector<std::string> invited, shortlist, refused;
    std::map<std::string, double> score, fit; // the owner's read before interviews; interview fit
    std::string offerTo;
    int offerDay = -1, offerDeadline = -1, offerYears = 0;
    long long offerSalary = 0;
    std::string hired;
    int hiredDay = -1;
    bool direct = false;                   // the guarantee's offer (no interviews)
};

// Your interviews (section 4): the owner's questions; you answer by the deadline.
struct YouInterview {
    int id = 0, search = 0, stage = 1, day = 0, deadline = 0;
    std::string team;
    std::vector<std::string> questions;
    std::map<std::string, std::string> answers; // question -> reply
    bool done = false;
};

// An offer to you (section 4): years, your price (you may take up to 10 % less), the first vision and conditions.
struct SeatOffer {
    int id = 0, search = 0, day = 0, deadline = 0, years = 0;
    std::string team, vision, state = "open"; // open | accepted | declined | expired | withdrawn
    int visionYears = 0;
    long long ask = 0;
    std::vector<std::string> conditions;
};

// While employed (section 6): a club asked your owner for permission to talk to you (or you asked to apply).
struct YouApproach {
    int id = 0, day = 0, deadline = 0;
    std::string team;
    bool granted = false, applied = false; // applied: you asked your owner to apply there
    std::string answer;                    // "" open | listen | decline
};

// R9 (Rob's keep-him rule): another club offered your coach a job; with a Good tie he comes to you first.
struct KeepHim {
    int id = 0, day = 0, deadline = 0;
    std::string staffId, team, role;       // team: the club offering
    long long salary = 0;
    int years = 0;
    bool promotion = false;
    std::string answer;                    // "" open | counter | let_go
};

// #71 (group 8 M4): a retired person's page outlives him. Players and staff are erased when they retire, so the
// archive keeps what his page shows: who he was, his last job, his personality word and his career (his player file,
// season lines and honours, stays in World::files). One row per person; a player who went into coaching is archived
// when he retires from coaching, with both careers.
struct RetiredPerson {
    std::string id, first, last;
    std::string kind;                      // player | staff
    std::string role, group, position;     // last job ("Player" for players), a player's group and position
    std::string lastTeam;                  // "" = out of the league when he retired
    int season = 0, age = 0;               // the season he retired, his age then
    std::string personality;               // the archetype word (#24's label as built)
    std::vector<CareerJob> career;         // staff: his jobs (playing years included); players: built from his file
    int seasonsPlayed = 0;
    std::string name() const { return first + " " + last; }
};

// ---- #119 the Hall of Fame (hall_of_fame.h; data/league/hall_of_fame.json). One hall, three routes: player, coach,
// contributor (executives, you included).

// A selection committee member: one of the league's reporters (#55), with his lean. market "" = a national writer.
struct HofVoter {
    std::string id, name, lean, market; // lean: beat | analytics | hot_take | national
};

// A member of the hall. A seeded member (the set history's classes) has no person in the save (`person` "seed:N").
struct HofEntry {
    std::string person, name, route, position, team; // position: a player's group, a coach's or executive's last role
    int classYear = 0;          // "Hall of Fame, class of 2034" (the calendar year of the vote and the ceremony)
    int voteSeason = -1;        // the league year whose vote elected him (-1 seeded or by the commissioner)
    double share = 0;           // his share of the committee's ballots
    bool seeded = false, inducted = false, senior = false, byCommissioner = false;
};

// One finalist on one year's ballot (public after the vote).
struct HofFinalist {
    std::string person, name, route, word; // word: the case word on the day of the vote
    double caseScore = 0, share = 0;
    int yes = 0, seasonsEligible = 0;
    bool elected = false, senior = false;
};

// One year's vote, in the week before the championship game.
struct HofVote {
    int season = 0, classYear = 0, day = 0;
    std::vector<std::string> semifinalists;           // about 25
    std::vector<HofFinalist> finalists;               // 15, plus the seniors nominee
    std::map<std::string, std::vector<std::string>> ballots; // voter id -> the finalists he voted for (public)
};

struct HallOfFame {
    bool seeded = false;
    std::vector<HofVoter> committee;
    std::vector<HofEntry> members;
    std::vector<HofVote> votes;
    std::set<std::string> removed; // the commissioner took them out (never on a ballot again)
};

} // namespace fmgmt
