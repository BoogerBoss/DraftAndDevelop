"""Names check: the game's own team, stadium, college, agency and sponsor names against real ones.

Run from the repo root:  py -I tools/names/names_check.py [--out docs/reports/m7/names-check.txt]

The real names are in data/league/real-names.json (a reference list, not game data). This is a review list for Rob,
not a gate: it exits 0, except 1 when a game team nickname is on data/league/name-blocklist.json, because
brand.cpp's name_check already forbids those (a bug, not a review item).
"""

import argparse
import json
import re
import sys
import unicodedata
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
DATA = ROOT / "data"


def strip_comments(text):
    """Drops // comments, leaving "//" inside strings (URLs) alone."""
    out, i, in_str = [], 0, False
    while i < len(text):
        c = text[i]
        if in_str:
            out.append(c)
            if c == "\\":
                out.append(text[i + 1])
                i += 1
            elif c == '"':
                in_str = False
        elif c == '"':
            in_str = True
            out.append(c)
        elif text.startswith("//", i):
            while i < len(text) and text[i] != "\n":
                i += 1
            continue
        else:
            out.append(c)
        i += 1
    return "".join(out)


def load(rel):
    return json.loads(strip_comments((DATA / rel).read_text(encoding="utf-8")))


def norm(s):
    """As brand.cpp norm(): ASCII letters and digits only, lower case, one trailing "s" dropped (past 3 letters)."""
    out = "".join(c.lower() for c in s if c.isascii() and c.isalnum())
    return out[:-1] if len(out) > 3 and out.endswith("s") else out


def loose(s):
    """A looser key for near matches: accents folded, and a plural "es" dropped too (Conquistadores ~ Conquistadors)."""
    s = unicodedata.normalize("NFKD", s)
    out = "".join(c.lower() for c in s if c.isascii() and c.isalnum())
    for end in ("es", "s"):
        if len(out) > 4 and out.endswith(end):
            return out[: -len(end)]
    return out


def core(s, generic):
    """The distinctive part of a name: its words less the generic ones (Stadium, University...), as one key."""
    s = unicodedata.normalize("NFKD", s).lower().replace("a&m", "am").replace("&", " and ")
    words = [w for w in re.findall(r"[a-z0-9]+", s) if w not in generic]
    return norm("".join(words))


STADIUM_WORDS = {"stadium", "field", "dome", "arena", "park", "centre", "center", "the", "at", "memorial", "coliseum",
                 "bowl", "estadio", "stade", "de", "la", "le"}
COLLEGE_WORDS = {"university", "college", "state", "community", "technical", "tech", "institute", "of", "the", "and",
                 "am", "christian", "junior", "suny", "at"}
CONFERENCE_WORDS = {"conference", "league", "athletic", "athletics", "association", "intercollegiate", "the", "of", "and"}
AGENCY_WORDS = {"sports", "sport", "group", "management", "partners", "representation", "athletes", "athlete", "agency",
                "entertainment", "and", "inc", "corporation"}


def split_team(entry):
    """ "City|Nickname" -> (full, nickname); "Full name=Nickname" -> (full, nickname)."""
    if "=" in entry:
        full, nick = entry.split("=", 1)
    else:
        city, nick = entry.split("|", 1)
        full = f"{city} {nick}"
    return full.strip(), nick.strip()


def game_teams():
    """Every team name the game ships: (nickname, full name, where)."""
    teams = load("league/teams.json")
    city = {s["id"]: s["city"] for s in teams["slots"]}
    out = []
    for i in teams["identities"]:
        out.append((i["name"], i["fullName"], f"league/teams.json identity {i['slot']}"))
    for slot, options in load("league/identity-pool.json")["pool"].items():
        for o in options:
            out.append((o["name"], f"{city.get(slot, slot)} {o['name']}", f"league/identity-pool.json pool {slot}"))
    for c in load("league/spring.json")["candidates"]:
        out.append((c["name"], f"{c['city']} {c['name']}", f"league/spring.json candidate {c['id']}"))
    return out


