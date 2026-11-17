// League report viewer: shell (V3). Reads the JSON blocks embedded by build_viewer.py (or the C++
// report tool), draws the header and tabs, routes by URL hash and reports its status for the
// automated check. Each view is a function in VIEWS; V5 replaces the placeholders.
"use strict";

const DATA = { knowledge: {} };
const UI = {};
const VIEWS = {};

// ------------------------------------------------------------------ status (for check_viewer.py)
const statusEl = () => document.getElementById("status");
function setStatus(ok, message) {
  const s = statusEl();
  if (!s) return;
  if (s.dataset.ok === "0") return; // the first error wins
  s.dataset.ok = ok ? "1" : "0";
  s.textContent = message || "";
  if (!ok) { s.hidden = false; s.className = "error"; }
}
window.addEventListener("error", (e) => setStatus(false, "Error: " + (e.message || e.error)));

// ------------------------------------------------------------------ data
function loadData() {
  for (const el of document.querySelectorAll('script[type="application/json"][id^="data-"]')) {
    const name = el.id.slice(5);
    const doc = JSON.parse(el.textContent);
    if (name.startsWith("knowledge-")) DATA.knowledge[name.slice(10)] = doc;
    else DATA[name] = doc;
  }
  if (!DATA.league) throw new Error("No league data embedded in this page.");
  const idx = {};
  idx.team = new Map(DATA.league.teams.map((t) => [t.id, t]));
  idx.city = new Map(DATA.league.cities.map((c) => [c.id, c]));
  idx.player = new Map((DATA.players ? DATA.players.players : []).map((p) => [p.id, p]));
  idx.staff = new Map((DATA.staff ? DATA.staff.staff : []).map((s) => [s.id, s]));
  idx.division = new Map();
  DATA.league.conferences.forEach((c) => c.divisions.forEach((d, i) => idx.division.set(d.id, { ...d, conference: c, colourIndex: (c === DATA.league.conferences[0] ? 0 : 4) + i })));
  DATA.idx = idx;
}

// ------------------------------------------------------------------ small DOM helpers
function h(tag, attrs, ...kids) {
  const el = document.createElement(tag);
  for (const [k, v] of Object.entries(attrs || {})) {
    if (v == null || v === false) continue;
    if (k === "class") el.className = v;
    else if (k === "style") el.style.cssText = v;
    else if (k.startsWith("on")) el.addEventListener(k.slice(2), v);
    else el.setAttribute(k, v === true ? "" : v);
  }
  for (const kid of kids.flat(Infinity)) if (kid != null && kid !== false) el.append(kid instanceof Node ? kid : document.createTextNode(String(kid)));
  return el;
}
UI.h = h;
UI.card = (title, ...kids) => h("section", { class: "card" }, title ? h("h3", null, title) : null, ...kids);
UI.kv = (pairs) => h("dl", { class: "kv" }, pairs.flatMap(([k, v]) => [h("dt", null, k), h("dd", null, v)]));
UI.teamName = (id) => (DATA.idx.team.get(id) || { fullName: id }).fullName;
UI.divisionColour = (divisionId) => `var(--c${(DATA.idx.division.get(divisionId).colourIndex % 8) + 1})`;
UI.link = (hash, text) => h("a", { href: "#" + hash }, text);

// Sortable table. columns: [{label, get(row), num, fmt(value,row) -> string|Node, sort(row)}]
UI.table = function (columns, rows, opts = {}) {
  let sortCol = opts.sortCol ?? -1;
  let dir = opts.sortDir ?? 1;
  const tbody = h("tbody");
  const ths = columns.map((c, i) => h("th", { class: c.num ? "num" : null, onclick: () => { dir = sortCol === i ? -dir : (c.num ? -1 : 1); sortCol = i; render(); } }, c.label));
  function value(c, r) { return c.sort ? c.sort(r) : c.get(r); }
  function render() {
    ths.forEach((th, i) => { th.classList.toggle("sorted-asc", i === sortCol && dir === 1); th.classList.toggle("sorted-desc", i === sortCol && dir === -1); });
    const sorted = rows.slice();
    if (sortCol >= 0) {
      const c = columns[sortCol];
      sorted.sort((a, b) => {
        const x = value(c, a), y = value(c, b);
        if (x == null) return 1;
        if (y == null) return -1;
        return (x < y ? -1 : x > y ? 1 : 0) * dir;
      });
    }
    tbody.replaceChildren(...sorted.slice(0, opts.limit || sorted.length).map((r) => h("tr", null, columns.map((c) => {
      const v = c.get(r);
      return h("td", { class: c.num ? "num" : c.wrap ? "wrap" : null }, c.fmt ? c.fmt(v, r) : v ?? "");
    }))));
  }
  render();
  return h("div", { class: "tablewrap" }, h("table", { class: "data" }, h("thead", null, h("tr", null, ths)), tbody));
};

