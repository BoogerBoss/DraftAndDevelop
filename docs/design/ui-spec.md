# The management UI: the spec (draft, 2026-12-03)

What Unreal builds (docs/design/unreal-ui-plan.md), written down from the UI prototype (`tools/proto`, branch proto/ui,
commit 4587dc2 plus the banner change). The prototype stays the reference: where this file and the prototype differ,
the prototype's shot wins until Rob says otherwise. This part covers the look, the shell, Home's This week and the
six section overviews; the other screens are added as they're ported.

Data: every number named here comes from a management view (step 2 of the plan), never worked out in the screen.
"Sample" marks content the prototype makes up for now; Unreal shows it as sample too until management has it.

## 1. The look

**Colours** (sRGB; one meaning each, Rob 2026-12-02):

| Token | Hex | Use |
|---|---|---|
| ground | #0D0F15 | behind everything |
| tile | #161922 | panels, the top bar, the ticker |
| raised | #1E222D | hover, quiet chips |
| edge | #2D3241 | panel borders, dividers |
| text | #E8EBF2 | body text |
| muted | #8F94A8 | labels, secondary text |
| accent | #4278F5 | cobalt: selection, links, the primary button, the active tab. Never a rating or status |
| accentSoft | #99BAFF | small caps titles, accent text |
| accentDeep | #1F3675 | active tab fill, today's box |
| good / warn / bad | #45B870 / #EDC438 / #E05454 | the stoplight: good / average / bad, everywhere (ratings, health, contracts, status) |
| elite | the diamond | 85+: a pill shaded #F2FCFF (top) to #9EDBFA (bottom), a 1.5 px #73E0FF edge, dark text #14181F |

