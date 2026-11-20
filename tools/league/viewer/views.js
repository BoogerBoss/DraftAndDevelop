// Report viewer: the nine views (V5). Each answers one review question. Loaded after viewer.js and
// replaces its placeholders. Truth (players.json, staff.json) and fog (knowledge/<team>.json) are
// shown side by side here only — this is a developer review tool, not the game UI.
"use strict";

(() => {
  const { h } = UI;
  const PAL = [1, 2, 3, 4, 5, 6, 7, 8].map((i) => `var(--c${i})`);
  const GROUP_ORDER = ["QB", "RB", "FB", "WR", "TE", "OL", "DL", "Edge", "LB", "CB", "S", "ST"];
  // Letter scale used to compare a scout's letter with the true value. Read from the export
  // (players.json -> letterScale: a value at or above "min" gets the grade); the constant is only a
  // fallback for older sample files.
  const DEFAULT_SCALE = [["F", 0], ["D-", 40], ["D", 45], ["D+", 50], ["C-", 55], ["C", 60], ["C+", 65], ["B-", 70], ["B", 75], ["B+", 80], ["A-", 85], ["A", 90], ["A+", 95]];
  // Preferences are exported compactly (key -> importance x direction); labels come from players.json preferenceDefs.
const prefRows = (prefs, who) => {
  const defs = (DATA.players && DATA.players.preferenceDefs && DATA.players.preferenceDefs[who]) || [];
  const byKey = new Map(defs.map((d) => [d.key, d]));
  return Object.entries(prefs || {}).map(([k, v]) => {
    const d = byKey.get(k) || { label: k, dirLabels: {} };
    const dir = v < 0 ? "-1" : "1";
    const lab = d.twoWay && d.dirLabels[dir] ? `${d.label}: ${d.dirLabels[dir]}` : d.label;
    return { key: k, label: lab, importance: Math.abs(v) };
  });
};
const scale = () => (DATA.players && DATA.players.letterScale ? DATA.players.letterScale.map((x) => [x.grade, x.min]) : DEFAULT_SCALE);
  const letterPos = (grade) => scale().findIndex(([g]) => g === grade);
  const letterIndex = (v) => { let i = 0; scale().forEach(([, min], k) => { if (v >= min) i = k; }); return i; };
  const letterName = (v) => scale()[letterIndex(v)][0];

  const players = () => (DATA.players ? DATA.players.players : []);
  const teamIds = () => DATA.league.teams.map((t) => t.id);
  const label = (k) => k.replace(/_/g, " ");
  const pct = (x) => (x * 100).toFixed(0) + "%";
  const median = (a) => { const s = a.slice().sort((x, y) => x - y); return s.length ? (s.length % 2 ? s[(s.length - 1) / 2] : (s[s.length / 2 - 1] + s[s.length / 2]) / 2) : null; };
  const quantile = (a, q) => { const s = a.slice().sort((x, y) => x - y); if (!s.length) return null; const i = (s.length - 1) * q, lo = Math.floor(i); return s[lo] + (s[Math.min(lo + 1, s.length - 1)] - s[lo]) * (i - lo); };
  const height = (inches) => `${Math.floor(inches / 12)}'${inches % 12}"`;
  const go = (hash) => { location.hash = hash; };

  function need(view, ...names) {
    const missing = names.filter((n) => (n === "knowledge" ? !Object.keys(DATA.knowledge).length : !DATA[n]));
    if (missing.length) { view.append(h("p", { class: "error" }, "This view needs " + missing.join(", ") + " — not in this report.")); return false; }
    return true;
  }
  function intro(view, title, question) { view.append(h("h2", null, title), h("p", { class: "lead" }, question)); }
  function swatch(t) { return h("span", { class: "swatch", style: `--a:${t.colours.primary};--b:${t.colours.secondary}`, title: `${t.colours.primary} / ${t.colours.secondary}` }); }
  function teamLink(id) { const t = DATA.idx.team.get(id); return t ? h("a", { href: "#team/" + id, class: "teamlink" }, swatch(t), t.fullName) : id ?? "—"; }
  function playerLink(p) { return h("a", { href: "#player/" + p.id }, p.name); }
  function badge(ok, yes = "pass", no = "fail") { return h("span", { class: "badge " + (ok == null ? "" : ok ? "ok" : "bad") }, ok == null ? "n/a" : ok ? yes : no); }
  function select(options, value, onchange, attrs = {}) {
    const el = h("select", { ...attrs, onchange: (e) => onchange(e.target.value) },
      options.map((o) => (o.group ? h("optgroup", { label: o.group }, o.options.map((x) => h("option", { value: x.value, selected: x.value === value ? true : null }, x.label)))
        : h("option", { value: o.value, selected: o.value === value ? true : null }, o.label))));
    return el;
  }
  function teamOptions(filter) { return DATA.league.teams.filter((t) => !filter || filter(t)).map((t) => ({ value: t.id, label: t.fullName })); }
  function control(labelText, el) { return h("label", { class: "control" }, labelText + " ", el); }
  const card = (title, ...kids) => UI.card(title, ...kids);
  const wide = (title, ...kids) => h("section", { class: "card span" }, title ? h("h3", null, title) : null, ...kids);
  const record = (s) => `${s.w}-${s.l}${s.t ? "-" + s.t : ""}`;

  // ================================================================== League
  VIEWS.league = (view) => {
    intro(view, "League", "Geography and alignment: do the divisions, rivalries and travel make sense?");
    const L = DATA.league;
    const grid = h("div", { class: "grid charts" });
    view.append(grid);
    const points = L.teams.map((t) => { const c = DATA.idx.city.get(t.cityId); return { id: t.id, lat: c.lat, lon: c.lon, label: t.abbrev, color: UI.divisionColour(t.divisionId), title: `${t.fullName} · ${c.name}, ${c.country} · UTC${c.utcOffset >= 0 ? "+" : ""}${c.utcOffset} · ${c.altitudeM} m` }; });
    const seen = new Set();
    const links = [];
    for (const t of L.teams) { const k = [t.id, t.rivalId].sort().join("|"); if (!seen.has(k)) { seen.add(k); links.push([t.id, t.rivalId, { title: `Rivals: ${t.fullName} ↔ ${UI.teamName(t.rivalId)}` }]); } }
    const divs = L.conferences.flatMap((c) => c.divisions.map((d) => ({ label: `${c.name} ${d.name}`, color: UI.divisionColour(d.id) })));
    grid.append(wide("Map — dot colour = division, dashed line = rivals", Charts.mapPoints(points, { links, width: 1100, height: 440 }), Charts.legend(divs)));

    const countries = new Set(L.cities.map((c) => c.country));
    const facts = [["Teams", L.teams.length], ["Conferences", L.conferences.length], ["Divisions", L.conferences.reduce((a, c) => a + c.divisions.length, 0)],
      ["Countries", [...countries].join(", ")], ["Roofs", Object.entries(L.teams.reduce((m, t) => ((m[t.stadium.roof] = (m[t.stadium.roof] || 0) + 1), m), {})).map(([k, v]) => `${k} ${v}`).join(" · ")],
      ["Highest stadium", (() => { const c = L.cities.slice().sort((a, b) => b.altitudeM - a.altitudeM)[0]; return `${c.name} (${c.altitudeM} m)`; })()]];
    grid.append(card("Facts", UI.kv(facts)));
    if (DATA.schedule) {
      const byTier = L.travelTiers.map((t) => ({ label: `${t.name} (${t.maxKm == null ? "any" : "≤ " + t.maxKm.toLocaleString("en-US") + " km"})`, value: DATA.schedule.games.filter((g) => g.travelTier === t.id).length }));
      grid.append(card("Travel tiers — trips per tier this season", Charts.bar(byTier, { labelW: 210, xLabel: "away trips" })));
    }
    const rows = L.teams.map((t) => ({ t, c: DATA.idx.city.get(t.cityId), d: DATA.idx.division.get(t.divisionId) }));
    view.append(wide("Teams — click a header to sort", UI.table([
      { label: "Team", get: (r) => r.t.fullName, fmt: (_, r) => teamLink(r.t.id) },
      { label: "Conf.", get: (r) => r.d.conference.name },
      { label: "Division", get: (r) => r.d.name },
      { label: "Founded", get: (r) => r.t.founded, num: true },
      { label: "Identity", get: (r) => r.t.identity },
      { label: "Rival", get: (r) => UI.teamName(r.t.rivalId) },
      { label: "Stadium", get: (r) => r.t.stadium.name },
      { label: "Naming", get: (r) => r.t.stadium.naming },
      { label: "Roof", get: (r) => r.t.stadium.roof },
      { label: "Surface", get: (r) => r.t.stadium.surface },
      { label: "Capacity", get: (r) => r.t.stadium.capacity, num: true, fmt: (v) => v.toLocaleString("en-US") },
      { label: "Country", get: (r) => r.c.country },
      { label: "UTC", get: (r) => r.c.utcOffset, num: true },
      { label: "Alt. m", get: (r) => r.c.altitudeM, num: true },
      { label: "Climate", get: (r) => r.c.climate },
      { label: "Market", get: (r) => r.c.market, num: true },
      { label: "Tax", get: (r) => r.c.tax },
    ], rows)));
  };

  // ================================================================== Schedule
  function scheduleChecks() {
    const S = DATA.schedule;
    const ids = teamIds();
    const byTeam = new Map(ids.map((t) => [t, []]));
    for (const g of S.games) { byTeam.get(g.home).push(g); byTeam.get(g.away).push(g); }
    for (const list of byTeam.values()) list.sort((a, b) => a.week - b.week);
    const counts = ids.map((t) => byTeam.get(t).length);
    const divTwice = ids.filter((t) => {
      const team = DATA.idx.team.get(t);
      const mates = DATA.idx.division.get(team.divisionId).teams.filter((x) => x !== t);
      return mates.every((m) => byTeam.get(t).filter((g) => g.home === m || g.away === m).length === 2);
    });
    const b2b = [];
    for (const t of ids) {
      const list = byTeam.get(t);
      const trip = (g) => g.transatlantic && g.away === t; // hosting is not a trip
      for (let i = 1; i < list.length; i++) if (trip(list[i]) && trip(list[i - 1])) b2b.push({ team: t, weeks: [list[i - 1].week, list[i].week] });
    }
    const byes = S.byes || {};
    const hasByes = Object.keys(byes).length > 0;
    return { byTeam, counts, divTwice, b2b, hasByes, byes };
  }

  VIEWS.schedule = (view, args) => {
    if (!need(view, "schedule")) return;
    intro(view, "Schedule", "Every team plays the same number of games, meets its division rivals twice, gets one bye, and never makes two transatlantic trips in a row.");
    const S = DATA.schedule, L = DATA.league;
    if (S.meta.note) view.append(h("p", { class: "note" }, S.meta.note));
    const chk = scheduleChecks();
    const min = Math.min(...chk.counts), max = Math.max(...chk.counts);
    const grid = h("div", { class: "grid two" });
    view.append(grid);
    grid.append(card("Checks", h("table", { class: "data" }, h("tbody", null,
      h("tr", null, h("td", null, "Games per team"), h("td", null, min === max ? `${min} each` : `${min}–${max}`), h("td", null, badge(min === max))),
      h("tr", null, h("td", null, "Division opponents twice"), h("td", null, `${chk.divTwice.length} of ${chk.counts.length} teams`), h("td", null, badge(chk.divTwice.length === chk.counts.length))),
      h("tr", null, h("td", null, "One bye each"), h("td", null, chk.hasByes ? `${Object.keys(chk.byes).length} teams with a bye` : "no byes in this configuration"), h("td", null, badge(chk.hasByes ? Object.keys(chk.byes).length === chk.counts.length : null))),
      h("tr", null, h("td", null, "Back-to-back transatlantic trips"), h("td", null, chk.b2b.length ? `${chk.b2b.length} (outlined red below)` : "none"), h("td", null, badge(chk.b2b.length === 0)))))));
    if (chk.hasByes) {
      const perWeek = Array.from({ length: S.weeks }, (_, i) => ({ label: "Week " + (i + 1), value: Object.values(chk.byes).filter((w) => w === i + 1).length }));
      grid.append(card("Byes per week", Charts.bar(perWeek.filter((x) => x.value), { labelW: 70, xLabel: "teams on bye", rowH: 18 })));
    }
    const travel = teamIds().map((t) => ({ label: DATA.idx.team.get(t).fullName, value: S.games.filter((g) => g.away === t).reduce((a, g) => a + g.travelKm, 0) }))
      .sort((a, b) => b.value - a.value).slice(0, 12);
    grid.append(card("Most travel — away km, top 12", Charts.bar(travel, { labelW: 170, valueFmt: (v) => Math.round(v / 1000) + "k", xLabel: "km" })));

    const filt = args[0] || "all";
    const opts = [{ value: "all", label: "All teams" }].concat(L.conferences.flatMap((c) => [{ value: c.id, label: c.name + " conference" }].concat(c.divisions.map((d) => ({ value: d.id, label: `· ${c.name} ${d.name}` })))));
    const rows = L.teams.filter((t) => filt === "all" || t.conferenceId === filt || t.divisionId === filt);
    const weeks = Array.from({ length: S.weeks }, (_, i) => i + 1);
    const b2bSet = new Set(chk.b2b.flatMap((x) => x.weeks.map((w) => x.team + "|" + w)));
    const cell = (ri, ci) => {
      const t = rows[ri].id, w = weeks[ci];
      if (chk.byes[t] === w) return { fill: "var(--unknown)", text: "bye", textColor: "#fff", title: "bye week" };
      const g = chk.byTeam.get(t).find((x) => x.week === w);
      if (!g) return null;
      const home = g.home === t, opp = home ? g.away : g.home;
      return { fill: g.transatlantic ? "var(--c2)" : home ? "var(--c1)" : "var(--grid)", text: (home ? "" : "@") + opp, textColor: g.transatlantic || home ? "#fff" : null,
        stroke: b2bSet.has(t + "|" + w) ? "var(--bad)" : null,
        title: `Week ${w}: ${home ? "home vs" : "at"} ${UI.teamName(opp)} · ${g.travelKm.toLocaleString("en-US")} km · ${g.travelTier}${g.transatlantic ? " · transatlantic" : ""}${g.neutral ? " · neutral site" : ""}` };
    };
    view.append(wide("Season grid — rows are teams, columns are weeks",
      h("div", { class: "controls" }, control("Show", select(opts, filt, (v) => go("schedule/" + v)))),
      h("div", { class: "tablewrap" }, Charts.heatGrid(rows.map((t) => t.fullName), weeks.map(String), cell, { labelW: 170, cellW: 44 })),
      Charts.legend([{ label: "home", color: "var(--c1)" }, { label: "away (@)", color: "var(--grid)" }, { label: "transatlantic game", color: "var(--c2)" }, { label: "bye", color: "var(--unknown)" }, { label: "red outline = back-to-back transatlantic away trips", color: "var(--bad)" }])));
  };

  // ================================================================== Season
  VIEWS.season = (view) => {
    if (!need(view, "season", "schedule")) return;
    intro(view, "Season", "Standings, the playoff bracket, and the tiebreaker that decided each seed.");
    const S = DATA.season, L = DATA.league;
    if (S.meta.note) view.append(h("p", { class: "note" }, S.meta.note));
    const st = new Map(S.standings.map((s) => [s.teamId, s]));
    view.append(h("div", { class: "champion" }, "Champion: ", teamLink(S.playoffs.champion)));
    for (const c of L.conferences) {
      const grid = h("div", { class: "grid two" });
      view.append(h("h3", null, c.name + " conference"), grid);
      for (const d of c.divisions) {
        const rows = d.teams.map((t) => st.get(t)).sort((a, b) => a.divRank - b.divRank);
        grid.append(card(d.name, UI.table([
          { label: "", get: (s) => s.divRank, num: true },
          { label: "Team", get: (s) => UI.teamName(s.teamId), fmt: (_, s) => teamLink(s.teamId) },
          { label: "W-L", get: (s) => s.w - s.l, fmt: (_, s) => record(s), num: true },
          { label: "PF", get: (s) => s.pf, num: true },
          { label: "PA", get: (s) => s.pa, num: true },
          { label: "Diff", get: (s) => s.pf - s.pa, num: true, fmt: (v) => (v > 0 ? "+" : "") + v },
          { label: "Div", get: (s) => s.divRecord },
          { label: "Seed", get: (s) => s.seed ?? null, num: true, fmt: (v) => v ?? "" },
        ], rows)));
      }
      const seeded = S.standings.filter((s) => s.seed != null && DATA.idx.team.get(s.teamId).conferenceId === c.id).sort((a, b) => a.seed - b.seed);
      grid.append(card("Playoff seeds — why", UI.table([
        { label: "Seed", get: (s) => s.seed, num: true },
        { label: "Team", get: (s) => UI.teamName(s.teamId), fmt: (_, s) => teamLink(s.teamId) },
        { label: "W-L", get: (s) => record(s) },
        { label: "Reason", get: (s) => s.seedReason, wrap: true },
      ], seeded)));
    }
    // Bracket: columns per round, conference rounds first, then the final.
    const seedOf = (t) => (st.get(t) || {}).seed;
    const gameBox = (g) => h("div", { class: "game" + (g.neutral ? " neutral" : "") },
      [[g.home, g.homeScore], [g.away, g.awayScore]].map(([t, sc]) => h("div", { class: "line" + (g.winner === t ? " win" : "") },
        h("span", { class: "seed" }, seedOf(t) ?? ""), teamLink(t), h("span", { class: "score" }, sc))),
      g.site ? h("div", { class: "site" }, g.site) : null);
    const bracket = h("div", { class: "bracket" });
    for (const c of L.conferences) {
      const rounds = S.playoffs.rounds.filter((r) => r.conference === c.id);
      const byes = S.standings.filter((s) => s.seed != null && DATA.idx.team.get(s.teamId).conferenceId === c.id && !rounds[0].games.some((g) => g.home === s.teamId || g.away === s.teamId)).sort((a, b) => a.seed - b.seed);
      bracket.append(h("div", { class: "conf" }, h("h4", null, c.name),
        h("div", { class: "rounds" }, rounds.map((r, i) => h("div", { class: "round" }, h("div", { class: "rname" }, r.round),
          r.games.map(gameBox),
          i === 0 && byes.length && rounds.length > 1 ? h("div", { class: "byes" }, "Bye: ", byes.map((s) => `#${s.seed} ${UI.teamName(s.teamId)}`).join(", ")) : null)))));
    }
    const finals = S.playoffs.rounds.filter((r) => r.conference == null);
    bracket.append(h("div", { class: "conf final" }, finals.map((r) => h("div", { class: "round" }, h("div", { class: "rname" }, r.round), r.games.map(gameBox)))));
    view.append(wide("Playoff bracket — higher seed hosts until the neutral-site final; bold = winner", bracket));
  };

  // ================================================================== Team
  VIEWS.team = (view, args) => {
    if (!need(view, "players")) return;
    const id = DATA.idx.team.has(args[0]) ? args[0] : DATA.league.teams[0].id;
    const t = DATA.idx.team.get(id), c = DATA.idx.city.get(t.cityId), d = DATA.idx.division.get(t.divisionId);
    intro(view, "Team", "Does this roster and staff look like a real pro team?");
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), id, (v) => go("team/" + v)))));
    const roster = players().filter((p) => p.teamId === id);
    const st = DATA.season ? DATA.season.standings.find((s) => s.teamId === id) : null;
    const grid = h("div", { class: "grid two" });
    view.append(grid);
    grid.append(h("section", { class: "card teamhead", style: `--a:${t.colours.primary};--b:${t.colours.secondary}` },
      h("h3", null, swatch(t), t.fullName), h("p", { class: "lead" }, t.identity),
      UI.kv([["Division", `${d.conference.name} ${d.name}`], ["Founded", t.founded], ["Rival", teamLink(t.rivalId)],
        ["Stadium", `${t.stadium.name} (${t.stadium.naming})`], ["Roof / surface", `${t.stadium.roof} · ${t.stadium.surface}`], ["Capacity", t.stadium.capacity.toLocaleString("en-US")],
        ["City", `${c.name}, ${c.country} · UTC${c.utcOffset >= 0 ? "+" : ""}${c.utcOffset} · ${c.altitudeM} m · ${c.climate}`], ["Market / tax", `${c.market} of 5 · ${c.tax}`],
        ["Record", st ? `${record(st)} · ${st.pf}–${st.pa}${st.seed ? " · seed " + st.seed : ""}` : "—"],
        ["Strength", DATA.season ? DATA.season.teamStrength[id] : "—"]])));
    const active = roster.filter((p) => p.status === "roster");
    const groups = GROUP_ORDER.map((g) => ({ label: g, value: active.filter((p) => p.group === g).length })).filter((x) => x.value);
    grid.append(card(`Roster shape — ${active.length} active + ${roster.length - active.length} practice squad`, Charts.bar(groups, { labelW: 50, rowH: 17, xLabel: "players" })));
    grid.append(card("Ages (active roster)", Charts.histogram(active.map((p) => p.age), { min: 21, max: 39, bins: 18, xLabel: "age", width: 460, height: 200 })));
    const rank = (g) => GROUP_ORDER.indexOf(g);
    view.append(wide("Roster", UI.table([
      { label: "Group", get: (p) => p.group, sort: (p) => rank(p.group) * 1000 - p.overall },
      { label: "Role", get: (p) => p.bestRole },
      { label: "Name", get: (p) => p.name, fmt: (_, p) => playerLink(p) },
      { label: "Age", get: (p) => p.age, num: true },
      { label: "Overall", get: (p) => p.overall, num: true },
      { label: "Archetype", get: (p) => p.archetype },
      { label: "Status", get: (p) => (p.status === "roster" ? "active" : "practice squad") },
      { label: "Ht", get: (p) => p.body.heightIn, num: true, fmt: height },
      { label: "Wt", get: (p) => p.body.weightLb, num: true },
      { label: "Potential (true)", get: (p) => p.development.overallPotential, num: true },
      { label: "Personality", get: (p) => p.personalityArchetype },
      { label: "College", get: (p) => p.college },
    ], roster, { sortCol: 0, sortDir: 1 })));
    if (DATA.staff) {
      const staff = DATA.staff.staff.filter((s) => s.teamId === id);
      view.append(wide("Staff", UI.table([
        { label: "Role", get: (s) => s.role },
        { label: "Name", get: (s) => s.name, fmt: (_, s) => h("a", { href: "#staff/" + id + "/" + s.id }, s.name) },
        { label: "Age", get: (s) => s.age, num: true },
        { label: "Fit for role (1–20)", get: (s) => s.roleFit[s.role], num: true },
        { label: "Scout grade", get: (s) => s.scoutGrade },
      ], staff)));
    }
  };

  // ================================================================== Player
  function tendencyRows(p) {
    return h("div", { class: "tend" }, DATA.players.tendencyDefs.map((d) => {
      const v = p.tendencies[d.key];
      return h("div", { class: "trow", title: `${d.label}: ${v} (0 = ${d.low}, 99 = ${d.high})` },
        h("span", { class: "tname" }, d.label), h("span", { class: "tend-low" }, d.low),
        h("span", { class: "track" }, h("span", { class: "dot", style: `left:${v}%` })), h("span", { class: "tend-high" }, d.high));
    }));
  }

  function playerPicker(current) {
    const byTeam = DATA.league.teams.map((t) => ({ group: t.fullName, options: players().filter((p) => p.teamId === t.id).sort((a, b) => b.overall - a.overall).map((p) => ({ value: p.id, label: `${p.name} · ${p.bestRole} · ${p.overall}` })) }));
    const draft = players().filter((p) => p.status === "draft_prospect").sort((a, b) => b.overall - a.overall).map((p) => ({ value: p.id, label: `${p.name} · ${p.bestRole} · ${p.overall}` }));
    return select([{ group: "Draft class", options: draft }].concat(byTeam), current, (v) => go("player/" + v));
  }

  VIEWS.player = (view, args) => {
    if (!need(view, "players")) return;
    const p = DATA.idx.player.get(args[0]) || players().filter((x) => x.status === "roster" && x.group !== "ST").sort((a, b) => b.overall - a.overall)[0];
    intro(view, "Player", "The full true player model. Does it read like a real player?");
    view.append(h("div", { class: "controls" }, control("Player", playerPicker(p.id))));
    const P = DATA.players;
    const grid = h("div", { class: "grid two" });
    view.append(grid);
    const seenBy = Object.values(DATA.knowledge).map((k) => [k.teamId, k.players.find((e) => e.playerId === p.id)]).filter(([, e]) => e);
    grid.append(card(p.name, UI.kv([
      ["Team", p.teamId ? teamLink(p.teamId) : "Draft prospect"], ["Status", label(p.status)], ["Group / role", `${p.group} · ${p.position} (best: ${p.bestRole})`],
      ["Overall", p.overall], ["Archetype", p.archetype], ["Age", p.age], ["Body", `${height(p.body.heightIn)} · ${p.body.weightLb} lb · arm ${p.body.armIn}" · hand ${p.body.handIn}"`],
      ["From", `${p.hometown} (${p.country})`], ["College", p.college], ["Personality", p.personalityArchetype],
      ["Development rolls (hidden)", `talent ${p.development.talent >= 0 ? "+" : ""}${p.development.talent} · room ${p.development.room} · timing ${p.development.dials.timing} · peak ${p.development.dials.peakStart >= 0 ? "+" : ""}${p.development.dials.peakStart}y, length ${p.development.dials.peakLength >= 0 ? "+" : ""}${p.development.dials.peakLength}y, decline ×${p.development.dials.decline}`],
      ["Overall potential (hidden)", p.development.overallPotential], ["In hindsight", p.development.hindsight],
      ["Background", [p.background.school, p.background.convert ? `convert${p.background.convertFrom ? " from " + p.background.convertFrom : ""}` : "", p.background.twoSport ? "two-sport" : "", p.background.newToGame ? "new to the game" : "", p.background.junior ? "junior" : "", p.background.readReason ? `hard read: ${p.background.readReason}` : ""].filter(Boolean).join(" · ")],
      ["Seen by", seenBy.length ? h("span", null, seenBy.slice(0, 8).map(([t, e], i) => [i ? " · " : "", h("a", { href: `#fog/${t}/${p.id}` }, `${t} ${e.pctScouted}%`)])) : "no team file mentions him"],
    ])));
    grid.append(card("Ages — peak → peak end per growth column (dot = now)", Charts.band(["size", "speed", "technical", "mental"].map((a, i) => ({
      label: a, lo: p.ages[a].peak, hi: p.ages[a].end, marker: p.age, color: PAL[i], text: `${p.ages[a].peak} → ${p.ages[a].end}` })), { min: 18, max: 40, width: 460, labelW: 80, neutralMarker: true })));
    const roles = Object.keys(p.roleOverall).map((r) => ({ label: `${r} (prof. ${p.proficiency[r]})`, value: p.roleOverall[r], color: r === p.bestRole ? "var(--c1)" : "var(--c8)" }));
    grid.append(card("Role grades — overall per role, with proficiency", Charts.bar(roles, { max: 99, labelW: 170, width: 460 })));
    const byGroup = {};
    for (const d of P.ratingDefs) (byGroup[d.group] = byGroup[d.group] || { label: d.groupLabel || d.group, defs: [] }).defs.push(d);
    for (const [gk, g] of Object.entries(byGroup)) {
      const items = g.defs.filter((d) => !d.derived).map((d) => ({ label: d.label, value: p.ratings[d.key], color: "var(--c1)" }));
      for (const d of g.defs.filter((x) => x.derived)) items.push({ label: d.label + " (composite)", value: p.derived[d.key], color: "var(--c2)", title: `${d.label} = average of ${d.from.map(label).join(", ")}: ${p.derived[d.key]}` });
      grid.append(card(g.label, Charts.bar(items, { max: 99, labelW: 170, width: 460, rowH: 17 })));
    }
    grid.append(card("Hidden traits (truth, 1–20)", Charts.bar(P.hiddenDefs.map((d) => ({ label: d.label, value: p.hidden[d.key], color: "var(--c5)" })), { max: 20, labelW: 150, width: 460, rowH: 17 })));
    grid.append(card("Tendencies — playstyle, not better or worse", tendencyRows(p)));
    grid.append(card("Personality (1–20)", Charts.bar(P.traitDefs.map((d) => ({ label: d.label, value: p.personality[d.key], color: "var(--c3)" })), { max: 20, labelW: 150, width: 460, rowH: 17 })));
    grid.append(card("Preferences (1–20; most low, a few that matter a lot)", UI.table([
      { label: "Preference", get: (x) => x.label },
      { label: "Importance (1–20)", get: (x) => x.importance, num: true }], prefRows(p.preferences, "players"), { sortCol: 1, sortDir: -1 })));
  };

  // ================================================================== Draft
  VIEWS.draft = (view, args) => {
    if (!need(view, "players", "boards")) return;
    intro(view, "Draft", "Is the class spread sensible, and where do the public board and a director's board disagree?");
    const cls = players().filter((p) => p.status === "draft_prospect");
    const intl = cls.filter((p) => p.country !== "USA"); // design N2: Canada, Mexico, Europe, ... all count
    const grid = h("div", { class: "grid charts" });
    view.append(grid);
    const meanTop = (n) => { const s = cls.map((p) => p.overall).sort((a, b) => b - a).slice(0, n); return (s.reduce((a, b) => a + b, 0) / s.length).toFixed(1); };
    const tiers = [[75, 99], [70, 74], [65, 69], [60, 64], [55, 59], [0, 54]].map(([lo, hi]) => ({ label: hi === 99 ? `${lo}+` : lo === 0 ? `< ${hi + 1}` : `${lo}–${hi}`, value: cls.filter((p) => p.overall >= lo && p.overall <= hi).length }));
    grid.append(card("Class facts", UI.kv([["Prospects", cls.length], ["International", `${intl.length} (${pct(intl.length / cls.length)}) — target ~3–5 %`], ["Mean overall, top 32", meanTop(32)], ["Mean overall, whole class", meanTop(cls.length)]]),
      h("h3", null, "Spread by true overall"), Charts.bar(tiers, { labelW: 60, width: 460, xLabel: "prospects" })));
    grid.append(card("True overall", Charts.histogram(cls.map((p) => p.overall), { bins: 20, xLabel: "overall", width: 520, markers: [{ x: Number(meanTop(32)), label: "top-32 mean" }] })));
    grid.append(card("True overall potential", Charts.histogram(cls.map((p) => p.development.overallPotential), { bins: 20, xLabel: "potential", width: 520, color: "var(--c5)" })));
    const count = (f) => Object.entries(cls.reduce((m, p) => ((m[f(p)] = (m[f(p)] || 0) + 1), m), {})).sort((a, b) => b[1] - a[1]).map(([k, v]) => ({ label: k, value: v }));
    grid.append(card("By position group", Charts.bar(count((p) => p.group), { labelW: 60, width: 460, rowH: 17 })));
    grid.append(card("By room (hidden rolls; #2: no types)", Charts.bar(count((p) => (p.development.room <= 3 ? "room 3 or less (flat)" : p.development.room < 10 ? "room 4–9" : p.development.room < 15 ? "room 10–14" : "room 15+ (good later)")), { labelW: 200, width: 520, rowH: 16 })));

    const B = DATA.boards;
    const dirTeams = Object.keys(B.directors);
    if (!dirTeams.length) return;
    const t = dirTeams.includes(args[0]) ? args[0] : dirTeams[0];
    const dRank = new Map(B.directors[t].map((x) => [x.playerId, x.rank]));
    const K = DATA.knowledge[t];
    const know = new Map(K ? K.players.map((e) => [e.playerId, e]) : []);
    const rows = B.consensus.map((x) => { const p = DATA.idx.player.get(x.playerId); return { p, c: x.rank, d: dRank.get(x.playerId), e: know.get(x.playerId) }; });
    const band = (b) => (b ? `${b[0]}–${b[1]}` : "?");
    view.append(wide(`Boards — public consensus vs ${UI.teamName(t)} director's board`,
      h("div", { class: "controls" }, control("Director's board", select(dirTeams.map((x) => ({ value: x, label: UI.teamName(x) })), t, (v) => go("draft/" + v)))),
      h("p", { class: "lead" }, "Diff = consensus rank minus director's rank (positive = the director likes him more). Big disagreements are highlighted. The last two columns are the truth."),
      UI.table([
        { label: "Cons.", get: (r) => r.c, num: true },
        { label: "Dir.", get: (r) => r.d, num: true },
        { label: "Diff", get: (r) => r.c - r.d, num: true, fmt: (v) => h("span", { class: Math.abs(v) >= 25 ? (v > 0 ? "hi-good" : "hi-bad") : null }, (v > 0 ? "+" : "") + v) },
        { label: "Player", get: (r) => r.p.name, fmt: (_, r) => h("a", { href: `#fog/${t}/${r.p.id}` }, r.p.name) },
        { label: "Pos", get: (r) => r.p.bestRole },
        { label: "College", get: (r) => r.p.college },
        { label: "Scouted", get: (r) => (r.e ? r.e.pctScouted : null), num: true, fmt: (v) => (v == null ? "—" : v + "%") },
        { label: "Verdict", get: (r) => (r.e && r.e.verdict) || "—" },
        { label: "Overall band", get: (r) => (r.e && r.e.overallBand ? r.e.overallBand[0] : null), fmt: (_, r) => band(r.e && r.e.overallBand) },
        { label: "Potential band", get: (r) => (r.e ? r.e.potentialBand[0] : null), fmt: (_, r) => band(r.e && r.e.potentialBand) },
        { label: "True ovr", get: (r) => r.p.overall, num: true },
        { label: "True pot", get: (r) => r.p.development.overallPotential, num: true },
      ], rows, { sortCol: 0, sortDir: 1 })));
  };

  // ================================================================== Fog
  function chip(grade, conf) {
    const lvl = conf == null ? "" : conf < 0.4 ? "low" : conf < 0.7 ? "mid" : "high";
    return h("span", { class: "chip " + lvl, title: conf == null ? "not scouted" : `confidence ${(conf * 100).toFixed(0)}% (${lvl})` }, grade, conf == null ? "" : h("small", null, { low: " ●○○", mid: " ●●○", high: " ●●●" }[lvl]));
  }

  function scoutAccuracy(K) {
    // Per scout: how often the truth falls outside the band (pros) / letter more than one step off (prospects).
    const rows = new Map();
    for (const e of K.players) {
      const p = DATA.idx.player.get(e.playerId);
      if (!p || e.source === "practice") continue;
      const r = rows.get(e.scoutId) || { scoutId: e.scoutId, players: 0, judged: 0, miss: 0, width: 0, bands: 0 };
      r.players++;
      for (const [k, b] of Object.entries(e.bands || {})) { r.judged++; r.bands++; r.width += b[1] - b[0]; if (p.ratings[k] < b[0] || p.ratings[k] > b[1]) r.miss++; }
      for (const [k, l] of Object.entries(e.letters || {})) { r.judged++; if (Math.abs(letterPos(l.grade) - letterIndex(p.ratings[k])) > 1) r.miss++; }
      rows.set(e.scoutId, r);
    }
    return [...rows.values()].filter((r) => r.judged);
  }

  VIEWS.fog = (view, args) => {
    if (!need(view, "players", "knowledge")) return;
    intro(view, "Fog", "What a team believes against the truth. Dots are true values; bars and letters are the team's view. Better scouts should give tighter, truer reads.");
    const teams = Object.keys(DATA.knowledge).sort((a, b) => (DATA.knowledge[a].detail === "full" ? 0 : 1) - (DATA.knowledge[b].detail === "full" ? 0 : 1) || teamIds().indexOf(a) - teamIds().indexOf(b));
    const t = DATA.knowledge[args[0]] ? args[0] : teams[0];
    const K = DATA.knowledge[t];
    const entries = K.players;
    const cons = new Map((DATA.boards ? DATA.boards.consensus : []).map((x) => [x.playerId, x.rank]));
    const fallback = entries.filter((e) => DATA.idx.player.get(e.playerId).status === "draft_prospect" && e.pctScouted >= 50).sort((a, b) => (cons.get(a.playerId) || 999) - (cons.get(b.playerId) || 999))[0] || entries[0];
    const e = entries.find((x) => x.playerId === args[1]) || fallback;
    const p = DATA.idx.player.get(e.playerId);
    const optFor = (filter, name) => ({ group: name, options: entries.filter((x) => filter(DATA.idx.player.get(x.playerId))).map((x) => { const q = DATA.idx.player.get(x.playerId); return { value: q.id, label: `${q.name} · ${q.bestRole} · ${x.pctScouted}%` }; }) });
    const pickOpts = [optFor((q) => q.status === "draft_prospect", "Draft prospects"), optFor((q) => q.teamId === t, "Own players (practice reports)"), optFor((q) => q.teamId && q.teamId !== t, "Other teams' players")].filter((g) => g.options.length);
    view.append(h("div", { class: "controls" },
      control("Team", select(teams.map((x) => ({ value: x, label: `${UI.teamName(x)}${DATA.knowledge[x].detail === "full" ? " (full detail)" : " (summary)"}` })), t, (v) => go("fog/" + v))),
      control("Player", select(pickOpts, p.id, (v) => go(`fog/${t}/${v}`)))));
    const scout = DATA.idx.staff.get(e.scoutId);
    const grid = h("div", { class: "grid two" });
    view.append(grid);
    const minW = p.age <= 23 ? 24 : p.age <= 25 ? 14 : 6;
    const inside = (b, v) => b && v >= b[0] && v <= b[1];
    grid.append(card(`${p.name} — as ${UI.teamName(t)} see him`, UI.kv([
      ["Scouted", h("span", null, h("span", { class: "progress" }, h("span", { style: `width:${e.pctScouted}%` })), ` ${e.pctScouted}% · ${e.source === "practice" ? "practice reports" : "scouting"}`)],
      ["Report by", scout ? h("span", null, h("a", { href: `#staff/${scout.teamId}/${scout.id}` }, scout.name), ` · ${scout.role} · ${scout.scoutGrade}${scout.bias ? " · hidden bias: " + scout.bias : ""}`) : "—"],
      ["Verdict", e.verdict || "— (under 25%)"],
      ["How it narrowed", e.verdictHistory.length ? h("span", null, e.verdictHistory.map((v, i) => [i ? " → " : "", h("span", { class: "pill" }, `${v.atPct}%: ${v.verdict}`)])) : "—"],
      ["Area grades", Object.keys(e.areaGrades).length ? Object.entries(e.areaGrades).map(([k, v]) => `${k} ${v}`).join(" · ") : "—"],
      ["Archetype guess", e.archetypeGuess ? h("span", null, e.archetypeGuess, " ", badge(e.archetypeGuess === p.archetype, "right", `wrong — truly ${p.archetype}`)) : "—"],
      ["Personality guess", e.personalityGuess ? h("span", null, e.personalityGuess, " ", badge(e.personalityGuess === p.personalityArchetype, "right", `wrong — truly ${p.personalityArchetype}`)) : "—"],
      ["Overall band", e.overallBand ? h("span", null, `${e.overallBand[0]}–${e.overallBand[1]} (true ${p.overall}) `, badge(inside(e.overallBand, p.overall), "inside", "outside")) : "?"],
      ["Potential band", h("span", null, `${e.potentialBand[0]}–${e.potentialBand[1]} (true ${p.development.overallPotential}) · width ${e.potentialBand[1] - e.potentialBand[0]}, minimum ${minW} at age ${p.age} `, badge(inside(e.potentialBand, p.development.overallPotential), "inside", "outside"))],
      ["Trend", e.trend || "—"],
    ])));
    grid.append(card("Overall and potential — band vs truth", Charts.band([
      { label: "overall", lo: e.overallBand ? e.overallBand[0] : null, hi: e.overallBand ? e.overallBand[1] : null, marker: p.overall },
      { label: "potential", lo: e.potentialBand[0], hi: e.potentialBand[1], marker: p.development.overallPotential, color: "var(--c5)" }], { width: 460, labelW: 80 })));
    if (K.detail !== "full") {
      grid.append(h("section", { class: "card todo" }, h("h3", null, "Summary file only"), h("p", null, `Per-rating fog is written for ${Object.values(DATA.knowledge).filter((k) => k.detail === "full").length} teams only (the --fog-teams setting). Pick a team marked "full detail" to see letters, bands and notes.`)));
      return;
    }
    grid.append(card("Scout notes — hidden ratings and tendencies are never numbers", e.notes && e.notes.length ? h("ul", { class: "notes" }, e.notes.map((n) => h("li", null, n.text, h("small", null, ` · ${n.source}`)))) : h("p", { class: "lead" }, "No notes yet."),
      h("h3", null, "Truth behind the notes"), UI.kv(DATA.players.hiddenDefs.filter((d) => d.key !== "potential").map((d) => [d.label, p.hidden[d.key]]))));

    const groups = {};
    for (const d of DATA.players.ratingDefs.filter((x) => !x.derived)) (groups[d.group] = groups[d.group] || { label: d.groupLabel, defs: [] }).defs.push(d);
    const fogGrid = h("div", { class: "grid charts" });
    if (e.letters) {
      let within = 0, total = 0;
      for (const [k, l] of Object.entries(e.letters)) { total++; if (Math.abs(letterPos(l.grade) - letterIndex(p.ratings[k])) <= 1) within++; }
      view.append(h("h3", null, `Letter grades — ${Object.keys(e.letters).length} of ${DATA.players.ratingDefs.filter((x) => !x.derived).length} ratings graded; ${total ? pct(within / total) : "—"} within one step of the truth`));
      for (const g of Object.values(groups)) {
        fogGrid.append(card(g.label, h("table", { class: "data" }, h("thead", null, h("tr", null, h("th", null, "Rating"), h("th", null, "Team's letter"), h("th", { class: "num" }, "True"), h("th", null, "True letter"), h("th", { class: "num" }, "Steps off"))),
          h("tbody", null, g.defs.map((d) => {
            const l = e.letters[d.key], tv = p.ratings[d.key], off = l ? Math.abs(letterPos(l.grade) - letterIndex(tv)) : null;
            return h("tr", null, h("td", null, d.label), h("td", null, l ? chip(l.grade, l.confidence) : chip("?", null)), h("td", { class: "num" }, tv), h("td", null, letterName(tv)),
              h("td", { class: "num" + (off != null && off > 1 ? " hi-bad" : "") }, off ?? ""));
          })))));
      }
      view.append(fogGrid);
    } else if (e.bands) {
      view.append(h("h3", null, `Number bands — ${Object.keys(e.bands).length} ratings known, the rest "???"`));
      for (const g of Object.values(groups)) {
        fogGrid.append(card(g.label, Charts.band(g.defs.map((d) => ({ label: d.label, lo: e.bands[d.key] ? e.bands[d.key][0] : null, hi: e.bands[d.key] ? e.bands[d.key][1] : null, marker: p.ratings[d.key] })), { width: 520, labelW: 160, rowH: 18 })));
      }
      view.append(fogGrid);
    }
    const acc = scoutAccuracy(K);
    if (acc.length) {
      view.append(wide(`Scout accuracy across everyone ${UI.teamName(t)} scouted — does a better scout read truer?`,
        UI.table([
          { label: "Scout", get: (r) => (DATA.idx.staff.get(r.scoutId) || {}).name, fmt: (v, r) => h("a", { href: `#staff/${t}/${r.scoutId}` }, v) },
          { label: "Role", get: (r) => DATA.idx.staff.get(r.scoutId).role },
          { label: "Grade", get: (r) => DATA.idx.staff.get(r.scoutId).scoutGrade, sort: (r) => ["Poor", "Average", "Good", "Great", "Elite"].indexOf(DATA.idx.staff.get(r.scoutId).scoutGrade) },
          { label: "Hidden bias", get: (r) => DATA.idx.staff.get(r.scoutId).bias || "—" },
          { label: "Players", get: (r) => r.players, num: true },
          { label: "Ratings judged", get: (r) => r.judged, num: true },
          { label: "Truth outside / >1 letter off", get: (r) => r.miss / r.judged, num: true, fmt: (v) => pct(v) },
          { label: "Avg band width", get: (r) => (r.bands ? r.width / r.bands : null), num: true, fmt: (v) => (v == null ? "—" : v.toFixed(1)) },
        ], acc, { sortCol: 2, sortDir: -1 })));
    }
  };

  // ================================================================== Development
  VIEWS.development = (view, args) => {
    if (!need(view, "development")) return;
    intro(view, "Development", "Growth and decline over a 10-season soak. Physicals should peak first, technique keep growing, mental hold longest — and no early collapse.");
    const D = DATA.development;
    if (D.meta.note) view.append(h("p", { class: "note" }, D.meta.note));
    const by = args[0] === "archetype" ? "archetype" : "group";
    const metric = ["overall", "physical", "technical", "mental"].includes(args[1]) ? args[1] : "overall";
    const keyOf = (t) => (by === "archetype" ? t.developmentArchetype : t.group);
    const tracked = D.tracked.filter((t) => !t.guardrail);
    const cats = [...new Set(tracked.map(keyOf))].sort((a, b) => (by === "group" ? GROUP_ORDER.indexOf(a) - GROUP_ORDER.indexOf(b) : a.localeCompare(b)));
    const focus = cats.includes(args[2]) ? args[2] : cats[0];
    view.append(h("div", { class: "controls" },
      control("Group by", select([{ value: "group", label: "Position group" }, { value: "archetype", label: "Development archetype" }], by, (v) => go(`development/${v}/${metric}`))),
      control("Measure", select(["overall", "physical", "technical", "mental"].map((m) => ({ value: m, label: m })), metric, (v) => go(`development/${by}/${v}/${focus}`))),
      control("Focus", select(cats.map((c) => ({ value: c, label: c })), focus, (v) => go(`development/${by}/${metric}/${v}`)))));
    const ageStats = (list) => {
      const m = new Map();
      for (const t of list) for (const y of t.years) { if (y[metric] == null) continue; if (!m.has(y.age)) m.set(y.age, []); m.get(y.age).push(y[metric]); }
      return [...m.entries()].filter(([, v]) => v.length >= 3).sort((a, b) => a[0] - b[0]);
    };
    const grid = h("div", { class: "grid charts" });
    view.append(grid);
    const series = cats.map((c, i) => ({ name: c, points: ageStats(tracked.filter((t) => keyOf(t) === c)).map(([a, v]) => [a, median(v)]), color: PAL[i % 8], width: c === focus ? 3 : 1.3, opacity: c === focus ? 1 : 0.75 })).filter((s) => s.points.length > 1);
    grid.append(card(`Median ${metric} by age — one line per ${by === "group" ? "position group" : "development archetype"}`, Charts.line(series, { xLabel: "age", yLabel: metric, width: 600 }), Charts.legend(series.map((s) => ({ label: s.name, color: s.color })))));
    const st = ageStats(tracked.filter((t) => keyOf(t) === focus));
    grid.append(card(`${focus}: median ${metric} with 10th–90th percentile band (n = ${tracked.filter((t) => keyOf(t) === focus).length})`,
      Charts.line([{ name: focus, points: st.map(([a, v]) => [a, median(v)]), band: st.map(([a, v]) => [a, quantile(v, 0.1), quantile(v, 0.9)]), color: "var(--c1)", width: 2.5, dots: true }], { xLabel: "age", yLabel: metric, width: 600 })));
    const areas = ["physical", "technical", "mental"].map((a, i) => { const m = new Map(); for (const t of tracked.filter((x) => keyOf(x) === focus)) for (const y of t.years) { if (y[a] == null) continue; if (!m.has(y.age)) m.set(y.age, []); m.get(y.age).push(y[a]); } return { name: a, points: [...m.entries()].filter(([, v]) => v.length >= 3).sort((x, y) => x[0] - y[0]).map(([age, v]) => [age, median(v)]), color: PAL[i] }; });
    grid.append(card(`${focus}: the three areas — physical should turn first`, Charts.line(areas, { xLabel: "age", yLabel: "area median", width: 600 }), Charts.legend(areas.map((s) => ({ label: s.name, color: s.color })))));
    const g = D.tracked.find((t) => t.guardrail);
    if (g) {
      const at26 = g.years.find((y) => y.age === 26);
      grid.append(card("Early-decline guardrail — 99-acceleration rookie",
        Charts.line([{ name: "acceleration", points: g.years.map((y) => [y.age, y.acceleration]), color: "var(--c2)", dots: true, width: 2 }], { xLabel: "age", yLabel: "acceleration", yMin: 85, yMax: 100, width: 600, refLines: [{ y: 97, label: "must be ≥ 97 at 26" }] }),
        at26 ? h("p", null, `At 26: ${at26.acceleration} `, badge(at26.acceleration >= 97)) : null));
    }
    view.append(wide("Stat-sanity checks", UI.table([
      { label: "Check", get: (s) => s.check }, { label: "Value", get: (s) => s.value, num: true },
      { label: "Allowed", get: (s) => `${s.min} – ${s.max}` }, { label: "Result", get: (s) => (s.pass ? 1 : 0), fmt: (_, s) => badge(s.pass) }], D.sanity)));
    const lastYear = (t) => t.years.filter((y) => y[metric] != null).slice(-1)[0];
    const change = tracked.filter((t) => t.years[0][metric] != null && lastYear(t)).map((t) => ({ t, d: lastYear(t)[metric] - t.years[0][metric] }));
    const top = (list) => UI.table([
      { label: "Player", get: (x) => x.t.name, fmt: (_, x) => (DATA.idx.player.has(x.t.playerId) ? h("a", { href: "#player/" + x.t.playerId }, x.t.name) : x.t.name) },
      { label: "Group", get: (x) => x.t.group }, { label: "Dev. archetype", get: (x) => x.t.developmentArchetype },
      { label: "Start", get: (x) => x.t.years[0][metric], num: true }, { label: "End", get: (x) => lastYear(x.t)[metric], num: true },
      { label: "Change", get: (x) => x.d, num: true, fmt: (v) => (v > 0 ? "+" : "") + v.toFixed(1) }], list);
    const g2 = h("div", { class: "grid" });
    view.append(g2);
    g2.append(card(`Biggest risers (${metric})`, top(change.slice().sort((a, b) => b.d - a.d).slice(0, 10))), card(`Biggest fallers (${metric})`, top(change.slice().sort((a, b) => a.d - b.d).slice(0, 10))));
  };

  // ================================================================== Staff
  VIEWS.staff = (view, args) => {
    if (!need(view, "staff")) return;
    intro(view, "Staff", "The 24 shared ratings, how well each person fits each role, and what the scouts were assigned to.");
    const S = DATA.staff;
    const id = DATA.idx.team.has(args[0]) ? args[0] : DATA.league.teams[0].id;
    const team = S.staff.filter((s) => s.teamId === id);
    const s = team.find((x) => x.id === args[1]) || team[0];
    view.append(h("div", { class: "controls" },
      control("Team", select(teamOptions(), id, (v) => go("staff/" + v))),
      control("Person", select(team.map((x) => ({ value: x.id, label: `${x.role} — ${x.name}` })), s.id, (v) => go(`staff/${id}/${v}`)))));
    view.append(wide(`${UI.teamName(id)} staff`, UI.table([
      { label: "Role", get: (x) => x.role },
      { label: "Name", get: (x) => x.name, fmt: (_, x) => h("a", { href: `#staff/${id}/${x.id}` }, x.name) },
      { label: "Age", get: (x) => x.age, num: true },
      { label: "Fit for role", get: (x) => x.roleFit[x.role], num: true },
      { label: "Best-fit role", get: (x) => Object.entries(x.roleFit).sort((a, b) => b[1] - a[1])[0][0] },
      { label: "Scout grade", get: (x) => x.scoutGrade },
      { label: "Expertise", get: (x) => x.positionExpertise.join(", ") },
      { label: "Hidden bias", get: (x) => x.bias || "—" },
    ], team)));
    const grid = h("div", { class: "grid two" });
    view.append(grid);
    const role = S.roles[s.role] || { primary: [], secondary: [] };
    const groupOf = new Map(S.ratingDefs.map((d) => [d.key, d]));
    const rlabel = (k) => { const d = groupOf.get(k); return d ? `${d.label} (${(d.groupLabel || d.group).toLowerCase()})` : label(k); };
    grid.append(card(`${s.name} — ${s.role}`, UI.kv([["Age", `${s.age} (peak ${s.ages.peak}, decline from ${s.ages.end})`], ["Scout grade", s.scoutGrade], ["Expertise", s.positionExpertise.join(", ") || "—"], ["Hidden bias", s.bias || "—"],
      ["Role uses", h("span", null, "primary ", h("b", null, role.primary.map(rlabel).join(", ") || "—"), role.secondary.length ? [" · secondary ", role.secondary.map(rlabel).join(", ")] : "")]])));
    const byGroup = {};
    for (const d of S.ratingDefs) (byGroup[d.group] = byGroup[d.group] || { label: d.groupLabel, defs: [] }).defs.push(d);
    for (const g of Object.values(byGroup)) {
      grid.append(card(g.label + " (1–20)", Charts.bar(g.defs.map((d) => ({ label: d.label, value: s.ratings[d.key], color: role.primary.includes(d.key) ? "var(--c1)" : role.secondary.includes(d.key) ? "var(--c8)" : "var(--unknown)", title: `${d.label}: ${s.ratings[d.key]}${role.primary.includes(d.key) ? " · primary for this role" : role.secondary.includes(d.key) ? " · secondary for this role" : ""}` })), { max: 20, labelW: 140, width: 460, rowH: 17 }),
        Charts.legend([{ label: "primary for role", color: "var(--c1)" }, { label: "secondary", color: "var(--c8)" }, { label: "not used", color: "var(--unknown)" }])));
    }
    grid.append(card("Fit for every role (1–20)", Charts.bar(Object.entries(s.roleFit).sort((a, b) => b[1] - a[1]).map(([r, v]) => ({ label: r, value: v, color: r === s.role ? "var(--c1)" : "var(--c8)" })), { max: 20, labelW: 190, width: 460, rowH: 17 })));
    grid.append(card("Personality (1–20)", Charts.bar(Object.entries(s.personality).map(([k, v]) => ({ label: label(k), value: v, color: "var(--c3)" })), { max: 20, labelW: 140, width: 460, rowH: 17 })));
    if (s.preferences) grid.append(card("Preferences (1–20)", UI.table([{ label: "Preference", get: (x) => x.label }, { label: "Importance", get: (x) => x.importance, num: true }], prefRows(s.preferences, "coaches"), { sortCol: 1, sortDir: -1 })));
    const asg = S.assignments.filter((a) => a.scoutId === s.id);
    if (asg.length) {
      const K = DATA.knowledge[id];
      const know = new Map(K ? K.players.map((e) => [e.playerId, e]) : []);
      view.append(wide(`Assignments → reports (${asg.length})`, UI.table([
        { label: "Player", get: (a) => DATA.idx.player.get(a.playerId).name, fmt: (v, a) => h("a", { href: `#fog/${id}/${a.playerId}` }, v) },
        { label: "Pos", get: (a) => DATA.idx.player.get(a.playerId).bestRole },
        { label: "Status", get: (a) => label(DATA.idx.player.get(a.playerId).status) },
        { label: "Weeks", get: (a) => a.weeks, num: true },
        { label: "Team's % scouted", get: (a) => (know.get(a.playerId) || {}).pctScouted ?? null, num: true, fmt: (v) => (v == null ? "—" : v + "%") },
        { label: "Verdict", get: (a) => (know.get(a.playerId) || {}).verdict || "—" },
        { label: "True overall", get: (a) => DATA.idx.player.get(a.playerId).overall, num: true },
      ], asg)));
    }
    const grades = ["Poor", "Average", "Good", "Great", "Elite"].map((gr, i) => ({ label: gr, value: S.staff.filter((x) => /scout|personnel/i.test(x.role) && x.scoutGrade === gr).length, color: PAL[i] }));
    view.append(wide("League-wide: scout grades (scouts and directors of player personnel)", Charts.bar(grades, { labelW: 80, width: 520 })));
  };
})();
