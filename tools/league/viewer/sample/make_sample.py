"""Write SAMPLE report JSON in the viewer contract format (docs/reports/json/SCHEMA.md).

This is NOT the management generator. It makes plausible fake data so the viewer can be built and
checked before the C++ library (mgmt/) exists. The C++ report tool must later write files with the
same shape. Deterministic: same --seed gives byte-identical files.

Usage:  py tools/league/viewer/sample/make_sample.py --out build/viewer-sample/json [--seed 2027]
"""
import argparse
import json
import math
import os
import random

SCHEMA_VERSION = 1
LEAGUE_NAME = "Football League of America"
SEASON = 2027
FOG_TEAMS_DEFAULT = 3

# ---------------------------------------------------------------- league data (sample values)
# id, city, team, primary, secondary, founded, identity, rival, stadium, naming, roof
TEAMS = [
    ("NY", "New York", "Skyline", "#36454f", "#ffbf00", 1946, "Glamour flagship; biggest market and payroll", "BOS", "Five Boroughs Stadium", "local", "open"),
    ("BOS", "Boston", "Freedom", "#a03c2c", "#f3e9d2", 1946, "Revolutionary underdog pride", "NY", "Revere Field", "local", "open"),
    ("PHI", "Philadelphia", "Founders", "#1f3a68", "#d8c49a", 1946, "Wrote the first rulebook; a civic institution", "DC", "Independence Field", "local", "open"),
    ("TOR", "Toronto", "Voyageurs", "#1f5e44", "#c8102e", 2014, "A national team for the whole country", "NY", "Northway Air Centre", "sponsor", "retractable"),
    ("DC", "Washington", "Statesmen", "#c8102e", "#14213d", 1952, "Political owners; a power franchise", "BAL", "Potomac Stadium", "local", "open"),
    ("BAL", "Baltimore", "Harbormasters", "#3f3b8c", "#b5a642", 1953, "Harbour town, blue-collar", "DC", "Fells Point Field", "local", "open"),
    ("PIT", "Pittsburgh", "Forge", "#111111", "#ff6a13", 1946, "Steel-town trenches; built, not bought", "CLE", "Allegheny Works", "local", "open"),
    ("CLE", "Cleveland", "Iron", "#53565a", "#ffffff", 1946, "Lake-freighter toughness; ultra-loyal fans", "PIT", "Cuyahoga Steel Field", "sponsor", "open"),
    ("MIA", "Miami", "Sol", "#f7b500", "#00a3ad", 1967, "Flashy and fast; free-agent destination", "ATL", "Tidewell Insurance Stadium", "sponsor", "canopy"),
    ("ATL", "Atlanta", "Firebirds", "#b31b1b", "#cd8c52", 1966, "Rose from the ashes; loud home crowd", "MIA", "Phoenix Dome", "local", "retractable"),
    ("CAR", "Charlotte", "Carolina Charm", "#00875a", "#b87333", 1993, "Southern charm, ruthless front office", "NSH", "Clover Field", "local", "open"),
    ("NSH", "Nashville", "Troubadours", "#3b5b8c", "#f3e9d2", 1999, "Game day built like a concert", "CAR", "Music Row Stadium", "local", "open"),
    ("LON", "London", "Swans", "#1d3f9a", "#ffffff", 2020, "Flagship of European football", "PAR", "Thameside Stadium", "local", "open"),
    ("MUN", "Munich", "Monks", "#111111", "#d4af37", 2020, "Disciplined, efficient, quietly ruthless", "MAD", "Kessler Motoren Arena", "sponsor", "open"),
    ("PAR", "Paris", "Lumière", "#5b3f8c", "#c0c0c0", 2020, "Elegant, showtime passing", "LON", "Stade de la Lumière", "local", "retractable"),
    ("MAD", "Madrid", "Imperials", "#9b111e", "#d4af37", 2020, "Rich aristocrats who expect to win", "MUN", "Estadio Imperial", "local", "retractable"),
    ("CHI", "Chicago", "Blizzard", "#4682b4", "#ffffff", 1946, "Old-school defence, cold-weather fortress", "DET", "The Icehouse", "local", "open"),
    ("DET", "Detroit", "Chrome", "#a8a9ad", "#c1121f", 1946, "Motor City glamour, boom and bust", "CHI", "Halvorsen Motors Dome", "sponsor", "dome"),
    ("MIN", "Minneapolis", "Pines", "#1e4d2b", "#c9a26b", 1961, "North-woods grinders", "CHI", "North Woods Stadium", "local", "open"),
    ("CIN", "Cincinnati", "Monarchs", "#5a2d82", "#d4af37", 1970, "Proud river town, royal purple tradition", "CLE", "The Crown", "local", "open"),
    ("KC", "Kansas City", "Twisters", "#4a5560", "#87ceeb", 1963, "Chaotic, high-tempo", "STL", "Heartland Grain Stadium", "sponsor", "open"),
    ("STL", "St. Louis", "Archers", "#14213d", "#d62828", 1946, "Original river-city power", "KC", "Gateway Field", "local", "open"),
    ("DEN", "Denver", "Prospectors", "#d4a017", "#6b4423", 1965, "Gold-rush gamblers; altitude edge", "LV", "The Motherlode", "local", "open"),
    ("LV", "Las Vegas", "Neon", "#111111", "#ff2fb4", 2002, "Big-bet owners; all-in every year", "DEN", "Aurelian Casino Dome", "sponsor", "dome"),
    ("DAL", "Dallas", "Wranglers", "#c19a6b", "#191970", 1961, "Oil and ranch money, swagger", "HOU", "Brazos Petroleum Stadium", "sponsor", "retractable"),
    ("HOU", "Houston", "Slicks", "#1a1a1a", "#008080", 1962, "Oil-boom risk-takers", "DAL", "The Refinery", "local", "retractable"),
    ("NO", "New Orleans", "Bayou", "#6a2c91", "#6b8e23", 1968, "Swampy, physical defence", "HOU", "Crescent Dome", "local", "dome"),
    ("MEX", "Mexico City", "Quetzales", "#00875a", "#c8102e", 1996, "Huge fan base, altitude", "LA", "Estadio Tenochtitlan", "local", "open"),
    ("LA", "Los Angeles", "Comets", "#0b1d3a", "#00e5ff", 1955, "Hollywood owners, highlight-reel offence", "BAY", "Starfall Pictures Stadium", "sponsor", "canopy"),
    ("BAY", "Bay Area", "Fog", "#9ea7ad", "#ff4f00", 1957, "Cerebral innovators", "LA", "Quantix Field", "sponsor", "open"),
    ("SEA", "Seattle", "Evergreens", "#05472a", "#d4af37", 1976, "Rain-soaked durability", "VAN", "Cascade Field", "local", "open"),
    ("VAN", "Vancouver", "Orcas", "#111111", "#ffffff", 2014, "Pack-hunting, swarming defence", "SEA", "Coal Harbour Stadium", "local", "retractable"),
]

