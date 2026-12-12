#include "footballmgmt/follow.h"

#include <algorithm>
#include <cmath>
#include <functional>

#include "footballmgmt/contract_grades.h"
#include "footballmgmt/ladders.h"
#include "footballmgmt/news.h"
#include "footballmgmt/person_page.h"
#include "footballmgmt/scout_review.h"
#include "footballmgmt/staff_career.h"

namespace fmgmt {

namespace {

const Json& FD(const World& w) { return w.dir.cached("story/follow.json"); }
const Json& TXD(const World& w) { return w.dir.cached("league/transactions.json"); }
const Json& CD(const World& w) { return w.dir.cached("staff/compare.json"); }

bool is_team_id(const World& w, const std::string& id)
{
    for (const auto& t : w.L.teams)
        if (t.id == id) return true;
    return false;
}

std::string team_name(const World& w, const std::string& id) { return is_team_id(w, id) ? w.L.team(id).name : id; }

std::string person_name(const World& w, const std::string& id)
{
    if (const Player* p = w.player(id)) return p->position + " " + p->name();
    if (const Staff* s = find_staff(w, id)) return s->role + " " + s->name();
    if (const RetiredPerson* r = retired_person(w, id)) return r->name();
    return id;
}

std::string word_of(const World& w, const std::string& alert)
{
    const Json& W = FD(w).at("words");
    return W.contains(alert) ? W.at(alert).get<std::string>() : alert;
}

const FollowEntry* entry_of(const World& w, const std::string& id)
{
    for (const auto& e : w.follow.entries)
        if (e.id == id) return &e;
    return nullptr;
}

// The day from which `id` counts (his follow, or the shortlist setting); -1 = not watched.
int watched_since(const World& w, const std::string& id, bool& viaShortlist)
{
    viaShortlist = false;
    if (const FollowEntry* e = entry_of(w, id)) return e->since;
    if (w.follow.shortlists && !w.userTeam.empty())
        for (const auto& l : w.shortlists)
            if (l.team == w.userTeam)
                for (const auto& en : l.entries)
                    if (en.playerId == id) {
                        viaShortlist = true;
                        return w.follow.shortlistsSince;
                    }
    return -1;
}

void add_alert(World& w, int day, const std::string& subject, const std::string& kind, const std::string& text, const std::string& playerId, bool shortlist)
{
    FollowAlert a;
    a.day = day;
    a.subject = subject;
    a.kind = kind;
    a.text = word_of(w, kind) + ": " + text;
    a.playerId = playerId;
    a.shortlist = shortlist;
    w.follow.alerts.push_back(a);
}

// A transaction's public face: its public line, else the kind and detail.
std::string public_line(const World& w, const Transaction& t)
{
    std::string line = !t.line.empty() ? t.line : t.detail;
    std::string who = t.playerId.empty() ? "" : person_name(w, t.playerId);
    std::string club = t.teamId.empty() ? "" : team_name(w, t.teamId);
    std::string out = who;
    if (!club.empty()) out += (out.empty() ? "" : ", ") + club;
    if (!line.empty()) out += (out.empty() ? "" : ": ") + line;
    else out += (out.empty() ? "" : ": ") + t.kind;
    return out;
}

std::string key_hash(const std::string& s) { return std::to_string(std::hash<std::string>{}(s) % 1000000007ULL); }

bool told(World& w, const std::string& key)
{
    if (w.follow.told.count(key)) return true;
    w.follow.told[key] = w.today;
    return false;
}

} // namespace

// ---------------------------------------------------------------- follow

std::string follow_kind(const World& w, const std::string& id)
{
    if (id.empty()) return "";
    if (is_team_id(w, id)) return "team";
    if (w.player(id)) return "player";
    if (find_staff(w, id)) return "staff";
    return "";
}

bool public_kind(const World& w, const std::string& kind)
{
    if (FD(w).at("person").contains(kind) || FD(w).at("team").contains(kind)) return true;
    for (const auto& t : TXD(w).at("types"))
        for (const auto& k : t.at("kinds"))
            if (k.get<std::string>() == kind) return true;
    return false;
}

std::string follow(World& w, const std::string& id)
{
    const std::string kind = follow_kind(w, id);
    if (kind.empty()) return "nobody to follow: " + id;
    if (entry_of(w, id)) return "";
    FollowEntry e;
    e.id = id;
    e.kind = kind;
    e.since = w.today;
    w.follow.entries.push_back(e);
    if (kind == "team") w.follow.directionRead[id] = w.teams.count(id) ? w.teams.at(id).directionRead : std::string();
    return "";
}

std::string unfollow(World& w, const std::string& id)
{
    auto& v = w.follow.entries;
    const auto it = std::find_if(v.begin(), v.end(), [&](const FollowEntry& e) { return e.id == id; });
    if (it == v.end()) return "not followed: " + id;
    v.erase(it);
    w.follow.directionRead.erase(id);
    return "";
}

bool is_following(const World& w, const std::string& id) { return entry_of(w, id) != nullptr; }

std::string follow_remind(World& w, const std::string& id, int days)
{
    if (days <= 0) return "remind in at least a day";
    if (const std::string err = follow(w, id); !err.empty()) return err;
    for (auto& e : w.follow.entries)
        if (e.id == id) e.remindDay = w.today + days;
    return "";
}

void follow_shortlists(World& w, bool on)
{
    if (on && !w.follow.shortlists) w.follow.shortlistsSince = w.today;
    w.follow.shortlists = on;
}

std::set<std::string> followed_people(const World& w)
{
    std::set<std::string> out;
    for (const auto& e : w.follow.entries)
        if (e.kind != "team") out.insert(e.id);
    if (w.follow.shortlists && !w.userTeam.empty())
        for (const auto& l : w.shortlists)
            if (l.team == w.userTeam)
                for (const auto& en : l.entries) out.insert(en.playerId);
    return out;
}

std::set<std::string> followed_teams(const World& w)
{
    std::set<std::string> out;
    for (const auto& e : w.follow.entries)
        if (e.kind == "team") out.insert(e.id);
    return out;
}

int follow_scan(World& w)
{
    const std::size_t before = w.follow.alerts.size();
    FollowState& F = w.follow;
    if (F.entries.empty() && !F.shortlists) { // nothing followed: keep up and stop
        F.logCursor = w.log.size();
        F.scanDay = w.today;
        return 0;
    }
    const Json& D = FD(w);
    const Json& P = D.at("person");
    const Json& T = D.at("team");
    std::set<std::string> big;
    for (const auto& r : D.at("bigRoles")) big.insert(r.get<std::string>());
    auto team_since = [&](const std::string& team) -> int {
        if (team.empty()) return -1;
        const FollowEntry* e = entry_of(w, team);
        return e && e->kind == "team" ? e->since : -1;
    };

    // 1. the transaction log (public kinds only)
    for (; F.logCursor < w.log.size(); ++F.logCursor) {
        const Transaction& t = w.log[F.logCursor];
        bool personTold = false;
        if (!t.playerId.empty() && P.contains(t.kind)) {
            bool viaList = false;
            const int since = watched_since(w, t.playerId, viaList);
            if (since >= 0 && t.day >= since) {
                add_alert(w, t.day, t.playerId, P.at(t.kind).get<std::string>(), public_line(w, t), t.playerId, viaList);
                personTold = true;
            }
        }
        if (personTold || !T.contains(t.kind)) continue;
        for (const std::string& club : {t.teamId, t.otherTeamId}) {
            const int since = team_since(club);
            if (since < 0 || t.day < since) continue;
            const Json& rule = T.at(t.kind);
            if (rule.contains("minProfile")) {
                const Player* p = t.playerId.empty() ? nullptr : w.player(t.playerId);
                if (!p || public_profile(w, *p) < rule.at("minProfile").get<double>()) break;
            }
            std::string alert = rule.at("alert").get<std::string>();
            if (t.kind == "staff_hired" || t.kind == "staff_agreed") // "a new head coach or GM"
                for (const auto& role : big)
                    if (t.detail.rfind(role, 0) == 0) alert = role == "General manager" ? "new_gm" : "new_head_coach";
            add_alert(w, t.day, club, alert, public_line(w, t), t.playerId, false);
            break; // one alert a line, even with both clubs followed
        }
    }

    // 2. the news feed and rumours (both trimmed as they grow: read the days since the last scan, told once by key)
    const int from = F.scanDay < 0 ? w.today : F.scanDay;
    std::set<std::string> txNews;
    for (const auto& [k, v] : w.storyData.at("news").at("kinds").items()) txNews.insert(k);
    for (auto it = w.news.rbegin(); it != w.news.rend() && it->day >= from - 1; ++it) {
        const NewsItem& n = *it;
        if (n.kind == "rollup" || txNews.count(n.kind)) continue; // a transaction's news: already told from the log
        const std::string key = "n|" + std::to_string(n.day) + "|" + n.kind + "|" + n.team + "|" + n.playerId + "|" + key_hash(n.headline);
        bool viaList = false;
        const int since = n.playerId.empty() ? -1 : watched_since(w, n.playerId, viaList);
        if (since >= 0 && n.day >= since) {
            if (!told(w, key)) add_alert(w, n.day, n.playerId, "news", n.headline, n.playerId, viaList);
        } else if (D.value("newsForTeam", true) && team_since(n.team) >= 0 && n.day >= team_since(n.team)) {
            if (!told(w, key)) add_alert(w, n.day, n.team, "news", n.headline, n.playerId, false);
        }
    }
    const Json& R = D.at("rumours");
    for (auto it = w.rumours.rbegin(); it != w.rumours.rend() && it->day >= from - 1; ++it) {
        const Rumour& r = *it;
        if (!R.contains(r.kind)) continue;
        const std::string key = "r|" + std::to_string(r.day) + "|" + r.kind + "|" + r.team + "|" + r.playerId + "|" + key_hash(r.text);
        bool viaList = false;
        const int since = r.playerId.empty() ? -1 : watched_since(w, r.playerId, viaList);
        if (since >= 0 && r.day >= since) {
            if (!told(w, key)) add_alert(w, r.day, r.playerId, R.at(r.kind).get<std::string>(), r.text, r.playerId, viaList);
        } else if (team_since(r.team) >= 0 && r.day >= team_since(r.team)) {
            if (!told(w, key)) add_alert(w, r.day, r.team, R.at(r.kind).get<std::string>(), r.text, r.playerId, false);
        }
    }

    // 3. head-of-football interviews: a search's interview list is public (the clubs file their requests)
    for (const SeatSearch& s : w.seatSearches) {
        if (s.stage < 1) continue;
        for (const auto& id : s.invited) {
            if (id == "you") continue;
            bool viaList = false;
            const int since = watched_since(w, id, viaList);
            if (since < 0) continue;
            const std::string key = "iv|" + std::to_string(s.id) + "|" + id;
            if (!told(w, key)) add_alert(w, w.today, id, "interviewed", person_name(w, id) + " interviews for " + team_name(w, s.team) + "'s head of football job", id, viaList);
        }
    }

    // 4. a followed club's direction in the media's read (#80; the real one stays private)
    for (auto& [team, last] : F.directionRead) {
        const auto t = w.teams.find(team);
        if (t == w.teams.end()) continue;
        const std::string now = t->second.directionRead;
        if (!now.empty() && now != last && !last.empty()) add_alert(w, w.today, team, "direction", team_name(w, team) + ": the media now read them as " + now, "", false);
        last = now;
    }

    // 5. reminders due
    for (auto& e : F.entries)
        if (e.remindDay >= 0 && w.today >= e.remindDay) {
            e.remindDay = -1;
            add_alert(w, w.today, e.id, "remind", e.kind == "team" ? team_name(w, e.id) : person_name(w, e.id), e.kind == "team" ? "" : e.id, false);
        }

    // forget old keys (news and rumours are read a day back at most; interviews last a hiring cycle)
    for (auto it = F.told.begin(); it != F.told.end();)
        it = it->second < w.today - 400 ? F.told.erase(it) : std::next(it);
    F.scanDay = w.today;
    return static_cast<int>(F.alerts.size() - before);
}

// ---------------------------------------------------------------- #102 compare staff

std::string compare_kind(const World& w, const std::string& role)
{
    if (is_coach_role(w, role)) return "coach";
    for (const auto& [kind, roles] : CD(w).at("kinds").items())
        for (const auto& r : roles)
            if (r.get<std::string>() == role) return kind;
    return role;
}

namespace {

// The step (0 = lowest) of a word on a 1-20 word scale, found by walking the scale; -1 unknown.
template <class F>
int word_step(const std::string& word, F wordAt)
{
    std::vector<std::string> order;
    for (double v = 1; v <= 20.001; v += 0.25) {
        const std::string x = wordAt(v);
        if (order.empty() || order.back() != x) order.push_back(x);
    }
    for (std::size_t i = 0; i < order.size(); ++i)
        if (order[i] == word) return static_cast<int>(i);
    return -1;
}

// A shown value's rank on the quality scale: a number (your own staff) is put on the word scale too, so a number and
// a word compare by word (nothing finer than what the words show).
double shown_rank(const World& w, const OJson& v)
{
    if (v.is_number()) return step_for(w, "quality", v.get<double>(), "1-20");
    if (v.is_string()) return word_step(v.get<std::string>(), [&](double x) { return label_for(w, "quality", x, "1-20"); });
    return -1;
}

std::string better(double a, double b, bool higherBetter = true)
{
    if (a < 0 || b < 0 || std::fabs(a - b) < 1e-9) return "";
    return (a > b) == higherBetter ? "a" : "b";
}

OJson text(const OJson& j)
{
    if (j.is_null()) return "-";
    return j;
}

} // namespace

OJson compare_staff(const World& w, const std::string& a, const std::string& b, const std::string& viewer)
{
    const Staff* A = find_staff(w, a);
    const Staff* B = find_staff(w, b);
    if (!A || !B) return {{"error", "compare takes two staff members"}};
    if (a == b) return {{"error", "pick two different people"}};
    const std::string ka = compare_kind(w, A->role), kb = compare_kind(w, B->role);
    if (ka != kb) return {{"error", "different kinds can't be compared (" + ka + " and " + kb + ")"}};
    const OJson pa = person_page(w, a, viewer), pb = person_page(w, b, viewer);
    auto tab = [](const OJson& page, const char* id) -> OJson {
        for (const auto& t : page.at("tabs"))
            if (t.at("id") == id) return t.at("body");
        return OJson::object();
    };
    const OJson& ha = pa.at("header");
    const OJson& hb = pb.at("header");
    OJson rows = OJson::array();
    auto row = [&](const std::string& section, const std::string& label, const OJson& x, const OJson& y, const std::string& best) {
        rows.push_back({{"section", section}, {"label", label}, {"a", text(x)}, {"b", text(y)}, {"better", best}});
    };
    // the header: role, club, age, reputation, the grade line, personality, your tie, flags
    row("Header", "Role", A->role, B->role, "");
    row("Header", "Team", ha.value("team", ""), hb.value("team", ""), "");
    row("Header", "Age", A->age, B->age, "");
    const auto rep_rank = [&](const Staff& s) { return static_cast<double>(word_step(reputation_word(w, s.reputation), [&](double v) { return reputation_word(w, v); })); };
    row("Header", "Reputation", reputation_word(w, A->reputation), reputation_word(w, B->reputation), better(rep_rank(*A), rep_rank(*B)));
    {
        const OJson ga = ha.value("grade", OJson::object()), gb = hb.value("grade", OJson::object());
        const OJson va = ga.contains("fit") ? ga.at("fit") : ga.value("verdict", OJson()), vb = gb.contains("fit") ? gb.at("fit") : gb.value("verdict", OJson());
        if (!va.is_null() || !vb.is_null()) row("Header", "Fit for his job", va, vb, A->role == B->role ? better(shown_rank(w, va), shown_rank(w, vb)) : "");
    }
    row("Header", "Personality", ha.value("personality", "Not known"), hb.value("personality", "Not known"), "");
    row("Header", "Tie with you", ha.value("tie", OJson::object()).value("word", "None"), hb.value("tie", OJson::object()).value("word", "None"), "");
    // ratings (the groups his role reads: primary and secondary of either role), fogged as on the page
    {
        std::set<int> idx;
        for (const Staff* s : {A, B})
            if (w.sd.roles.count(s->role)) {
                const StaffRole& r = w.sd.role(s->role);
                for (const auto* list : {&r.primary, &r.secondary})
                    for (const auto& alts : *list)
                        for (int i : alts) idx.insert(i);
            }
        const OJson ra = tab(pa, "profile").value("ratings", OJson::object()), rb = tab(pb, "profile").value("ratings", OJson::object());
        for (int i : idx) {
            if (i < 0 || i >= static_cast<int>(w.sd.ratings.size())) continue;
            const auto& d = w.sd.ratings[static_cast<std::size_t>(i)];
            const OJson va = ra.value(d.groupLabel, OJson::object()).value(d.label, OJson()), vb = rb.value(d.groupLabel, OJson::object()).value(d.label, OJson());
            row("Ratings", d.label, va, vb, better(shown_rank(w, va), shown_rank(w, vb)));
        }
    }
    // traits, coaching style (tendencies' words) and schemes
    {
        auto joined = [](const std::vector<std::string>& v) {
            std::string s;
            for (const auto& x : v) s += (s.empty() ? "" : ", ") + x;
            return s.empty() ? std::string("-") : s;
        };
        row("Style", "Traits", joined(A->traits), joined(B->traits), "");
        const OJson ta = tab(pa, "profile").value("tendencies", OJson::array()), tb = tab(pb, "profile").value("tendencies", OJson::array());
        for (const auto& x : ta) {
            OJson other;
            for (const auto& y : tb)
                if (y.at("key") == x.at("key")) other = y.at("word");
            row("Style", display_name(w, x.at("key").get<std::string>()), x.at("word"), other, "");
        }
        if (ka == "coach") {
            const int n = CD(w).value("schemesShown", 2);
            auto schemes = [&](const Staff& s) {
                std::vector<std::pair<double, std::string>> v;
                for (const auto& [fam, prof] : s.schemes) v.push_back({-prof.value, fam});
                std::sort(v.begin(), v.end());
                std::vector<std::string> out;
                for (const auto& [neg, fam] : v)
                    if (static_cast<int>(out.size()) < n) out.push_back(fam);
                return joined(out);
            };
            row("Style", "Schemes he knows best", schemes(*A), schemes(*B), "");
        }
    }
    // records: career history, a head of football's seats and deals, a scout's track record
    {
        auto last_jobs = [](const Staff& s) {
            std::string out;
            int n = 0;
            for (auto it = s.career.rbegin(); it != s.career.rend() && n < 3; ++it, ++n) {
                out += (out.empty() ? "" : "; ") + it->role + (it->team.empty() ? (it->place.empty() ? "" : ", " + it->place) : ", " + it->team) + " " +
                       std::to_string(it->from) + (it->to ? "-" + std::to_string(it->to) : "-") + (it->note.empty() ? "" : " (" + it->note + ")");
            }
            return out.empty() ? std::string("-") : out;
        };
        row("Records", "Career (latest)", last_jobs(*A), last_jobs(*B), "");
        if (ka == "executive") {
            auto seats = [&](const std::string& id, double& share) {
                int wins = 0, losses = 0, titles = 0, trips = 0;
                for (const auto& s : w.seatTerms)
                    if (s.person == id) { wins += s.wins; losses += s.losses; titles += s.titles; trips += s.trips; }
                share = wins + losses > 0 ? static_cast<double>(wins) / (wins + losses) : -1;
                return wins + losses == 0 ? std::string("-") : std::to_string(wins) + "-" + std::to_string(losses) + ", " + std::to_string(trips) + " playoff trips, " + std::to_string(titles) + " titles";
            };
            double sa = -1, sb = -1;
            const std::string xa = seats(a, sa), xb = seats(b, sb);
            row("Records", "Seats held", xa, xb, better(sa, sb));
            const GmRecord ga = gm_record(w, a), gb = gm_record(w, b);
            row("Records", "Deals graded", ga.finals, gb.finals, "");
            row("Records", "Big deals that worked", ga.finals ? OJson(std::to_string(static_cast<int>(std::lround(ga.bigHitRate * 100))) + "%") : OJson("-"),
                gb.finals ? OJson(std::to_string(static_cast<int>(std::lround(gb.bigHitRate * 100))) + "%") : OJson("-"),
                ga.finals && gb.finals ? better(ga.bigHitRate, gb.bigHitRate) : "");
        }
        if (ka == "scout") {
            // your own scouts: #111's track record; anyone else: the market's line (his word and his clubs' drafts)
            auto record = [&](const Staff& s, double& pct) -> OJson {
                pct = -1;
                if (!viewer.empty() && s.teamId == viewer)
                    for (const auto& r : scout_review_table(w, viewer))
                        if (r.scoutId == s.id) {
                            if (r.tooEarly) return "too early (" + std::to_string(r.settled) + " reads settled)";
                            pct = r.percentile;
                            return std::to_string(static_cast<int>(std::lround(r.hitRate * 100))) + "% hits, " + std::to_string(r.percentile) + "th percentile";
                        }
                const std::string line = scout_market_line(w, s.id);
                return line.empty() ? OJson("-") : OJson(line);
            };
            double pa2 = -1, pb2 = -1;
            const OJson ra = record(*A, pa2), rb = record(*B, pb2);
            row("Records", "Track record", ra, rb, better(pa2, pb2));
        }
    }
    // contract and asking price (his market value for his job; salary only for your own)
    {
        const OJson ca = ha.value("contract", OJson::object()), cb = hb.value("contract", OJson::object());
        row("Contract", "Through", ca.value("through", OJson()), cb.value("through", OJson()), "");
        if (ca.contains("salaryM") || cb.contains("salaryM")) row("Contract", "Salary ($M)", ca.value("salaryM", OJson()), cb.value("salaryM", OJson()), "");
        const double ma = static_cast<double>(market_value(w, *A, A->role)) / 1e6, mb = static_cast<double>(market_value(w, *B, B->role)) / 1e6;
        row("Contract", "Asking price ($M a year)", std::round(ma * 10) / 10, std::round(mb * 10) / 10, better(ma, mb, false));
    }
    OJson out;
    out["kind"] = ka;
    out["a"] = {{"id", a}, {"name", A->name()}, {"role", A->role}, {"team", A->teamId}};
    out["b"] = {{"id", b}, {"name", B->name()}, {"role", B->role}, {"team", B->teamId}};
    out["rows"] = rows;
    return out;
}

} // namespace fmgmt