// ------------------------------------------------------------------ theme (per-viewer convenience only)
function applyTheme(mode) {
  const root = document.documentElement;
  if (mode === "auto") root.removeAttribute("data-theme"); else root.setAttribute("data-theme", mode);
  document.getElementById("theme").textContent = "Theme: " + mode;
}
function initTheme() {
  const modes = ["auto", "light", "dark"];
  let mode = "auto";
  try { mode = localStorage.getItem("viewer-theme") || "auto"; } catch (_) { /* storage blocked */ }
  if (!modes.includes(mode)) mode = "auto";
  applyTheme(mode);
  document.getElementById("theme").addEventListener("click", () => {
    mode = modes[(modes.indexOf(mode) + 1) % modes.length];
    applyTheme(mode);
    try { localStorage.setItem("viewer-theme", mode); } catch (_) { /* ignore */ }
  });
}

// ------------------------------------------------------------------ header, tabs, routing
const TABS = [
  ["league", "League"], ["schedule", "Schedule"], ["season", "Season"], ["team", "Team"], ["player", "Player"],
  ["draft", "Draft"], ["fog", "Fog"], ["development", "Development"], ["staff", "Staff"], ["charts", "Chart kit"],
];

function header() {
  const m = DATA.league.meta;
  document.getElementById("title").textContent = m.league + " — report viewer";
  document.title = m.league + " — report viewer";
  document.getElementById("meta").textContent =
    `Season ${m.season} · ${m.phase} · config ${m.config} · seed ${m.seed} · schema v${m.schemaVersion}`;
  document.getElementById("sample").hidden = !m.sample;
  const nav = document.getElementById("tabs");
  nav.replaceChildren(...TABS.map(([id, label]) => h("a", { href: "#" + id, "data-tab": id }, label)));
}

function route() {
  const [tab, ...args] = (location.hash.slice(1) || "league").split("/").map(decodeURIComponent);
  const id = VIEWS[tab] ? tab : "league";
  for (const a of document.querySelectorAll(".tabs a")) a.classList.toggle("active", a.dataset.tab === id);
  const view = document.getElementById("view");
  view.replaceChildren();
  try {
    VIEWS[id](view, args);
    setStatus(true, "rendered " + id);
  } catch (e) {
    view.append(h("p", { class: "error" }, "This view failed to draw: " + e.message));
    setStatus(false, "Error in view " + id + ": " + e.message);
    console.error(e);
  }
}

// ------------------------------------------------------------------ placeholder views (V5 replaces these)
function placeholder(title, question, sources, extra) {
  return (view) => {
    view.append(h("h2", null, title), h("p", { class: "lead" }, question));
    const counts = sources.map((s) => {
      const d = s === "knowledge" ? Object.keys(DATA.knowledge).length + " team files" : DATA[s] ? "loaded" : "missing";
      return [s + (s === "knowledge" ? "/" : ".json"), d];
    });
    view.append(h("div", { class: "grid" },
      h("section", { class: "card todo" }, h("h3", null, "View arrives in step V5"), UI.kv(counts)),
      extra ? extra() : null));
  };
}