# id, name, country, lat, lon, utc offset (winter), altitude m, climate, market 1-5, tax
CITIES = [
    ("NY", "New York", "USA", 40.71, -74.01, -5, 10, "humid continental", 5, "high"),
    ("BOS", "Boston", "USA", 42.36, -71.06, -5, 10, "humid continental", 4, "high"),
    ("PHI", "Philadelphia", "USA", 39.95, -75.17, -5, 12, "humid subtropical", 4, "high"),
    ("TOR", "Toronto", "Canada", 43.65, -79.38, -5, 76, "humid continental", 4, "high"),
    ("DC", "Washington", "USA", 38.91, -77.04, -5, 20, "humid subtropical", 4, "high"),
    ("BAL", "Baltimore", "USA", 39.29, -76.61, -5, 10, "humid subtropical", 3, "medium"),
    ("PIT", "Pittsburgh", "USA", 40.44, -80.00, -5, 230, "humid continental", 3, "medium"),
    ("CLE", "Cleveland", "USA", 41.50, -81.69, -5, 199, "humid continental", 2, "medium"),
    ("MIA", "Miami", "USA", 25.76, -80.19, -5, 2, "tropical", 4, "low"),
    ("ATL", "Atlanta", "USA", 33.75, -84.39, -5, 320, "humid subtropical", 4, "medium"),
    ("CAR", "Charlotte", "USA", 35.23, -80.84, -5, 230, "humid subtropical", 3, "medium"),
    ("NSH", "Nashville", "USA", 36.16, -86.78, -6, 169, "humid subtropical", 3, "low"),
    ("LON", "London", "UK", 51.51, -0.13, 0, 11, "oceanic", 5, "high"),
    ("MUN", "Munich", "Germany", 48.14, 11.58, 1, 520, "oceanic / continental", 4, "high"),
    ("PAR", "Paris", "France", 48.86, 2.35, 1, 35, "oceanic", 5, "high"),
    ("MAD", "Madrid", "Spain", 40.42, -3.70, 1, 650, "hot-summer mediterranean", 4, "high"),
    ("CHI", "Chicago", "USA", 41.88, -87.63, -6, 180, "humid continental", 5, "high"),
    ("DET", "Detroit", "USA", 42.33, -83.05, -5, 183, "humid continental", 3, "medium"),
    ("MIN", "Minneapolis", "USA", 44.98, -93.27, -6, 264, "humid continental", 3, "high"),
    ("CIN", "Cincinnati", "USA", 39.10, -84.51, -5, 147, "humid subtropical", 2, "medium"),
    ("KC", "Kansas City", "USA", 39.10, -94.58, -6, 277, "humid continental", 2, "medium"),
    ("STL", "St. Louis", "USA", 38.63, -90.20, -6, 142, "humid continental", 2, "medium"),
    ("DEN", "Denver", "USA", 39.74, -104.99, -7, 1609, "semi-arid", 3, "medium"),
    ("LV", "Las Vegas", "USA", 36.17, -115.14, -8, 610, "hot desert", 3, "low"),
    ("DAL", "Dallas", "USA", 32.78, -96.80, -6, 131, "humid subtropical", 5, "low"),
    ("HOU", "Houston", "USA", 29.76, -95.37, -6, 15, "humid subtropical", 5, "low"),
    ("NO", "New Orleans", "USA", 29.95, -90.07, -6, 1, "humid subtropical", 2, "medium"),
    ("MEX", "Mexico City", "Mexico", 19.43, -99.13, -6, 2240, "subtropical highland", 5, "medium"),
    ("LA", "Los Angeles", "USA", 34.05, -118.24, -8, 89, "mediterranean", 5, "high"),
    ("BAY", "San Francisco", "USA", 37.77, -122.42, -8, 16, "mediterranean", 5, "high"),
    ("SEA", "Seattle", "USA", 47.61, -122.33, -8, 53, "oceanic", 4, "low"),
    ("VAN", "Vancouver", "Canada", 49.28, -123.12, -8, 70, "oceanic", 3, "high"),
]

ALIGNMENT = [
    ("EAST", "East", [("ATL_D", "Atlantic", ["NY", "BOS", "PHI", "TOR"]),
                      ("CAP", "Capital", ["DC", "BAL", "PIT", "CLE"]),
                      ("SOU", "South", ["MIA", "ATL", "CAR", "NSH"]),
                      ("EUR", "Europe", ["LON", "MUN", "PAR", "MAD"])]),
    ("WEST", "West", [("NOR", "North", ["CHI", "DET", "MIN", "CIN"]),
                      ("FRO", "Frontier", ["KC", "STL", "DEN", "LV"]),
                      ("GUL", "Gulf", ["DAL", "HOU", "NO", "MEX"]),
                      ("PAC", "Pacific", ["LA", "BAY", "SEA", "VAN"])]),
]

# Stage-4 league: 8 teams, 2 conferences x 2 divisions x 2 teams (sample choice).
ALIGNMENT_8 = [
    ("EAST", "East", [("ATL_D", "Atlantic", ["NY", "BOS"]), ("CAP", "Capital", ["PIT", "CLE"])]),
    ("WEST", "West", [("NOR", "North", ["CHI", "DET"]), ("PAC", "Pacific", ["LA", "BAY"])]),
]
CONFIGS = {"default-32": ALIGNMENT, "stage4-8": ALIGNMENT_8}

TRAVEL_TIERS = [
    {"id": "local", "name": "Local", "maxKm": 500},
    {"id": "regional", "name": "Regional", "maxKm": 1500},
    {"id": "national", "name": "Cross-country", "maxKm": 4500},
    {"id": "intercontinental", "name": "Intercontinental", "maxKm": None},
]

# ---------------------------------------------------------------- rating definitions
RATING_GROUPS = [
    ("physical", "Physical", ["speed", "acceleration", "agility", "change_of_direction", "balance", "strength",
                              "jumping_reach", "stamina", "toughness", "recovery"]),
    ("mental", "Mental", ["anticipation", "play_recognition", "scheme_discipline", "pre_snap", "leadership", "hustle"]),
    ("passing", "Passing", ["arm_strength", "short_accuracy", "medium_accuracy", "deep_accuracy", "throw_on_run",
                            "throw_under_pressure", "play_fake", "break_sack", "release_speed", "pocket_presence",
                            "progressions"]),
    ("carrying", "Ball carrying", ["ball_security", "vision", "break_tackle", "trucking", "stiff_arm",
                                   "spin", "dead_leg", "jump_cut", "hurdle", "stop_and_go"]),
    ("receiving", "Receiving", ["catching", "catch_in_traffic", "spectacular_catch", "ball_tracking", "short_routes",
                                "medium_routes", "deep_routes", "release", "finding_space"]),
    ("blocking", "Blocking", ["pass_block_power", "pass_block_technique", "pass_block_footwork", "run_block_power",
                              "run_block_technique", "run_block_footwork", "lead_block", "blocking_in_space"]),
    ("pass_rush", "Pass rush", ["speed_rush", "power_rush", "technique_rush", "get_off", "double_teams"]),
    ("run_defence", "Run defence", ["block_shedding", "tackling", "hit_power", "pursuit", "anchor"]),
    ("coverage", "Coverage", ["man_coverage", "zone_coverage", "press", "coverage_footwork", "flip_hips",
                              "pass_breakups", "interceptions"]),
    ("kicking", "Kicking", ["kick_power", "kick_accuracy", "punt_power", "punt_accuracy", "long_snap", "returns"]),
]
DERIVED = [
    ("juke", "Juke", "carrying", ["spin", "dead_leg", "jump_cut", "hurdle", "stop_and_go"]),
    ("pass_block", "Pass block", "blocking", ["pass_block_power", "pass_block_technique", "pass_block_footwork"]),
    ("run_block", "Run block", "blocking", ["run_block_power", "run_block_technique", "run_block_footwork"]),
]
HIDDEN = ["consistency", "injury_proneness", "injury_severity", "healing", "composure", "concentration", "learning",
          "adaptability", "penalty_proneness", "dirtiness", "potential"]