def check_teams(real, rows):
    blocked = {}
    for league, names in load("league/name-blocklist.json")["leagues"].items():
        for n in names:
            blocked.setdefault(norm(n), league)
    by_nick, by_full, by_loose = defaultdict(list), defaultdict(list), defaultdict(list)
    for league, block in real["teams"].items():
        for entry in block["names"]:
            full, nick = split_team(entry)
            tag = (f"{full} ({league})", block["status"])
            by_full[norm(full)].append(tag)
            if len(norm(nick)) > 2:  # "FC", "SC" alone say nothing
                by_nick[norm(nick)].append(tag)
                by_loose[loose(nick)].append(tag)
    college = {norm(n): n for n in real["collegeNicknames"]}

    def label(tags):
        return "; ".join(sorted({t for t, _ in tags}))

    bugs = []
    for nick, full, where in game_teams():
        k = norm(nick)
        if k in blocked:
            bugs.append(("a1 on the name blocklist (name_check bug)", nick, where, f"a {blocked[k]} nickname"))
        if norm(full) in by_full:
            rows.append(("a2 full name is a real team", full, where, label(by_full[norm(full)])))
        current = [t for t in by_nick.get(k, []) if t[1] == "current"]
        other = [t for t in by_nick.get(k, []) if t[1] != "current"]
        if current:
            rows.append(("a3 nickname of a current pro team", nick, where, label(current)))
        if other:
            rows.append(("a4 nickname of a former or minor-league team", nick, where, label(other)))
        near = by_loose.get(loose(nick), []) if k not in by_nick else []
        if near:
            rows.append(("a5 near: same nickname but for the plural", nick, where, label(near)))
        if k in college:
            rows.append(("a6 nickname of a college team", nick, where, college[k]))
    rows.extend(bugs)
    return bugs


def check_stadiums(real, rows):
    exact = {norm(s): s for s in real["stadiums"]}
    cores = defaultdict(list)
    for s in real["stadiums"]:
        if core(s, STADIUM_WORDS):
            cores[core(s, STADIUM_WORDS)].append(s)
    names = [(i["stadiumName"], f"league/teams.json identity {i['slot']}") for i in load("league/teams.json")["identities"]]
    names += [(c["stadiumName"], f"league/stadiums.json cities {c['id']}") for c in load("league/stadiums.json")["cities"]]
    for name, where in names:
        if norm(name) in exact:
            rows.append(("b1 stadium name is a real stadium", name, where, exact[norm(name)]))
        elif core(name, STADIUM_WORDS) in cores:
            rows.append(("b2 near: same name but for Stadium/Field/Dome", name, where, "; ".join(sorted(set(cores[core(name, STADIUM_WORDS)])))))
    return names


def check_colleges(real, rows):
    exact, cores = {}, defaultdict(list)
    for common, formal, _ in real["colleges"]:
        exact[norm(common)] = exact[norm(formal)] = formal
        cores[core(formal, COLLEGE_WORDS)].append(formal)
    for name in real["otherColleges"]:
        exact[norm(name)] = name
        cores[core(name, COLLEGE_WORDS)].append(name)
    cores.pop("", None)
    data = load("players/names/colleges.json")
    names = [(c[0], f"players/names/colleges.json conference {conf['name']}") for conf in data["conferences"] for c in conf["colleges"]]
    names += [(c, "players/names/colleges.json small") for c in data["small"]]
    for name, where in names:
        if norm(name) in exact:
            rows.append(("c1 college is a real college", name, where, exact[norm(name)]))
        elif core(name, COLLEGE_WORDS) in cores:
            rows.append(("c2 near: same name but for University/State/College", name, where, "; ".join(sorted(set(cores[core(name, COLLEGE_WORDS)])))))
    conf_cores = defaultdict(list)
    for c in real["conferences"]:
        conf_cores[core(c, CONFERENCE_WORDS)].append(c)
    for conf in data["conferences"]:
        k = core(conf["name"], CONFERENCE_WORDS)
        if k in conf_cores:
            rows.append(("c3 conference matches a real conference", conf["name"], "players/names/colleges.json conferences", "; ".join(conf_cores[k])))
    return names