VIEWS.league = placeholder("League", "Geography and alignment: do the divisions and travel make sense?", ["league"], () => {
  const rows = DATA.league.teams.map((t) => ({ t, c: DATA.idx.city.get(t.cityId) }));
  return UI.card("Teams (data plumbing check)", UI.table([
    { label: "Team", get: (r) => r.t.fullName },
    { label: "Division", get: (r) => DATA.idx.division.get(r.t.divisionId).name },
    { label: "Founded", get: (r) => r.t.founded, num: true },
    { label: "Stadium", get: (r) => r.t.stadium.name },
    { label: "Roof", get: (r) => r.t.stadium.roof },
    { label: "Capacity", get: (r) => r.t.stadium.capacity, num: true, fmt: (v) => v.toLocaleString("en-US") },
    { label: "Altitude m", get: (r) => r.c.altitudeM, num: true },
    { label: "Market", get: (r) => r.c.market, num: true },
  ], rows));
});
VIEWS.schedule = placeholder("Schedule", "16 games and a bye for every team, and no back-to-back trips across the Atlantic.", ["schedule", "league"]);
VIEWS.season = placeholder("Season", "Standings, the 12-team bracket, and which tiebreaker decided each seed.", ["season", "schedule"]);
VIEWS.team = placeholder("Team", "Does a roster look like a real team?", ["players", "staff", "league"]);
VIEWS.player = placeholder("Player", "Does the player card read like a real player?", ["players"]);
VIEWS.draft = placeholder("Draft", "Class spread, and where the public board and a director's board disagree.", ["players", "boards", "knowledge"]);
VIEWS.fog = placeholder("Fog", "True ratings against what a chosen team believes. Better scouts should give tighter, truer bands.", ["players", "knowledge", "staff"]);
VIEWS.development = placeholder("Development", "Do growth and decline look realistic over 10 seasons?", ["development"]);
VIEWS.staff = placeholder("Staff", "Staff ratings, role fit and scouting assignments.", ["staff"]);