TENDENCIES = [
    ("ball_hawk", "Ball hawk", "Safe play", "Goes for the ball"),
    ("aggression", "Aggression", "Controlled", "Plays on the edge"),
    ("throws_deep", "Throws deep", "Checks down", "Looks deep"),
    ("scramble", "Scramble", "Stays in pocket", "Takes off"),
    ("throw_away", "Throw away", "Holds it", "Throws it away"),
    ("willingness", "Willingness", "Avoids contact", "Takes on blocks"),
    ("hit_or_wrap", "Hit or wrap", "Wraps up", "Big hit"),
    ("seeks_contact", "Seeks contact", "Avoids contact", "Lowers the shoulder"),
    ("reach_for_it", "Reach for it", "Covers the ball", "Reaches for the line"),
    ("fair_catch", "Fair catch", "Returns everything", "Fair-catches"),
    ("shoots_gaps", "Shoots gaps", "Stays home", "Shoots gaps"),
    ("over_the_middle", "Goes over the middle", "Shies from contact", "Goes up for it"),
    ("patience", "Patience", "Hits it downhill", "Waits for the hole"),
    ("bounce", "Bounce", "Stays inside", "Bounces outside"),
    ("goes_for_sack", "Goes for sack", "Stays in lane", "Freelances"),
]
TRAITS = ["work_ethic", "professionalism", "coachability", "ego", "loyalty", "competitiveness", "resilience",
          "financial_ambition", "media"]
PREFERENCES = ["winning", "playing_time", "money", "warm_weather", "big_market", "near_home", "scheme_fit",
               "coach_stability", "contract_length", "europe"]
PERSONALITY_ARCHETYPES = ["Captain", "Professional", "Grinder", "Competitor", "Mentor", "Mercenary", "Diva",
                          "Hothead", "Free spirit", "Coaster", "Locker-room cancer"]

# group: roles, archetypes, ratings relevance (H/M), position default ages (peak, regression)
GROUPS = {
    "QB": (["QB"], ["Pocket passer", "Field general", "Gunslinger", "Scrambler", "Dual threat"],
           {"passing": "H", "mental": "H", "physical": "M"}, (28, 35)),
    "RB": (["HB", "Third-down back", "Goal-line back"], ["Power back", "Elusive back", "Receiving back", "Workhorse back", "Speed back"],
           {"carrying": "H", "physical": "H", "receiving": "M"}, (24, 28)),
    "FB": (["Fullback"], ["Lead blocker", "Receiving fullback", "Short-yardage runner"],
           {"blocking": "H", "carrying": "M", "physical": "M"}, (25, 30)),
    "WR": (["Boundary", "Slot", "Gadget"], ["Deep threat", "Possession receiver", "Route runner", "Big body", "YAC threat"],
           {"receiving": "H", "physical": "H", "carrying": "M"}, (26, 31)),
    "TE": (["Inline", "Flex"], ["Traditional TE", "Pass catcher", "Move TE"],
           {"receiving": "M", "blocking": "M", "physical": "M"}, (27, 31)),
    "OL": (["LT", "LG", "C", "RG", "RT"], ["Road grader", "Pass protector", "Zone mover", "Technician"],
           {"blocking": "H", "physical": "M"}, (27, 33)),
    "DL": (["NT", "DT", "DE"], ["Run stuffer", "Penetrator", "Power rusher"],
           {"run_defence": "H", "pass_rush": "H", "physical": "M"}, (26, 31)),
    "Edge": (["Edge", "OLB", "Rush specialist"], ["Speed rusher", "Power rusher", "Edge setter", "Outside linebacker"],
             {"pass_rush": "H", "physical": "H", "run_defence": "M"}, (26, 31)),
    "LB": (["MIKE", "WILL", "SAM", "Sub linebacker"], ["Run stopper", "Coverage backer", "Sideline chaser", "Blitzer", "Field general"],
           {"run_defence": "H", "mental": "H", "coverage": "M"}, (25, 30)),
    "CB": (["Outside", "Nickel"], ["Press man", "Zone corner", "Playmaker", "Speed corner"],
           {"coverage": "H", "physical": "H"}, (25, 30)),
    "S": (["Single high", "Two high", "Box", "Big nickel"], ["Centre fielder", "Box safety", "Big nickel", "Split safety", "Robber", "Playmaker"],
          {"coverage": "H", "run_defence": "M", "mental": "M"}, (26, 31)),
    "ST": (["K", "P", "LS"], ["Big leg", "Accurate"], {"kicking": "H"}, (28, 37)),
}
ROSTER_SHAPE = [("QB", 3), ("RB", 3), ("FB", 1), ("WR", 6), ("TE", 3), ("OL", 9), ("DL", 6), ("Edge", 4),
                ("LB", 5), ("CB", 6), ("S", 4), ("ST", 3)]
BODY = {"QB": (75, 222), "RB": (70, 213), "FB": (72, 245), "WR": (73, 200), "TE": (77, 250), "OL": (77, 312),
        "DL": (76, 300), "Edge": (76, 258), "LB": (74, 238), "CB": (71, 193), "S": (72, 205), "ST": (73, 205)}
PROSPECT_TYPES = {
    "Traits-based": ["Blue chip", "Raw athlete", "Workout warrior", "One-trick athlete", "Size prospect"],
    "Production-based": ["Overachiever", "Small-school gem", "System product", "College veteran"],
    "Polished": ["Pro-ready", "Technician", "Early peaker", "Film junkie"],
    "Project": ["Late bloomer", "Position convert", "Young for class", "Two-sport athlete", "International"],
}
DEV_ARCHETYPES = {  # physical / technical / mental growth split, physical decline speed
    "Prime athlete": (40, 30, 30, 1.0), "Ageless athlete": (34, 33, 33, 0.6), "Cerebral": (10, 40, 50, 1.0),
    "Technician": (10, 60, 30, 1.0), "Balanced": (33, 34, 33, 1.0), "Late strength": (35, 35, 30, 0.9),
    "Burner": (50, 25, 25, 1.6), "Physical only": (70, 20, 10, 1.2),
}
AREA_OF = {"physical": "physical", "mental": "mental"}  # every other group counts as technical

FIRST = ["James", "Marcus", "Tyler", "Darius", "Caleb", "Andre", "Jalen", "Connor", "Malik", "Ethan", "Isaiah",
         "Trevor", "Devin", "Logan", "Xavier", "Brandon", "Elijah", "Cole", "Jordan", "Micah", "Nolan", "Terrell",
         "Austin", "Quentin", "Grant", "Reggie", "Owen", "Cedric", "Shane", "Tobias", "Wesley", "Dante", "Hunter",
         "Kendall", "Luke", "Myles", "Brock", "Jamal", "Rhett", "Zeke", "Felix", "Mateo", "Henrik", "Lucas", "Oskar"]
LAST = ["Holloway", "Pruitt", "Okafor", "Brennan", "Castillo", "Whitfield", "Mbeki", "Larkin", "Delacroix",
        "Vance", "Ashby", "Okoro", "Thornton", "McAllister", "Ridley", "Sutherland", "Kowalski", "Fairbanks",
        "Ogunleye", "Hargrove", "Pemberton", "Carrington", "Dupree", "Langford", "Rasmussen", "Abernathy",
        "Kingsley", "Mercer", "Oyelaran", "Blackwood", "Easton", "Grayson", "Haldane", "Iverson", "Jessup",
        "Kimbrough", "Lindqvist", "Merriweather", "Nwosu", "Osterman", "Quarles", "Redding", "Strickland",
        "Tolliver", "Underwood", "Varga", "Wakefield", "Yarborough", "Zeller", "Achterberg"]
HOMETOWNS = ["Macon, GA", "Tyler, TX", "Mobile, AL", "Fresno, CA", "Akron, OH", "Shreveport, LA", "Tacoma, WA",
             "Erie, PA", "Pueblo, CO", "Gary, IN", "Lubbock, TX", "Savannah, GA", "Toledo, OH", "Boise, ID",
             "Flint, MI", "Columbia, SC", "Dayton, OH", "Waco, TX", "Hamilton, ON", "Lagos, Nigeria",
             "Sydney, Australia", "Düsseldorf, Germany", "Lyon, France", "Valencia, Spain", "Manchester, UK"]