def check_other(real, rows):
    # Agencies: the five named big agencies, and the templates that put a surname in front ("{last} Sports").
    real_exact = {norm(a): a for a in real["agencies"]}
    real_core = {core(a, AGENCY_WORDS): a for a in real["agencies"] if core(a, AGENCY_WORDS)}
    for a in load("contracts/agents.json")["agencies"]:
        k = norm(a["name"])
        if k in real_exact or core(a["name"], AGENCY_WORDS) in real_core:
            rows.append(("d1 agency is a real agency", a["name"], "contracts/agents.json agencies", real_exact.get(k) or real_core[core(a["name"], AGENCY_WORDS)]))
    surnames = {n.lower() for n in load("players/names/names.json")["last"]}
    templates = load("contracts/agency.json")["agencies"]["names"]
    for a in real["agencies"]:
        first = a.split()[0]
        if first.lower() in surnames:
            for made in (t.replace("{last}", first) for t in templates):
                if norm(made) in real_exact:
                    rows.append(("d2 agency template can make a real agency's name", made, "contracts/agency.json agencies.names + players/names/names.json last", a))
    # Sponsors: every first x second name the generator can make, and the sponsor part of stadium names.
    companies = {norm(c): c for c in real["companies"]}
    names = load("business/sponsors.json")["names"]
    for f in names["first"]:
        for s in names["second"]:
            if norm(f"{f} {s}") in companies:
                rows.append(("d3 sponsor name is a real company", f"{f} {s}", "business/sponsors.json names", companies[norm(f"{f} {s}")]))
    words = lambda s: re.findall(r"[a-z0-9]+", s.lower())
    for i in load("league/teams.json")["identities"]:
        sw = words(i["stadiumName"])
        for c in real["companies"]:
            cw = words(c)
            if cw and any(sw[j:j + len(cw)] == cw for j in range(len(sw))):
                rows.append(("d4 stadium name has a real company's name in it", i["stadiumName"], f"league/teams.json identity {i['slot']}", c))
    # League names.
    leagues = {norm(n): n for n in real["leagues"]}
    for name, where in [(load("league/league.json")["name"], "league/league.json name"), (load("league/spring.json")["name"], "league/spring.json name")]:
        if norm(name) in leagues:
            rows.append(("d5 league name is a real league", name, where, leagues[norm(name)]))


def count_cities():
    places = {c["name"] for c in load("league/cities.json")["cities"]}
    places |= {c["name"] for c in load("league/stadiums.json")["cities"]}
    places |= {c["city"] for c in load("league/spring.json")["candidates"]}
    places |= {c["name"] for c in load("league/international-sites.json")["sites"]}
    home = load("players/names/hometowns.json")
    places |= {t for s in home["us"] for t in s["towns"]}
    places |= {p["place"].split(",")[0] for p in home["international"]}
    return len(places)


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--out", help="also write the report to this file (relative to the repo root)")
    args = ap.parse_args()

    real = load("league/real-names.json")
    rows = []
    bugs = check_teams(real, rows)
    stadiums = check_stadiums(real, rows)
    colleges = check_colleges(real, rows)
    check_other(real, rows)
    teams = game_teams()

    groups = defaultdict(list)
    for cat, name, where, what in rows:
        groups[cat].append((name.lower(), where, f"{cat[:2]} | {name} | {where} | matches {what}"))
    lines = ["Names check: the game's own names against real ones (data/league/real-names.json).",
             "Each line: category | the game's name | where it is | what it matches. A review list: Rob decides on each.",
             "",
             f"Checked: {len(teams)} team names (shipped, rebrand pool, spring), {len(stadiums)} stadium names, "
             f"{len(colleges)} college names, agencies, sponsor names, league names.",
             f"Cities: {count_cities()} city and town names in the data are real places, on purpose; they stay.",
             ""]
    for cat in sorted(groups):
        lines.append(f"== {cat} ({len(groups[cat])})")
        lines += [line for _, _, line in sorted(groups[cat])]
        lines.append("")
    if not groups:
        lines.append("No matches.")
    report = "\n".join(lines)
    print(report)
    if args.out:
        out = ROOT / args.out
        out.parent.mkdir(parents=True, exist_ok=True)
        out.write_text(report + "\n", encoding="utf-8")
    return 1 if bugs else 0


if __name__ == "__main__":
    sys.exit(main())