Rating pills: below 60 bad, 60-69 warn (dark text on the yellow), 70-84 good, 85+ the diamond. Position chips are
neutral slates (offence #33425C, defence #54424A, kicking #42454D), never red or green. Team colours appear only as
washes (the matchup panel, badges).

**Type:** the prototype uses Segoe UI (regular, semibold, bold), which a game can't ship. Unreal starts on the engine's
Roboto (regular, medium, bold); a final face (e.g. Inter, open licence) is a download for Rob to approve. Sizes as the
prototype: body 17, small 13, small caps 11-13 (tracked, upper case), panel numbers 22-28, the matchup's team codes 44.
Icons: Font Awesome 6 Free Solid (open licence), the same glyphs as the prototype.

**Panels (tiles):** fill tile, 1 px edge border, 6 px rounding, a bevel (a 1 px white line at 10% under the top edge, a
1 px black line at 60% over the bottom). Title: icon in accent + small caps in accentSoft, 14 px in from the top left.
A panel that opens a screen highlights its border in accent on hover/focus and shows a foot link ("Depth chart >")
bottom left; selecting the panel anywhere opens the same screen.

**Spacing:** 24 px page margins, 12 px between panels, 14 px inside a panel.

## 2. The shell (on every screen)

**Top bar** (64 px, tile, a 2 px edge line under it), left to right:
- **Back / Forward** arrows (34 px each): the trail of screens and pages visited (up to 200); greyed when there's none.
- **Club**: the badge (40 px rounded square in the team's primary colour, its code in bold white), the club name
  (semibold 17), "4-4 · 1st in the Capital" (muted 13).
- **Sections**: Home · Team · Staff · Scouting · Transactions · League · Business, each an icon and its name
  (semibold 15); the current one in text colour with a 3 px accent underline; each opens its overview.
- Right: the date and part of the season ("Mon Nov 1 2027 · Regular"), "Next: Sun Nov 7: game day vs Chicago Blizzard ·
  6 days" (warn when it's a major event; selecting it lists what will be simmed) · Save / Load · the to-do bell with its
  count (a bad-red dot) · **Continue** (156 x 40, accentDeep fill, accent edge).

**Tabs** under the bar: the section's tabs as pills (semibold 16; the active one accentDeep fill with an accent edge).
A tab over two built screens shows them as small outlined tabs beside it after a divider. An unbuilt tab says so.
When a page is open over the screen (a player, a box score) the trail shows "> Player name" after the tabs.

| Section | Tabs (the first is the overview) |
|---|---|
| Home | This week · Game plan (Game plan, Reports) · Practice · Calendar · Recap |
| Team | Overview · Roster (Roster, Injuries) · Depth chart · Scheme and development · Locker room |
| Staff | Overview · Staff chart · People (the staff log) · Hiring |
| Scouting | Overview · Draft (Draft room, Draft results) · Pro · Shortlists |
| Transactions | Overview · Trades · Free agents and waivers (Free agency) · Cap and contracts (Expiring contracts, Negotiation) · Log |
| League | Overview · Standings · Schedule and scores · Stats (Stats, Advanced) · News · History |
| Business | Overview · Owner · Finances · Fans and facilities |

**Ticker** (30 px, bottom): the staff's latest moves scrolling ("Oct 31 elevate Slot Keith Hatherby"), a STAFF chip.

**Continue, a day at a time:** Continue switches to Home's This week and steps one day per 0.3 s (a long way, e.g. the
offseason, takes about 4 s in all) until the next stop; the button becomes **Stop** meanwhile. Saturday, game day and
Monday's recap stop on Home's This week; the big events open their own screens (trade deadline: Trades; free
agency: Free agency; cut-down: Roster; the draft: Draft room; expiring contracts: Expiring contracts; playoffs and
season's end: Standings). No stop banner on Home or the overviews; the other screens keep it.

**Controller** (Common UI; a proposal for Rob to try): LB / RB the section's tabs; LT / RT the sections; D-pad / left stick move focus between
panels, then rows inside one; A select; B back (closes the top page, else the trail's Back); Y the to-do list; Menu
Continue (Stop while stepping); View the save / load menu. The action bar (bottom right, above the ticker) shows the
screen's prompts for the device in use.

## 3. Home · This week

Rows (heights share what's left after the tabs: 36% / 21% / the rest):

**Row 1**
- **The game** (half width): the matchup on a gradient from your colour to theirs: "WEEK 9 · Sun Nov 7 · HOME", your
  code and theirs (bold 44), names and records ("4-4 · 1st in division"), the countdown (days to kickoff, or TODAY /
  GAME DAY), "last week: L 7-28 at BOS". Buttons: **Go to game day** (filled accent: sims to the game's day; practice
  runs as planned, the staff handle what comes up) and **Sim the game** (outlined: sims past it). On the day: one
  button, **Play the game** (the 3D match). No game: "No game on the schedule."
- **This week** (quarter): a checklist, each row a status dot (good tick / warn mark), the item and its state, each
  opening its screen: Game plan ("draft in: approve", sample) · Depth chart ("1 starter out, backups in" / "set") ·
  Practice ("Wed-Fri planned", sample) · Injury report ("4 out · due Friday" / "all clear") · Opponent report ("in from
  your director").
- **Needs you** (quarter): a row per other section (icon, name, a chip: "N DECISIONS" warn, "N FYI" quiet, "CLEAR"
  good); each opens that section's overview.

**Row 2 · Practice** (full width): "Set by your coordinators", then seven day boxes from today (today filled
accentDeep): the date, the weekday, a chip with the day's type by days to the game (6 Recovery, 5 Off, 4 Full pads, 3
Full, 2 and 1 Walk-through, 0 the game "vs CHI"; after the game next week's rhythm), the focus line (sample), "Trade
deadline" on its day. Foot: "Practice plan >".

**Row 3**
- **Depth chart: Sunday's starters** (42%): two columns (offence, defence and kicking): group chip, rating pill, the
  name (opens the player), and "for <name>" (a bad-tinted chip) when a backup starts for a hurt starter. Foot: "Depth
  chart >".
- **Injury report**: rating, name, role, and out (bad) / questionable or playing through it (warn); "Nobody hurt." in
  good when clear. Foot: "Injury report >".
- **Add players or staff**: rows that open their screens: Trades ("deadline Oct 26" / "N offers" / "deadline passed") ·
  Free agents ("133 · best OL 74") · Waiver wire ("N on waivers") · Hire coaches and staff ("no openings", sample) ·
  Scout the draft ("your board", sample). Foot: "Transactions >".

## 4. The section overviews

Each: a **numbers panel** (58% width: the section's name in bold 24, a one-line description, five numbers each with a
small-caps label and a note) and **To do here** (a count, then each item with a DECISION (warn) or FYI chip), then the
section's panels. Every panel opens its screen.

**Team:** numbers Roster (53, "of 53 · PS 14") · Average overall (a rating colour) · Injured · Unsettled ("15 happy") ·
Young core (25 or under, rated 70+). Panels: Depth chart: your starters · Roster by position (group chip, average pill,
count) · Injury report (with the type and weeks) · Locker room (a happy / settled / unsettled bar, the most unsettled) ·
Development (young players with the most room: now, arrow, potential, age) · Scheme (offence, defence, kicking with
fit pills; a self-scout line, sample).

**Staff:** Staff chart: key people · Who handles what · Hiring (sample) · What your staff decided (the staff log).

**Scouting:** Draft: your board · Your picks · Assignments (sample) · Pro: upcoming free agents.

**Transactions** (trades and free agents first): numbers Trade offers · Trade deadline · Free agents ("0 on waivers") ·
Cap room · Deals ending. Panels: **Trades** (offers waiting; On your block: your costliest players 30 or older; the
finder's ideas: a second good player where you have depth) · **Free agents and waivers** (for your three weakest spots:
the best free agent, "an upgrade on your 71" / "no upgrade", his ask; then the best still unsigned) · a **Cap and
contracts** strip (% used bar, room, deals ending, next year's room).

**League:** Playoff picture · Power rankings · Stats: best offences · News · Rumours.

**Business** (all sample until management's business screens are wired): Owner: this season's goals · Finances ·
Sponsor · Fans · Facilities.

## 5. Not in this part yet
The built screens (Roster, Depth chart, Game plan, Trades, Free agency, Standings, Stats, the player page, ...) are
specified as each is ported; the prototype is their reference meanwhile.