COLLEGE_A = ["Halvern", "Brookmoor", "Cedar Valley", "Ashgrove", "Redmarsh", "Pinecrest", "Stonebridge", "Fairhaven",
             "Ironwood", "Westmere", "Kingsford", "Lakeshire", "Copperfield", "Marrow Bend", "Thornbury"]
COLLEGE_B = ["State", "University", "Tech", "College", "Polytechnic"]

STAFF_RATINGS = [
    ("scouting", "Scouting", ["sc_athleticism", "sc_technique", "sc_mental", "sc_potential", "sc_character"]),
    ("coaching", "Coaching", ["offence", "defence", "special_teams", "co_technical", "co_mental", "co_physical",
                              "game_preparation", "play_calling", "game_management", "influence"]),
    ("medical", "Medical", ["diagnosis", "treatment", "prevention", "conditioning"]),
    ("business", "Business", ["negotiation", "cap_management", "trades", "relationships", "organisation"]),
]
SC = ["sc_athleticism", "sc_technique", "sc_mental", "sc_potential", "sc_character"]
BUS = ["negotiation", "cap_management", "trades", "relationships", "organisation"]
STAFF_ROLES = {  # P9b draft: primary, secondary
    "Head coach": (["game_management", "influence", "game_preparation"], ["offence", "defence", "play_calling", "relationships"] + SC),
    "Offensive coordinator": (["offence", "play_calling", "game_preparation"], ["co_technical", "co_mental", "influence"] + SC),
    "Defensive coordinator": (["defence", "play_calling", "game_preparation"], ["co_technical", "co_mental", "influence"] + SC),
    "Special teams coordinator": (["special_teams", "play_calling", "game_preparation"], ["co_technical", "co_physical", "influence"] + SC),
    "General manager": (BUS + SC, []),
    "Director of player personnel": (SC, ["organisation"]),
    "College scout": (SC, ["organisation"]),
    "Pro scout": (SC, ["organisation"]),
}
TEAM_STAFF = ["Head coach", "Offensive coordinator", "Defensive coordinator", "Special teams coordinator",
              "General manager", "Director of player personnel", "College scout", "College scout", "Pro scout"]
SCOUT_BIASES = ["size", "speed", "production", "small schools", "avoids character risks", "favours a position"]

LETTERS = ["F", "D-", "D", "D+", "C-", "C", "C+", "B-", "B", "B+", "A-", "A", "A+"]


# ---------------------------------------------------------------- helpers
def clamp(v, lo, hi):
    return max(lo, min(hi, v))


def ri(v, lo=0, hi=99):
    return int(clamp(round(v), lo, hi))


def letter(v):
    # 0-99 onto F..A+ (F below 40, then ~5 points per step)
    if v < 40:
        return "F"
    return LETTERS[clamp(int((v - 40) / 5) + 1, 1, len(LETTERS) - 1)]


def haversine(a, b):
    la1, lo1, la2, lo2 = map(math.radians, (a[0], a[1], b[0], b[1]))
    h = math.sin((la2 - la1) / 2) ** 2 + math.cos(la1) * math.cos(la2) * math.sin((lo2 - lo1) / 2) ** 2
    return 6371 * 2 * math.asin(math.sqrt(h))


def tier_for(km):
    for t in TRAVEL_TIERS:
        if t["maxKm"] is None or km <= t["maxKm"]:
            return t["id"]
    return TRAVEL_TIERS[-1]["id"]


def meta(kind, seed, config, extra=None):
    m = {"schemaVersion": SCHEMA_VERSION, "kind": kind, "sample": True, "seed": seed, "config": config,
         "league": LEAGUE_NAME, "season": SEASON, "phase": "Preseason"}
    if extra:
        m.update(extra)
    return m