// ------------------------------------------------------------------ chart kit (V4 gallery)
// Every chart helper drawn once from the embedded data, so the helpers can be judged before V5.
VIEWS.charts = (view) => {
  view.append(h("h2", null, "Chart kit"), h("p", { class: "lead" },
    "Each chart helper drawn once from the loaded data. The real views in step V5 are built from these pieces. Hover a mark for its value."));
  const grid = h("div", { class: "grid charts" });
  view.append(grid);
  const L = DATA.league;

  // mapPoints: cities by division, rival links
  const points = L.teams.map((t) => { const c = DATA.idx.city.get(t.cityId); return { id: t.id, lat: c.lat, lon: c.lon, label: t.abbrev, color: UI.divisionColour(t.divisionId), title: `${t.fullName} · ${c.name}, ${c.country} · ${c.altitudeM} m` }; });
  const links = L.teams.filter((t) => t.id < t.rivalId || DATA.idx.team.get(t.rivalId).rivalId !== t.id).map((t) => [t.id, t.rivalId, { title: `${t.fullName} ↔ ${UI.teamName(t.rivalId)}` }]);
  const divs = L.conferences.flatMap((c) => c.divisions.map((d) => ({ label: `${c.name} ${d.name}`, color: UI.divisionColour(d.id) })));
  grid.append(h("section", { class: "card", style: "grid-column: 1 / -1" }, h("h3", null, "mapPoints — cities by division, dashed lines = rivals"), Charts.mapPoints(points, { links, width: 1100, height: 440 }), Charts.legend(divs)));

  // bar: team strength
  if (DATA.season) {
    // The real export's strength is "mean starter overall - 75"; the sample's is the top-22 average.
    const offset = DATA.league.meta.sample ? 0 : 75;
    const items = Object.entries(DATA.season.teamStrength).sort((a, b) => b[1] - a[1]).slice(0, 12)
      .map(([id, v]) => ({ label: UI.teamName(id), value: Math.round((v + offset) * 10) / 10, color: UI.divisionColour(DATA.idx.team.get(id).divisionId) }));
    grid.append(UI.card("bar — strongest 12 teams", Charts.bar(items, { min: 60, xLabel: "mean overall of the starters" })));
  }

  // histogram: draft class overall
  if (DATA.players) {
    const draft = DATA.players.players.filter((p) => p.status === "draft_prospect").map((p) => p.overall);
    const mean = draft.reduce((a, b) => a + b, 0) / draft.length;
    grid.append(UI.card("histogram — draft class overall", Charts.histogram(draft, { bins: 18, xLabel: "true overall", markers: [{ x: mean, label: `mean ${mean.toFixed(1)}` }] })));
  }

  // line: development curves + guardrail
  if (DATA.development) {
    const D = DATA.development;
    const sample = D.tracked.filter((t) => !t.guardrail).slice(0, 8);
    const palette = ["var(--c1)", "var(--c2)", "var(--c3)", "var(--c4)", "var(--c5)", "var(--c6)", "var(--c7)", "var(--c8)"];
    const series = sample.map((t, i) => ({ name: `${t.name} (${t.group}, ${t.developmentArchetype})`, points: t.years.filter((y) => y.overall != null).map((y) => [y.age, y.overall]), color: palette[i], dots: true }));
    grid.append(UI.card("line — 8 players' overall by age (10-season soak)", Charts.line(series, { xLabel: "age", yLabel: "overall" })));
    const g = D.tracked.find((t) => t.guardrail);
    if (g) grid.append(UI.card("line — early-decline guardrail (99-acceleration rookie)",
      Charts.line([{ name: "acceleration", points: g.years.map((y) => [y.age, y.acceleration]), color: "var(--c2)", dots: true, width: 2 }],
        { xLabel: "age", yLabel: "acceleration", yMin: 85, yMax: 100, refLines: [{ y: 97, label: "must be ≥ 97 at 26" }] })));
  }

  // band: one pro as seen by the first team with full fog detail
  const fullTeam = Object.values(DATA.knowledge).find((k) => k.detail === "full");
  if (fullTeam && DATA.players) {
    const e = fullTeam.players.find((x) => x.bands && Object.keys(x.bands).length > 8 && x.pctScouted < 70 && DATA.idx.player.get(x.playerId).teamId !== fullTeam.teamId);
    if (e) {
      const p = DATA.idx.player.get(e.playerId);
      const groupKeys = DATA.players.ratingDefs.filter((r) => !r.derived && (r.group === "physical" || r.group === "mental")).map((r) => r.key);
      const items = groupKeys.map((k) => ({ label: k.replace(/_/g, " "), lo: e.bands[k]?.[0] ?? null, hi: e.bands[k]?.[1] ?? null, marker: p.ratings[k] }));
      grid.append(UI.card(`band — ${p.name} (${p.position}, ${UI.teamName(p.teamId)}) as ${UI.teamName(fullTeam.teamId)} see him · ${e.pctScouted}% scouted`,
        Charts.band(items), h("p", { class: "lead" }, "Bar = the team's band, dot = true value (red when outside the band), dotted line = ??? (not scouted yet).")));
    }
  }

  // heatGrid: schedule for one division
  if (DATA.schedule) {
    const S = DATA.schedule;
    // Prefer a division with an overseas team (shows transatlantic trips); otherwise the first one.
    const allDivs = L.conferences.flatMap((c) => c.divisions);
    const overseas = (d) => d.teams.some((t) => S.games.some((g) => g.transatlantic && (g.home === t || g.away === t)));
    const div = allDivs.find(overseas) || allDivs[0];
    const weeks = Array.from({ length: S.weeks }, (_, i) => i + 1);
    const cell = (ri, ci) => {
      const t = div.teams[ri], w = weeks[ci];
      if (S.byes[t] === w) return { fill: "var(--unknown)", text: "bye", title: "bye week" };
      const g = S.games.find((x) => x.week === w && (x.home === t || x.away === t));
      if (!g) return null;
      const home = g.home === t, opp = home ? g.away : g.home;
      return { fill: g.transatlantic ? "var(--c2)" : home ? "var(--c1)" : "var(--grid)", text: opp, textColor: g.transatlantic || home ? "#fff" : null,
        title: `Week ${w}: ${home ? "home vs" : "at"} ${UI.teamName(opp)} · ${g.travelKm.toLocaleString("en-US")} km · ${g.travelTier}${g.transatlantic ? " · transatlantic" : ""}` };
    };
    grid.append(h("section", { class: "card", style: "grid-column: 1 / -1" }, h("h3", null, `heatGrid — ${div.name} division schedule`),
      h("div", { class: "tablewrap" }, Charts.heatGrid(div.teams.map(UI.teamName), weeks.map(String), cell, { labelW: 130, cellW: 40 })),
      Charts.legend([{ label: "home", color: "var(--c1)" }, { label: "away", color: "var(--grid)" }, { label: "transatlantic game", color: "var(--c2)" }, { label: "bye", color: "var(--unknown)" }])));
  }
};

// ------------------------------------------------------------------ boot
function boot() {
  try {
    initTheme();
    loadData();
    header();
    window.addEventListener("hashchange", route);
    route();
  } catch (e) {
    document.getElementById("view").append(h("p", { class: "error" }, "The viewer could not start: " + e.message));
    setStatus(false, "Boot error: " + e.message);
    console.error(e);
  }
}
document.addEventListener("DOMContentLoaded", boot);