# ---------------------------------------------------------------- generator
class Gen:
    def __init__(self, seed, alignment):
        self.seed = seed
        self.rng = random.Random(seed)
        self.alignment = alignment
        self.next_player = 1
        self.next_staff = 1
        self.cities = {c[0]: c for c in CITIES}
        in_league = {t for _, _, divs in alignment for _, _, ts in divs for t in ts}
        self.team_ids = [t[0] for t in TEAMS if t[0] in in_league]
        self.division_of = {}
        self.conference_of = {}
        for cid, _, divs in alignment:
            for did, _, teams in divs:
                for t in teams:
                    self.division_of[t] = did
                    self.conference_of[t] = cid

    # ---- players
    def name(self):
        r = self.rng
        return f"{r.choice(FIRST)} {r.choice(LAST)}"

    def college(self):
        return f"{self.rng.choice(COLLEGE_A)} {self.rng.choice(COLLEGE_B)}"

    def player(self, group, team_id, status, age, talent):
        r = self.rng
        roles, archetypes, relevance, (peak, reg) = GROUPS[group]
        pid = f"P{self.next_player:05d}"
        self.next_player += 1
        ratings = {}
        for gkey, _, keys in RATING_GROUPS:
            rel = relevance.get(gkey, "L")
            for k in keys:
                base = {"H": talent, "M": talent - 14, "L": 30 + talent * 0.2}[rel]
                ratings[k] = ri(r.gauss(base, 7 if rel != "L" else 9))
        if group == "ST":
            kind = roles[self.next_player % 3]
            for k in ["kick_power", "kick_accuracy", "punt_power", "punt_accuracy", "long_snap"]:
                ratings[k] = ri(r.gauss(40, 8))
            focus = {"K": ["kick_power", "kick_accuracy"], "P": ["punt_power", "punt_accuracy"], "LS": ["long_snap"]}[kind]
            for k in focus:
                ratings[k] = ri(r.gauss(talent + 4, 6))
            roles = [kind]
        if group in ("WR", "CB", "RB"):
            ratings["returns"] = ri(r.gauss(talent - 10, 10))
        derived = {k: ri(sum(ratings[s] for s in src) / len(src)) for k, _, _, src in DERIVED}
        hidden = {k: ri(r.gauss(55, 18), 1, 99) for k in HIDDEN}
        hidden["potential"] = ri(talent + max(0, (25 - age)) * r.uniform(1.0, 3.5) + r.gauss(0, 4), 30, 99)
        tendencies = {k: ri(r.gauss(50, 18)) for k, *_ in TENDENCIES}
        proficiency = {}
        for i, role in enumerate(roles):
            proficiency[role] = 100 if i == 0 else ri(r.uniform(55, 95), 1, 100)
        core = self.core(group, ratings)
        role_overall = {role: ri(core * (0.75 + 0.25 * proficiency[role] / 100)) for role in roles}
        best = max(roles, key=lambda x: (role_overall[x], -roles.index(x)))
        h, w = BODY[group]
        body = {"heightIn": ri(r.gauss(h, 1.6), 64, 82), "weightLb": ri(r.gauss(w, w * 0.06), 160, 380),
                "armIn": round(r.gauss(32.5, 1.2), 1), "handIn": round(r.gauss(9.6, 0.4), 1)}
        dev_arch = r.choice(list(DEV_ARCHETYPES))
        shift = {"Ageless athlete": 2, "Burner": -2}.get(dev_arch, 0)
        ages = {
            "physical": {"peak": ri(peak - 2 + r.gauss(0, 1)), "end": ri(reg - 2 + shift + r.gauss(0, 1))},
            "technical": {"peak": ri(peak + 1 + r.gauss(0, 1)), "end": ri(reg + r.gauss(0, 1))},
            "mental": {"peak": ri(peak + 4 + r.gauss(0, 1)), "end": ri(reg + 3 + r.gauss(0, 1))},
        }
        for a in ages.values():
            a["end"] = max(a["end"], a["peak"] + 2)
        profile = r.choice(list(PROSPECT_TYPES))
        country = "USA"
        hometown = r.choice(HOMETOWNS[:19]) if r.random() > 0.04 else r.choice(HOMETOWNS[19:])
        if not hometown.endswith(tuple(["GA", "TX", "AL", "CA", "OH", "LA", "WA", "PA", "CO", "IN", "ID", "MI", "SC", "ON"])):
            country = hometown.split(", ")[1]
        elif hometown.endswith("ON"):
            country = "Canada"
        return {
            "id": pid, "name": self.name(), "teamId": team_id, "status": status, "group": group,
            "position": roles[0] if group != "ST" else roles[0], "age": age, "hometown": hometown,
            "country": country, "college": self.college(), "body": body, "ratings": ratings, "derived": derived,
            "hidden": hidden, "tendencies": tendencies, "proficiency": proficiency, "roleOverall": role_overall,
            "bestRole": best, "overall": role_overall[best], "archetype": r.choice(archetypes),
            "personality": {k: ri(r.gauss(11, 4), 1, 20) for k in TRAITS},
            "personalityArchetype": r.choice(PERSONALITY_ARCHETYPES[:6]) if r.random() < 0.85 else r.choice(PERSONALITY_ARCHETYPES[6:]),
            "preferences": [{"key": k, "direction": r.choice([1, -1]) if k in ("warm_weather", "big_market", "europe") else 1,
                             "importance": ri(r.gauss(10, 5), 1, 20)} for k in r.sample(PREFERENCES, 4)],
            "ages": ages, "developmentArchetype": dev_arch,
            "prospectType": {"profile": profile, "type": r.choice(PROSPECT_TYPES[profile])},
        }

    @staticmethod
    def core(group, ratings):
        _, _, relevance, _ = GROUPS[group]
        hs = [k for g, _, ks in RATING_GROUPS if relevance.get(g) == "H" for k in ks]
        ms = [k for g, _, ks in RATING_GROUPS if relevance.get(g) == "M" for k in ks]
        if not hs:  # e.g. TE: everything medium
            hs, ms = ms, []
        if group == "ST":
            hs = sorted(("kick_power", "kick_accuracy", "punt_power", "punt_accuracy", "long_snap"), key=lambda k: -ratings[k])[:2]
        h = sum(ratings[k] for k in hs) / len(hs)
        m = sum(ratings[k] for k in ms) / len(ms) if ms else h
        return 0.75 * h + 0.25 * (m + 10)

    def rosters(self):
        r = self.rng
        players = []
        strength = {}
        for t in self.team_ids:
            team_level = r.gauss(0, 3)
            strength[t] = team_level
            for group, n in ROSTER_SHAPE:
                for i in range(n):
                    talent = r.gauss(72 + team_level - i * 4, 6)
                    age = ri(r.triangular(22, 35, 25), 21, 38)
                    players.append(self.player(group, t, "roster", age, talent))
            for _ in range(16):
                group = r.choice([g for g, _ in ROSTER_SHAPE])
                players.append(self.player(group, t, "practice_squad", ri(r.uniform(22, 26)), r.gauss(56, 5)))
        return players

    def draft_class(self):
        r = self.rng
        out = []
        weights = [g for g, n in ROSTER_SHAPE for _ in range(n)]
        for i in range(len(self.team_ids) * 7):
            group = r.choice(weights)
            talent = r.gauss(64 - i * 0.05, 6)
            out.append(self.player(group, None, "draft_prospect", ri(r.gauss(22, 0.8), 20, 25), talent))
        return out

    # ---- staff
    def staff(self):
        r = self.rng
        out = []
        for t in self.team_ids:
            for role in TEAM_STAFF:
                prim, sec = STAFF_ROLES[role]
                ratings = {}
                for _, _, keys in STAFF_RATINGS:
                    for k in keys:
                        mean = 13 if k in prim else 10 if k in sec else 7
                        ratings[k] = ri(r.gauss(mean, 3), 1, 20)
                sid = f"S{self.next_staff:04d}"
                self.next_staff += 1
                fit = {}
                for rn, (p, s) in STAFF_ROLES.items():
                    pv = sum(ratings[k] for k in p) / len(p)
                    sv = sum(ratings[k] for k in s) / len(s) if s else pv
                    fit[rn] = round((2 * pv + sv) / 3, 1)
                sc_mean = sum(ratings[k] for k in SC) / len(SC)
                out.append({
                    "id": sid, "name": self.name(), "teamId": t, "role": role, "age": ri(r.gauss(48, 9), 28, 72),
                    "ratings": ratings, "roleFit": fit,
                    "personality": {k: ri(r.gauss(11, 4), 1, 20) for k in TRAITS},
                    "ages": {"peak": ri(r.gauss(52, 4)), "end": ri(r.gauss(64, 4))},
                    "scoutGrade": ["Poor", "Average", "Good", "Great", "Elite"][clamp(int((sc_mean - 4) / 3.2), 0, 4)],
                    "positionExpertise": r.sample(list(GROUPS), 2) if "scout" in role.lower() or "personnel" in role.lower() else [],
                    "bias": r.choice(SCOUT_BIASES) if "scout" in role.lower() or "personnel" in role.lower() else None,
                })
        return out

    # ---- schedule (sample: circle method, not the rotation formula)
    def schedule(self, strength):
        r = self.rng
        teams = list(self.team_ids)
        r.shuffle(teams)
        n = len(teams)
        rounds = []
        arr = teams[:]
        for _ in range(n - 1):
            rounds.append([(arr[i], arr[n - 1 - i]) for i in range(n // 2)])
            arr = [arr[0]] + [arr[-1]] + arr[1:-1]
        if n < 32:
            # Small leagues: double round robin (home and away), no byes.
            weeks = [list(rd) for rd in rounds] + [[(b, a) for a, b in rd] for rd in rounds]
            return self.games_from(weeks), {}, len(weeks)
        weeks = [list(rd) for rd in rounds[:17]]
        # Byes: remove one game per team (17 rounds - 1 = 16 games), at most 2 games per week, weeks 4-14.
        # Backtracking search over teams.
        bye_weeks = list(range(3, 14))  # weeks 4-14, at most 4 teams per week
        byes = {}
        used = {w: 0 for w in bye_weeks}

        def opponent(t, w):
            for a, b in weeks[w]:
                if a == t:
                    return b
                if b == t:
                    return a

        def solve():
            free = [t for t in teams if t not in byes]
            if not free:
                return True
            t = free[0]
            order = bye_weeks[:]
            r.shuffle(order)
            for w in order:
                u = opponent(t, w)
                if used[w] < 2 and u not in byes:
                    byes[t] = byes[u] = w
                    used[w] += 1
                    if solve():
                        return True
                    del byes[t], byes[u]
                    used[w] -= 1
            return False

        assert solve(), "bye assignment failed"
        for t, w in list(byes.items()):
            u = opponent(t, w)
            if u is not None:
                weeks[w] = [g for g in weeks[w] if t not in g]
        byes = {t: w + 1 for t, w in byes.items()}
        weeks = [[(a, b) if r.random() < 0.5 else (b, a) for a, b in rd] for rd in weeks]
        return self.games_from(weeks), byes, len(weeks)

    def games_from(self, weeks):
        """weeks: list of [(home, away)] per week."""
        games = []
        gid = 1
        for w, rd in enumerate(weeks):
            for home, away in rd:
                km = haversine(self.cities[home][3:5], self.cities[away][3:5])
                games.append({"id": f"G{gid:03d}", "week": w + 1, "home": home, "away": away, "neutral": False,
                              "travelKm": ri(km, 0, 20000), "travelTier": tier_for(km),
                              "transatlantic": (self.cities[home][2] in ("UK", "Germany", "France", "Spain")) !=
                                               (self.cities[away][2] in ("UK", "Germany", "France", "Spain"))})
                gid += 1
        return games

    def score(self, home, away, strength, neutral=False):
        r = self.rng
        diff = strength[home] - strength[away] + (0 if neutral else 2.5)
        hs = max(0, ri(r.gauss(22 + diff * 0.6, 9), 0, 70))
        as_ = max(0, ri(r.gauss(22 - diff * 0.6, 9), 0, 70))
        if hs == as_:
            hs += 3
        return hs, as_


def build(seed, fog_count, config="default-32"):
    alignment = CONFIGS[config]
    g = Gen(seed, alignment)
    r = g.rng
    players = g.rosters()
    draft = g.draft_class()
    staff = g.staff()
    team_strength = {}
    for t in g.team_ids:
        top = sorted((p["overall"] for p in players if p["teamId"] == t and p["status"] == "roster"), reverse=True)[:22]
        team_strength[t] = sum(top) / len(top)
    fog_teams = g.team_ids[:fog_count]

    # ---------------- league.json
    teams = []
    for (tid, city, name, c1, c2, founded, ident, rival, stadium, naming, roof) in TEAMS:
        if tid not in g.team_ids:
            continue
        if rival not in g.team_ids:  # small leagues: the rival is the division mate
            rival = next(x for x in g.team_ids if g.division_of[x] == g.division_of[tid] and x != tid)
        teams.append({
            "id": tid, "city": city, "name": name,
            "fullName": name if name.startswith("Carolina") else "DC " + name if tid == "DC" else f"{city} {name}",
            "abbrev": tid, "colours": {"primary": c1, "secondary": c2}, "cityId": tid,
            "conferenceId": g.conference_of[tid], "divisionId": g.division_of[tid], "founded": founded,
            "identity": ident, "rivalId": rival,
            "stadium": {"name": stadium, "naming": naming, "roof": roof,
                        "surface": "turf" if roof in ("dome", "retractable") else r.choice(["grass", "grass", "hybrid", "turf"]),
                        "capacity": ri(r.gauss(68000, 4000), 55000, 82000)}})
    league = {
        "meta": meta("league", seed, config),
        "conferences": [{"id": cid, "name": cn, "divisions": [{"id": did, "name": dn, "teams": ts} for did, dn, ts in divs]}
                        for cid, cn, divs in alignment],
        "teams": teams,
        "cities": [{"id": c[0], "name": c[1], "country": c[2], "lat": c[3], "lon": c[4], "utcOffset": c[5],
                    "altitudeM": c[6], "climate": c[7], "market": c[8], "tax": c[9]} for c in CITIES if c[0] in g.team_ids],
        "travelTiers": TRAVEL_TIERS,
    }

    # ---------------- schedule.json + season.json
    games, byes, weeks = g.schedule(team_strength)
    schedule = {"meta": meta("schedule", seed, config, {"note": "Sample schedule (circle method), not the rotation formula"}),
                "weeks": weeks, "games": games, "byes": dict(sorted(byes.items()))}
    results = []
    rec = {t: {"w": 0, "l": 0, "t": 0, "pf": 0, "pa": 0, "divW": 0, "divL": 0} for t in g.team_ids}
    for gm in games:
        hs, as_ = g.score(gm["home"], gm["away"], team_strength)
        results.append({"gameId": gm["id"], "homeScore": hs, "awayScore": as_})
        h, a = rec[gm["home"]], rec[gm["away"]]
        h["pf"] += hs; h["pa"] += as_; a["pf"] += as_; a["pa"] += hs
        win, lose = (h, a) if hs > as_ else (a, h)
        win["w"] += 1; lose["l"] += 1
        if g.division_of[gm["home"]] == g.division_of[gm["away"]]:
            win["divW"] += 1; lose["divL"] += 1

    def key(t):
        x = rec[t]
        return (-(x["w"] + 0.5 * x["t"]), -(x["divW"]), -(x["pf"] - x["pa"]), t)

    standings = []
    seeds = {}
    for cid, _, divs in alignment:
        winners = []
        for did, _, ts in divs:
            order = sorted(ts, key=key)
            for i, t in enumerate(order):
                standings.append({"teamId": t, **{k: rec[t][k] for k in ("w", "l", "t", "pf", "pa")},
                                  "divRecord": f'{rec[t]["divW"]}-{rec[t]["divL"]}', "divRank": i + 1})
            winners.append(order[0])
        winners.sort(key=key)
        rest = sorted([t for did, _, ts in divs for t in ts if t not in winners], key=key)
        wild = 2 if len(divs) >= 4 else 0  # 12-team format; small leagues: division winners only
        conf = winners + rest[:wild]
        for i, t in enumerate(conf):
            prev = conf[i - 1] if i else None
            if i < len(winners):
                why = "Division winner"
            else:
                why = "Wild card"
            if prev and rec[prev]["w"] == rec[t]["w"]:
                why += " · tied record, lost tiebreak on " + ("division record" if rec[prev]["divW"] != rec[t]["divW"] else "point differential (sample rule)")
            seeds[t] = {"conference": cid, "seed": i + 1, "reason": why}
    for s in standings:
        if s["teamId"] in seeds:
            s["seed"] = seeds[s["teamId"]]["seed"]
            s["seedReason"] = seeds[s["teamId"]]["reason"]

    def play(home, away, neutral=False):
        hs, as_ = g.score(home, away, team_strength, neutral)
        return {"home": home, "away": away, "homeScore": hs, "awayScore": as_, "neutral": neutral,
                "winner": home if hs > as_ else away}

    bracket = []
    finalists = []
    for cid, _, _ in alignment:
        by_seed = {v["seed"]: t for t, v in seeds.items() if v["conference"] == cid}
        if len(by_seed) == 2:
            cc = play(by_seed[1], by_seed[2])
            bracket.append({"round": "Conference championship", "conference": cid, "games": [cc]})
            finalists.append(cc["winner"])
            continue
        wc = [play(by_seed[3], by_seed[6]), play(by_seed[4], by_seed[5])]
        alive = sorted([by_seed[1], by_seed[2]] + [x["winner"] for x in wc], key=lambda t: seeds[t]["seed"])
        div = [play(alive[0], alive[3]), play(alive[1], alive[2])]
        a2 = sorted([x["winner"] for x in div], key=lambda t: seeds[t]["seed"])
        cc = play(a2[0], a2[1])
        bracket += [{"round": "Wild card", "conference": cid, "games": wc},
                    {"round": "Divisional", "conference": cid, "games": div},
                    {"round": "Conference championship", "conference": cid, "games": [cc]}]
        finalists.append(cc["winner"])
    final = play(finalists[0], finalists[1], neutral=True)
    final["site"] = "Neutral site"
    bracket.append({"round": "World Championship", "conference": None, "games": [final]})
    season = {"meta": meta("season", seed, config, {"note": "Placeholder results driven by team strength"}),
              "results": results, "standings": standings, "teamStrength": {t: round(v, 1) for t, v in team_strength.items()},
              "playoffs": {"rounds": bracket, "champion": final["winner"]}}

    # ---------------- players.json
    all_players = players + draft
    players_doc = {
        "meta": meta("players", seed, config),
        "ratingDefs": [{"key": k, "label": k.replace("_", " ").capitalize(), "group": gk, "groupLabel": gl, "scale": [0, 99]}
                       for gk, gl, ks in RATING_GROUPS for k in ks]
                      + [{"key": k, "label": lbl, "group": gk, "derived": True, "from": src, "scale": [0, 99]} for k, lbl, gk, src in DERIVED],
        "hiddenDefs": [{"key": k, "label": k.replace("_", " ").capitalize(), "scale": [1, 99]} for k in HIDDEN],
        "tendencyDefs": [{"key": k, "label": lbl, "low": lo, "high": hi} for k, lbl, lo, hi in TENDENCIES],
        "traitDefs": [{"key": k, "label": k.replace("_", " ").capitalize(), "scale": [1, 20]} for k in TRAITS],
        "groups": {gk: {"roles": v[0], "archetypes": v[1], "defaultAges": {"peak": v[3][0], "regression": v[3][1]}} for gk, v in GROUPS.items()},
        "players": all_players,
    }

    # ---------------- staff assignments
    assignments = []
    by_id = {p["id"]: p for p in all_players}
    for s in staff:
        if s["role"] == "College scout":
            for p in r.sample(draft, 12):
                weeks_spent = ri(r.uniform(1, 8), 1, 20)
                assignments.append({"scoutId": s["id"], "teamId": s["teamId"], "playerId": p["id"], "weeks": weeks_spent})
        elif s["role"] == "Pro scout":
            pros = [p for p in players if p["teamId"] != s["teamId"]]
            for p in r.sample(pros, 8):
                assignments.append({"scoutId": s["id"], "teamId": s["teamId"], "playerId": p["id"], "weeks": ri(r.uniform(1, 5), 1, 20)})
    staff_by_id = {s["id"]: s for s in staff}

    # ---------------- knowledge/<team>.json
    knowledge = {}
    min_width = lambda age: 24 if age <= 23 else 14 if age <= 25 else 6
    for t in g.team_ids:
        full = t in fog_teams
        team_scouts = [s for s in staff if s["teamId"] == t and s["role"] in ("College scout", "Pro scout", "Director of player personnel")]
        dpp = next(s for s in team_scouts if s["role"] == "Director of player personnel")
        effort = {}
        for a in assignments:
            if a["teamId"] == t:
                effort.setdefault(a["playerId"], []).append(a)
        if full:
            known = [p for p in draft] + [p for p in players if p["teamId"] == t] + r.sample([p for p in players if p["teamId"] != t], 60)
        else:
            known = list(draft)
        entries = []
        for p in known:
            own = p["teamId"] == t
            assigned = effort.get(p["id"], [])
            scout = staff_by_id[assigned[0]["scoutId"]] if assigned else dpp
            if own:
                pct = ri(r.uniform(65, 100), 0, 100)
            else:
                base = r.uniform(0, 40) if p["status"] == "draft_prospect" else r.uniform(0, 30)
                pct = ri(base + sum(a["weeks"] for a in assigned) * 7, 0, 100)
            q = sum(scout["ratings"][k] for k in SC) / len(SC)
            sd = (1 - pct / 100) * 14 * (1.6 - q / 20) + 1.5
            bias = r.gauss(0, 2) + (3 if scout["bias"] in ("size", "speed") and p["body"]["weightLb"] > 250 else 0)
            est_overall = p["overall"] + r.gauss(0, sd) + bias
            e = {"playerId": p["id"], "pctScouted": pct, "source": "practice" if own else "scouting", "scoutId": scout["id"]}
            # verdict
            if pct >= 25:
                if p["status"] == "draft_prospect":
                    rnd = clamp(int((80 - est_overall) / 4) + 1, 1, 8)
                    tiers = [("Day 1" if rnd <= 1 else "Day 2" if rnd <= 3 else "Day 3" if rnd <= 7 else "Priority free agent"),
                             (f"Rounds {max(1, rnd - 1)}–{min(7, rnd)}" if rnd <= 7 else "Priority free agent"),
                             (f"{'Early' if (est_overall % 4) > 2 else 'Late'} round {rnd}" if rnd <= 7 else "Priority free agent")]
                else:
                    lvl = "All-Pro" if est_overall >= 88 else "Pro Bowl" if est_overall >= 82 else "Starter" if est_overall >= 72 else "Backup" if est_overall >= 62 else "Camp body"
                    tiers = [lvl, ("High-end " if est_overall % 10 > 5 else "Low-end ") + lvl.lower(), f"{lvl} ({ri(est_overall)} est.)"]
                step = 0 if pct < 50 else 1 if pct < 75 else 2
                e["verdict"] = tiers[step]
                hist = []
                for i, cut in enumerate((25, 50, 75)):
                    if pct >= cut:
                        hist.append({"atPct": cut, "verdict": tiers[i]})
                e["verdictHistory"] = hist
                e["archetypeGuess"] = p["archetype"] if r.random() < 0.5 + pct / 200 else r.choice(GROUPS[p["group"]][1])
                areas = {}
                for area, groups_ in (("athleticism", ["physical"]), ("technical", [gk for gk, *_ in RATING_GROUPS if gk not in ("physical", "mental")]), ("mental", ["mental"])):
                    rel = [k for gk, _, ks in RATING_GROUPS if gk in groups_ for k in ks if GROUPS[p["group"]][2].get(gk) or gk in ("physical", "mental")]
                    if not rel:
                        continue
                    v = sum(p["ratings"][k] for k in rel) / len(rel) + r.gauss(0, sd)
                    areas[area] = letter(v)
                e["areaGrades"] = areas
            else:
                e["verdict"] = None
                e["verdictHistory"] = []
                e["archetypeGuess"] = None
                e["areaGrades"] = {}
            lo = est_overall - max(2, sd * 1.5)
            hi = est_overall + max(2, sd * 1.5)
            e["overallBand"] = [ri(lo), ri(hi)] if pct > 0 else None
            if pct == 0:
                e["potentialBand"] = [1, 99]
            else:
                pc = p["hidden"]["potential"] + r.gauss(0, sd * 1.2)
                w = max(min_width(p["age"]), sd * 3)
                lo_p = clamp(pc - w / 2, 1, 99 - w)  # slide the band inside 1-99 instead of squeezing it
                e["potentialBand"] = [ri(lo_p, 1, 99), ri(lo_p + w, 1, 99)]
            if full:
                reveal = clamp(pct / 100 * 1.3, 0, 1)
                if p["status"] == "draft_prospect":
                    letters = {}
                    for k, v in p["ratings"].items():
                        if r.random() < reveal:
                            est = v + r.gauss(0, sd)
                            conf = round(clamp(pct / 100 * 0.7 + q / 20 * 0.3 + r.gauss(0, 0.08), 0.05, 1), 2)
                            letters[k] = {"grade": letter(est), "confidence": conf}
                    e["letters"] = letters
                else:
                    bands = {}
                    for k, v in p["ratings"].items():
                        if own and pct > 90 or r.random() < reveal:
                            est = v + r.gauss(0, sd * 0.6)
                            w = max(1, sd * 1.4)
                            bands[k] = [ri(est - w), ri(est + w)]
                    e["bands"] = bands
                notes = []
                checks = [("injury_proneness", 72, "Injury prone", "medical"), ("learning", 30, "Slow learner", "scout"),
                          ("learning", 78, "Picks things up fast", "scout"), ("composure", 78, "Ice in his veins", "scout"),
                          ("penalty_proneness", 74, "Flag magnet", "scout"), ("consistency", 28, "Up and down week to week", "scout")]
                for hk, thr, text, src in checks:
                    hit = p["hidden"][hk] >= thr if thr > 50 else p["hidden"][hk] <= thr
                    if (hit and r.random() < pct / 100) or (not hit and r.random() < 0.02):
                        notes.append({"text": text, "source": src, "staffId": scout["id"], "correct": None})
                for tk, lbl, lo_, hi_ in TENDENCIES:
                    v = p["tendencies"][tk]
                    if (v >= 80 or v <= 20) and r.random() < pct / 120:
                        notes.append({"text": f"{lbl}: {hi_.lower() if v >= 80 else lo_.lower()}", "source": "scout", "staffId": scout["id"], "correct": None})
                e["notes"] = notes
                if pct >= 50:
                    e["personalityGuess"] = p["personalityArchetype"] if r.random() < pct / 110 else r.choice(PERSONALITY_ARCHETYPES)
                if p["status"] != "draft_prospect":
                    e["trend"] = r.choice(["Rising fast", "Rising", "Steady", "Steady", "Stalled", "Declining"]) if p["age"] < 30 else r.choice(["Steady", "Declining", "Declining"])
            entries.append(e)
        knowledge[t] = {"meta": meta("knowledge", seed, config, {"teamId": t, "detail": "full" if full else "summary"}),
                        "teamId": t, "detail": "full" if full else "summary", "players": entries}

    # ---------------- boards.json
    consensus = sorted(draft, key=lambda p: -(p["overall"] * 0.6 + p["hidden"]["potential"] * 0.4 + r.gauss(0, 4)))
    boards = {"meta": meta("boards", seed, config),
              "consensus": [{"rank": i + 1, "playerId": p["id"]} for i, p in enumerate(consensus)],
              "directors": {}}
    for t in fog_teams:
        est = {e["playerId"]: e for e in knowledge[t]["players"]}

        def dkey(p):
            e = est[p["id"]]
            ob = e["overallBand"] or [40, 60]
            pb = e["potentialBand"]
            return -((ob[0] + ob[1]) / 2 * 0.6 + (pb[0] + pb[1]) / 2 * 0.4)
        order = sorted(draft, key=dkey)
        boards["directors"][t] = [{"rank": i + 1, "playerId": p["id"]} for i, p in enumerate(order)]

    # ---------------- development.json (10-season soak of the draft class)
    tracked = []
    seasons = list(range(SEASON, SEASON + 10))
    for p in draft:
        da = DEV_ARCHETYPES[p["developmentArchetype"]]
        areas = {}
        for area in ("physical", "technical", "mental"):
            if area == "technical":
                ks = [k for gk, _, ks_ in RATING_GROUPS if gk not in ("physical", "mental") and GROUPS[p["group"]][2].get(gk) for k in ks_]
            else:
                ks = [k for gk, _, ks_ in RATING_GROUPS if gk == area for k in ks_]
            areas[area] = sum(p["ratings"][k] for k in ks) / max(1, len(ks))
        pot = p["hidden"]["potential"]
        years = []
        work = p["personality"]["work_ethic"] / 20
        for i, s in enumerate(seasons):
            age = p["age"] + i
            snaps = ri(clamp((sum(areas.values()) / 3 - 55) * 30 + r.gauss(0, 150), 0, 1100), 0, 1100)
            if i:
                for j, area in enumerate(("physical", "technical", "mental")):
                    ag = p["ages"][area]
                    split = da[j] / 100
                    v = areas[area]
                    growth = 0
                    if age <= ag["peak"]:
                        growth = max(0, pot - v) * 0.25 * split * 3 * (0.6 + 0.6 * work)
                    growth += snaps / 1100 * 1.2
                    decline = 0.2
                    if age > ag["end"]:
                        decline += (age - ag["end"]) * (1.2 if area == "physical" else 0.6) * (da[3] if area == "physical" else 1)
                    areas[area] = clamp(v + growth - decline + r.gauss(0, 0.8), 20, 99)
            core = 0.35 * areas["physical"] + 0.45 * areas["technical"] + 0.20 * areas["mental"]
            years.append({"season": s, "age": age, "overall": round(core, 1), "physical": round(areas["physical"], 1),
                          "technical": round(areas["technical"], 1), "mental": round(areas["mental"], 1), "snaps": snaps})
        tracked.append({"playerId": p["id"], "name": p["name"], "group": p["group"], "developmentArchetype": p["developmentArchetype"],
                        "guardrail": False, "years": years})
    # the early-decline guardrail player: 99 acceleration rookie
    acc = 99.0
    gyears = []
    for i, s in enumerate(seasons):
        age = 21 + i
        if i:
            acc -= 0.35 if age <= 29 else 1.8
        gyears.append({"season": s, "age": age, "overall": round(70 + min(i, 5) * 3 - max(0, age - 30) * 2, 1),
                       "physical": round(acc - 4, 1), "technical": round(62 + i * 2.5, 1), "mental": round(58 + i * 2.8, 1),
                       "snaps": 900, "acceleration": round(acc, 1)})
    tracked.append({"playerId": "GUARDRAIL", "name": "Guardrail test (99 acceleration rookie)", "group": "WR",
                    "developmentArchetype": "Prime athlete", "guardrail": True, "years": gyears})
    acc26 = next(y["acceleration"] for y in gyears if y["age"] == 26)
    last = [t["years"][-1]["overall"] - t["years"][0]["overall"] for t in tracked if not t["guardrail"]]
    sanity = [
        {"check": "Guardrail: 99-acceleration rookie at age 26", "value": acc26, "min": 97, "max": 99, "pass": 97 <= acc26 <= 99},
        {"check": "Median overall change over 10 seasons (draft class)", "value": round(sorted(last)[len(last) // 2], 1), "min": -5, "max": 15,
         "pass": -5 <= sorted(last)[len(last) // 2] <= 15},
        {"check": "Share of class above 80 overall in season 5", "value": round(sum(1 for t in tracked if t["years"][4]["overall"] > 80) / len(tracked), 3),
         "min": 0.02, "max": 0.2, "pass": None},
    ]
    sanity[2]["pass"] = sanity[2]["min"] <= sanity[2]["value"] <= sanity[2]["max"]
    development = {"meta": meta("development", seed, config, {"note": "Sample curves, not the development model"}),
                   "seasons": seasons, "tracked": tracked, "sanity": sanity}

    # ---------------- staff.json
    staff_doc = {"meta": meta("staff", seed, config),
                 "ratingDefs": [{"key": k, "label": k.replace("sc_", "").replace("co_", "").replace("_", " ").capitalize(), "group": gk, "groupLabel": gl, "scale": [1, 20]}
                                for gk, gl, ks in STAFF_RATINGS for k in ks],
                 "roles": {k: {"primary": p, "secondary": s} for k, (p, s) in STAFF_ROLES.items()},
                 "staff": staff, "assignments": assignments}

    files = {"league.json": league, "schedule.json": schedule, "season.json": season, "players.json": players_doc,
             "boards.json": boards, "development.json": development, "staff.json": staff_doc}
    for t, k in knowledge.items():
        files[f"knowledge/{t}.json"] = k
    return files


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--out", required=True)
    ap.add_argument("--seed", type=int, default=2027)
    ap.add_argument("--fog-teams", type=int, default=FOG_TEAMS_DEFAULT)
    ap.add_argument("--config", choices=sorted(CONFIGS), default="default-32")
    a = ap.parse_args()
    files = build(a.seed, a.fog_teams, a.config)
    total = 0
    for name, doc in files.items():
        path = os.path.join(a.out, name)
        os.makedirs(os.path.dirname(path), exist_ok=True)
        text = json.dumps(doc, ensure_ascii=False, separators=(",", ":"))
        with open(path, "w", encoding="utf-8", newline="\n") as f:
            f.write(text)
        total += len(text.encode("utf-8"))
    print(f"wrote {len(files)} files, {total / 1e6:.1f} MB to {a.out}")


if __name__ == "__main__":
    main()
