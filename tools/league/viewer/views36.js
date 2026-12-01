// Report viewer: Topics 3-6 views (franchise run, json/franchise*.json). Loaded after views.js; uses the
// globals from viewer.js (DATA, VIEWS, TABS, UI, h) and charts.js (Charts). Each milestone adds a view.
(() => {
  const F = () => DATA.franchise;
  const col = (doc, key, name) => doc[key + "Columns"].indexOf(name);
  const person = (id) => {
    const f = F();
    const r = f && f.people[id];
    if (!r) return { id, name: id || "—", group: "", position: "", age: "", overall: "", teamId: "", status: "" };
    const c = f.peopleColumns;
    const o = { id };
    c.forEach((k, i) => (o[k] = r[i]));
    return o;
  };
  const teamName = (id) => (id ? UI.teamName(id) : "—");
  const select = (options, value, onchange) =>
    h("select", { onchange: (e) => onchange(e.target.value) }, options.map((o) => h("option", { value: o.value, selected: o.value === value ? true : null }, o.label)));
  const control = (label, el) => h("label", { class: "control" }, label + " ", el);
  const card = (title, ...kids) => UI.card(title, ...kids);
  const wide = (title, ...kids) => h("section", { class: "card span" }, title ? h("h3", null, title) : null, ...kids);
  const intro = (view, title, question) => view.append(h("h2", null, title), h("p", { class: "lead" }, question));
  const need = (view, name) => {
    if (DATA[name]) return true;
    view.append(h("p", { class: "error" }, "This view needs " + name + ".json — run league.exe with --franchise-years 1 or more."));
    return false;
  };
  const teamOptions = () => DATA.league.teams.map((t) => ({ value: t.id, label: t.fullName }));
  const label = (k) => (k || "").replace(/_/g, " ");
  window.F36 = { F, col, person, teamName, select, control, card, wide, intro, need, teamOptions, label };

  // ---------------------------------------------------------------- Roster moves (MG16)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["moves", "Roster moves"]);
  VIEWS.moves = (view, args) => {
    intro(view, "Roster moves", "Do the rosters behave like a pro league's? 90 in the offseason, 53 after the cut-down, practice squads, waivers, IR and the transaction log.");
    if (!need(view, "franchise")) return;
    const f = F();
    const team = args[0] && DATA.idx.team.get(args[0]) ? args[0] : DATA.league.teams[0].id;
    const kinds = [...new Set(f.transactions.map((t) => t[2]))].filter((k) => k !== "event").sort();
    const kind = args[1] && kinds.includes(args[1]) ? args[1] : "all";
    view.append(h("div", { class: "controls" },
      control("Team", select(teamOptions(), team, (v) => (location.hash = "moves/" + v + "/" + kind))),
      control("Move", select([{ value: "all", label: "every move" }, ...kinds.map((k) => ({ value: k, label: label(k) }))], kind, (v) => (location.hash = "moves/" + team + "/" + v)))));
    const t = f.teams.find((x) => x.id === team);
    const grid = h("div", { class: "grid" });
    view.append(grid);
    const rows = (ids) => ids.map((id) => person(id));
    const pcols = [
      { label: "Player", get: (p) => p.name }, { label: "Pos", get: (p) => p.position }, { label: "Age", get: (p) => p.age, num: true },
      { label: "Ovr", get: (p) => p.overall, num: true },
      { label: "Service (accrued)", get: (p) => (f.service[p.id] ? f.service[p.id][0] : 0), num: true }];
    grid.append(card(`Active roster (${t.active.length})`, UI.table(pcols, rows(t.active), { sortCol: 3, sortDir: -1 })));
    grid.append(card(`Practice squad (${t.practiceSquad.length})`, UI.table([...pcols,
      { label: "Protected", get: (p) => (t.practiceSquad.find((x) => x[0] === p.id)[1] ? "yes" : "") },
      { label: "Intl slot", get: (p) => (t.practiceSquad.find((x) => x[0] === p.id)[2] ? "yes" : "") }], rows(t.practiceSquad.map((x) => x[0])), { sortCol: 3, sortDir: -1 })));
    grid.append(card(`Reserve lists (${t.reserve.length})`, UI.table([...pcols.slice(0, 4),
      { label: "List", get: (p) => label(t.reserve.find((x) => x[0] === p.id)[1]) },
      { label: "Return?", get: (p) => (t.reserve.find((x) => x[0] === p.id)[2] ? "designated" : "") }], rows(t.reserve.map((x) => x[0])))));
    // league-wide counts by kind
    const byKind = {};
    f.transactions.forEach((x) => { if (x[2] !== "event") byKind[x[2]] = (byKind[x[2]] || 0) + 1; });
    grid.append(card("League-wide moves by kind", Charts.bar(Object.entries(byKind).sort((a, b) => b[1] - a[1]).slice(0, 16).map(([k, v]) => ({ label: label(k), value: v })), { labelW: 170, width: 460, rowH: 16 })));
    const mine = f.transactions.filter((x) => (x[1] === team || x[5] === team) && x[2] !== "event" && (kind === "all" || x[2] === kind));
    const shown = mine.slice(-600).reverse();
    view.append(wide(`Transaction log — ${teamName(team)} (${mine.length} moves${mine.length > shown.length ? ", latest 600 shown" : ""})`, UI.table([
      { label: "Date", get: (x) => x[0] }, { label: "Move", get: (x) => label(x[2]) },
      { label: "Player", get: (x) => (x[3] ? person(x[3]).name : "") }, { label: "Pos", get: (x) => (x[3] ? person(x[3]).position : "") },
      { label: "Detail", get: (x) => x[4] + (x[5] && x[5] !== team ? " (" + x[5] + ")" : x[5] === team && x[1] !== team ? " (from " + x[1] + ")" : "") }], shown)));
  };

  // ---------------------------------------------------------------- Depth chart and tags (MG17)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["depth", "Depth chart"]);
  VIEWS.depth = (view, args) => {
    intro(view, "Depth chart and tags", "Does each team line up sensibly in every package? Grades: the truth / what the team's coordinator sees. Tags are public promises and messages.");
    if (!need(view, "franchise")) return;
    const f = F();
    const team = args[0] && DATA.idx.team.get(args[0]) ? args[0] : DATA.league.teams[0].id;
    const t = f.teams.find((x) => x.id === team);
    const pks = t.packages || f.packages; // the team's own packages: its schemes' shares and slot roles (MG24)
    const pkgId = args[1] && pks.some((p) => p.id === args[1]) ? args[1] : pks[0].id;
    view.append(h("div", { class: "controls" },
      control("Team", select(teamOptions(), team, (v) => (location.hash = "depth/" + v + "/" + pkgId))),
      control("Package", select(pks.map((p) => ({ value: p.id, label: p.label + (p.side === "special" ? "" : ` (${Math.round(p.share * 100)} %)`) })), pkgId, (v) => (location.hash = "depth/" + team + "/" + v)))));
    if (t.schemes) view.append(h("p", { class: "note" }, `Schemes: offence ${t.schemes.offence}, defence ${t.schemes.defence}, coverage ${t.schemes.coverage} (see the Game plan tab).`));
    const pk = pks.find((p) => p.id === pkgId);
    const chart = (t.depth || {})[pkgId] || {};
    const tagLabel = (id) => { const tg = f.tags[id]; const d = tg && f.tagDefs.find((x) => x.id === tg); return d ? d.label : ""; };
    const cell = (e, first) => (e ? `${person(e[0]).name}${first ? ` (${e[1]} / ${e[2]})` : ""}${tagLabel(e[0]) ? " · " + tagLabel(e[0]) : ""}` : "—");
    view.append(wide(`${pk.label} — ${teamName(team)}`, UI.table([
      { label: "Slot", get: (s) => s[0] }, { label: "Role", get: (s) => s[1] },
      { label: "Starter (true / staff grade)", get: (s) => cell((chart[s[0]] || [])[0], true) },
      { label: "Staff error", get: (s) => { const e = (chart[s[0]] || [])[0]; return e ? (e[2] - e[1]).toFixed(1) : ""; }, num: true },
      { label: "2nd", get: (s) => cell((chart[s[0]] || [])[1]) }, { label: "3rd", get: (s) => cell((chart[s[0]] || [])[2]) }], pk.slots)));
    const grid = h("div", { class: "grid" });
    view.append(grid);
    const mine = Object.keys(f.tags).filter((id) => person(id).teamId === team);
    grid.append(card(`Public tags — ${teamName(team)} (${mine.length})`, UI.table([
      { label: "Player", get: (id) => person(id).name }, { label: "Pos", get: (id) => person(id).position }, { label: "Ovr", get: (id) => person(id).overall, num: true },
      { label: "Tag", get: (id) => tagLabel(id) }], mine)));
    grid.append(card("How other teams react to a tag", UI.table([
      { label: "Tag", get: (d) => d.label }, { label: "Promise", get: (d) => d.promise }, { label: "Price ×", get: (d) => d.ask, num: true },
      { label: "Calls ×", get: (d) => d.offerRate, num: true }, { label: "Mood", get: (d) => d.mood, num: true }], f.tagDefs)));
    grid.append(card("Broken promises", UI.kv([["Credibility cost so far", String(t.brokenPromises || 0)], ["Overrides", Object.keys(t.depthOverrides || {}).length ? Object.entries(t.depthOverrides).map(([k, v]) => k + " → " + person(v).name).join("; ") : "none"]])));
  };
  // ---------------------------------------------------------------- Cap and contracts (MG18)
  const money = (m) => (m == null ? "—" : (m < 0 ? "-" : "") + "$" + (Math.abs(m) / 1e6).toFixed(2) + "M");
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["cap", "Cap"]);
  VIEWS.cap = (view, args) => {
    intro(view, "Contracts and the cap", "Do the books look like a pro team's? Cap use, dead money and how contracts are built — the true books, and what other teams can see.");
    if (!need(view, "franchise-cap")) return;
    const C = DATA["franchise-cap"];
    const team = args[0] && DATA.idx.team.get(args[0]) ? args[0] : DATA.league.teams[0].id;
    const viewMode = args[1] === "public" ? "public" : "true";
    const pid = args[2];
    view.append(h("div", { class: "controls" },
      control("Team", select(teamOptions(), team, (v) => (location.hash = `cap/${v}/${viewMode}`))),
      control("Books", select([{ value: "true", label: "true books (the team's own)" }, { value: "public", label: "what other teams see" }], viewMode, (v) => (location.hash = `cap/${team}/${v}`)))));
    const s = C.capSeason;
    const t = C.teams.find((x) => x.id === team);
    const b = t.books[String(s)];
    const grid = h("div", { class: "grid" });
    view.append(grid);
    grid.append(card(`Books ${s} — ${teamName(team)}${t.top51 ? " (offseason: top 51 count)" : ""}`, UI.kv([
      ["Cap", money(b.cap)], ["Rollover in", money(b.rollover)], ["Used", money(b.used)], ["Room", money(b.cap + b.rollover - b.used)],
      ["Dead money", money(b.dead)], ["Incentive settlements", money(b.adjustments)], ["Cash spent", money(b.cash)], ["Cap model", C.capModel]])));
    const seasons = [s, s + 1, s + 2, s + 3];
    grid.append(card("Committed by season", Charts.bar(seasons.map((y) => ({ label: String(y), value: Math.round(t.books[String(y)].used / 1e5) / 10 })), { labelW: 60, width: 460, rowH: 20 }),
      h("p", { class: "note" }, "$M counted against each season's cap today (contracts, dead money, adjustments).")));
    const mine = Object.entries(C.contracts).filter(([, c]) => c.teamId === team);
    const yc = C.contractYearColumns;
    const hitOf = (c, y) => {
      if (viewMode === "public") { const r = c.public.years.find((x) => x[0] === y); return r ? r[1] : null; }
      const r = c.years.find((x) => x[0] === y); return r ? r[yc.indexOf("capHit")] : null;
    };
    mine.sort((a, b2) => (hitOf(b2[1], s) || 0) - (hitOf(a[1], s) || 0));
    view.append(wide(`Contracts — ${viewMode === "public" ? "as other teams see them (incentives hidden, guarantee from the agent's headline)" : "true books"} (${mine.length})`, UI.table([
      { label: "Player", get: ([id]) => h("a", { href: `#cap/${team}/${viewMode}/${id}` }, person(id).name) }, { label: "Pos", get: ([id]) => person(id).position },
      { label: "Age", get: ([id]) => person(id).age, num: true }, { label: "Kind", get: ([, c]) => c.kind },
      ...seasons.map((y) => ({ label: String(y), get: ([, c]) => money(hitOf(c, y)), sort: ([, c]) => hitOf(c, y) || 0, num: true })),
      { label: "APY", get: ([, c]) => money(c.apy), sort: ([, c]) => c.apy, num: true },
      { label: "Guaranteed", get: ([, c]) => money(viewMode === "public" ? c.public.guaranteedHeadline : c.guaranteedTotal), sort: ([, c]) => c.guaranteedTotal, num: true }], mine)));
    if (pid && C.contracts[pid]) {
      const c = C.contracts[pid];
      view.append(wide(`Contract detail — ${person(pid).name} (${c.kind}, signed ${c.signed})`, UI.table([
        { label: "Season", get: (r) => r[0] + (r[yc.indexOf("void")] ? " (void)" : r[yc.indexOf("option")] ? " (option)" : "") },
        { label: "Base", get: (r) => money(r[1]), num: true }, { label: "Proration", get: (r) => money(r[2]), num: true },
        { label: "Roster / workout", get: (r) => money(r[3] + r[4]), num: true }, { label: "LTBE", get: (r) => money(r[5]), num: true },
        { label: "NLTBE", get: (r) => money(r[6]), num: true }, { label: "Cap hit", get: (r) => money(r[7]), num: true },
        { label: "Guaranteed", get: (r) => `${money(r[8])} (${r[9]})`, num: true }], viewMode === "public" ? c.years.map((r) => r.map((x, i) => (i === 5 || i === 6 ? null : x))) : c.years),
        UI.kv([["Total value", money(c.value)], ["APY", money(c.apy)], ["Bonuses", c.bonuses.map((x) => `${x[0]} ${money(x[1])} over ${x[3]} yr from ${x[2]}`).join(", ") || "none"],
          ["Already charged (accelerated / past)", money(c.accelerated)], ["Veteran benefit", c.vetBenefit ? "yes" : "no"],
          ["Draft", c.draftRound ? `round ${c.draftRound}, pick ${c.draftPick}${c.fifthYearOption ? " · 5th-year option" : ""}` : "—"], ["Escalator level", String(c.ppeLevel || 0)]])));
    }
    view.append(wide("Dead money", UI.table([{ label: "Season", get: (d) => d[0], num: true }, { label: "Date", get: (d) => d[1] }, { label: "Player", get: (d) => person(d[2]).name },
      { label: "Why", get: (d) => d[3] }, { label: "Amount", get: (d) => money(d[4]), sort: (d) => d[4], num: true }], t.dead)));
  };
  // ---------------------------------------------------------------- Draft room replay (MG19)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["draftroom", "Draft room"]);
  VIEWS.draftroom = (view, args) => {
    intro(view, "Draft room", "How did each draft go? Pick by pick with the consensus rank, the drafting team's own board and the truth (hindsight); class strength by position; trades and the picks teams still own.");
    if (!need(view, "franchise-draft")) return;
    const D = DATA["franchise-draft"];
    if (!D.drafts.length) { view.append(h("p", null, "No draft has been held in this run yet.")); return; }
    const years = D.drafts.map((d) => d.year);
    const year = years.includes(Number(args[0])) ? Number(args[0]) : years[years.length - 1];
    const round = Math.max(1, Math.min(7, Number(args[1]) || 1));
    view.append(h("div", { class: "controls" },
      control("Draft", select(years.map((y) => ({ value: String(y), label: String(y) })), String(year), (v) => (location.hash = `draftroom/${v}/${round}`))),
      control("Round", select([1, 2, 3, 4, 5, 6, 7].map((r) => ({ value: String(r), label: "Round " + r })), String(round), (v) => (location.hash = `draftroom/${year}/${v}`)))));
    const levels = ["barren", "weak", "normal", "deep", "elite"];
    const cs = D.classStrength;
    const groups = Object.keys(Object.values(cs)[0].truth);
    const tag = (l) => h("span", { class: "badge " + (l === "elite" || l === "deep" ? "ok" : l === "weak" || l === "barren" ? "bad" : "") }, l === "normal" ? "·" : l);
    view.append(wide("Class strength by position — hidden truth / pundits (before the draft)", UI.table([
      { label: "Draft", get: ([y]) => y }, { label: "Class", get: ([, c]) => c.class },
      ...groups.map((g) => ({ label: g, get: ([, c]) => h("span", null, tag(c.truth[g]), " / ", tag(c.pundits[g])) }))], Object.entries(cs)),
      h("p", { class: "note" }, "Truth / pundits. Pundits read the public board; they can be wrong. Barren and weak groups get fewer of the top talent slots, deep and elite more.")));
    const d = D.drafts.find((x) => x.year === year);
    const c = D.pickColumns, ix = (k) => c.indexOf(k);
    const rows = d.picks.filter((p) => p[ix("round")] === round);
    view.append(wide(`${year} draft — round ${round}`, UI.table([
      { label: "Pick", get: (p) => p[ix("number")], num: true }, { label: "Team", get: (p) => teamName(p[ix("team")]) },
      { label: "Player", get: (p) => person(p[ix("playerId")]).name }, { label: "Pos", get: (p) => person(p[ix("playerId")]).position },
      { label: "Consensus", get: (p) => p[ix("consensusRank")], num: true }, { label: "Team board", get: (p) => p[ix("boardRank")], num: true },
      { label: "True", get: (p) => p[ix("trueRank")], num: true },
      { label: "Steal (+) / reach (−)", get: (p) => p[ix("number")] - p[ix("trueRank")], num: true }, { label: "Note", get: (p) => p[ix("note")] }], rows)));
    const grid = h("div", { class: "grid" });
    view.append(grid);
    grid.append(card(`Draft-day trades (${D.trades.length})`, UI.table([
      { label: "Date", get: (t) => t.date }, { label: "Moved up", get: (t) => t.to }, { label: "From", get: (t) => t.from },
      { label: "Gave", get: (t) => `${t.gave.join(", ")} (${t.valueGiven})` }, { label: "Got", get: (t) => `${t.got.join(", ")} (${t.valueGot})` }], D.trades)));
    const team = DATA.league.teams[0].id;
    grid.append(card("Picks owned (future drafts)", UI.table([
      { label: "Pick", get: (p) => p.id }, { label: "Owner", get: (p) => p.owner }, { label: "Value", get: (p) => p.value, num: true },
      { label: "Notes", get: (p) => (p.comp ? p.reason : "") + (p.condition ? " · condition: " + p.condition.text : "") }], D.picks.filter((p) => p.owner !== p.original || p.comp))));
    grid.append(card("GM philosophies (1–20)", UI.table([
      { label: "Team", get: ([id]) => teamName(id) }, ...["win_now", "analytics", "ruthless", "aggressive", "trades_picks", "fa_spender"].map((k) => ({ label: label(k), get: ([, p]) => p.scales[k], num: true })),
      { label: "Labels", get: ([, p]) => p.labels.join(", ") || "Balanced" }], Object.entries(D.philosophies))));
    void team; void levels;
  };
  // ---------------------------------------------------------------- Front office (MG20)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["frontoffice", "Front office"]);
  VIEWS.frontoffice = (view, args) => {
    intro(view, "Front office", "How does the league see each front office? Reputation tags (earned from what teams do), credibility, promises, holdouts and how contract talks went.");
    if (!need(view, "franchise")) return;
    const f = F();
    const defs = new Map((f.reputationDefs || []).map((d) => [d.id, d]));
    const team = args[0] && DATA.idx.team.get(args[0]) ? args[0] : DATA.league.teams[0].id;
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "frontoffice/" + v)))));
    view.append(wide("Reputation across the league", UI.table([
      { label: "Team", get: ([id]) => teamName(id) }, { label: "Credibility", get: ([, x]) => x.credibility, num: true },
      { label: "Reputation tags", get: ([, x]) => x.tags.map((t) => (defs.get(t) || { label: t }).label).join(", ") || "—" }], Object.entries(f.frontOffice || {}), { sortCol: 1, sortDir: -1 })));
    const grid = h("div", { class: "grid" });
    view.append(grid);
    const pats = (f.frontOffice[team] || { patterns: {} }).patterns;
    const seasons = Object.keys(pats);
    grid.append(card(`What ${teamName(team)} did (counts per season)`, UI.table([
      { label: "Pattern", get: (d) => d.label }, ...seasons.map((s) => ({ label: s, get: (d) => (pats[s][d.id] || 0), num: true })),
      { label: "Tag at", get: (d) => d.threshold, num: true }], f.reputationDefs || [])));
    grid.append(card("Promises", UI.table([
      { label: "Player", get: (p) => person(p[1]).name }, { label: "Promise", get: (p) => p[2] }, { label: "Made", get: (p) => p[3] },
      { label: "Due", get: (p) => p[4], num: true }, { label: "Outcome", get: (p) => (!p[5] ? "open" : p[6] ? "kept" : "broken") }], (f.promises || []).filter((p) => p[0] === team))));
    const talks = f.transactions.filter((x) => x[1] === team && ["negotiation", "extension", "holdout", "hold_in", "holdout_over", "reputation"].includes(x[2])).slice(-300).reverse();
    view.append(wide(`Talks, extensions and holdouts — ${teamName(team)}`, UI.table([
      { label: "Date", get: (x) => x[0] }, { label: "What", get: (x) => label(x[2]) }, { label: "Player", get: (x) => (x[3] ? person(x[3]).name : "") },
      { label: "Detail", get: (x) => x[4] }], talks)));
  };
  // ---------------------------------------------------------------- Big board (all positions, live what-if)
  // Rob, 2026-11-17: one combined board for the selected class, a position-mix strip, and live shift edits
  // with a copyable JSON snippet. MG22B: shifts per role as well as per group; each prospect is valued at
  // his best role after shifts. Viewer only: nothing writes to the data files.
  const GROUP_COLOURS = ["var(--c1)", "var(--c2)", "var(--c3)", "var(--c4)", "var(--c5)", "var(--c6)", "var(--c7)", "var(--c8)"];
  function bigBoard(view) {
    const D = DATA["franchise-draft"];
    const G = DATA.players ? DATA.players.groups : {};
    const roleGradesOf = (p) => Object.fromEntries(((G[p.group] && G[p.group].roles) || []).filter((r) => p.roleOverall && r in p.roleOverall).map((r) => [r, p.roleOverall[r]]));
    const classes = {};
    if (DATA.players) classes["snapshot"] = DATA.players.players.filter((p) => p.status === "draft_prospect").map((p) => ({ id: p.id, name: p.name, group: p.group, role: p.bestRole, overall: p.overall, potential: p.development ? p.development.overallPotential : p.overall, roleGrades: roleGradesOf(p) }));
    if (D && D.classes) {
      const c = D.classColumns;
      for (const [y, rows] of Object.entries(D.classes)) classes["franchise " + y] = rows.map((r) => Object.fromEntries(c.map((k, i) => [k, r[i]])));
    }
    const keys = Object.keys(classes);
    if (!keys.length) return;
    const model = (D && D.boardModel) || { groupShares: {}, shifts: Object.fromEntries(Object.entries(G).map(([g, x]) => [g, x.draftValueShift || 0])), scarcityPoints: 3 };
    const modelRoles = model.roleShifts || Object.fromEntries(Object.entries(G).map(([g, x]) => [g, Object.fromEntries((x.roles || []).map((r) => [r, (x.roleDraftShift || {})[r] || 0]))]));
    const groups = Object.keys(model.shifts);
    const colour = (g) => GROUP_COLOURS[groups.indexOf(g) % GROUP_COLOURS.length];
    const state = { cls: keys[0], show: 100, shifts: { ...model.shifts }, roles: JSON.parse(JSON.stringify(modelRoles)) };
    const box = h("section", { class: "card span" });
    view.append(box);
    // the role a prospect is valued at: max over the group's roles of 0.6 x (grade - best grade) + role shift
    function valuedAs(p) {
      const rs = state.roles[p.group] || {};
      const grades = p.roleGrades && Object.keys(p.roleGrades).length ? p.roleGrades : { [p.role]: p.overall };
      const top = Math.max(...Object.values(grades));
      let best = { role: p.role, shift: rs[p.role] || 0, adj: -1e9 };
      for (const [r, gr] of Object.entries(grades)) {
        const adj = 0.6 * (gr - top) + (rs[r] || 0);
        if (adj > best.adj + 1e-9) best = { role: r, shift: rs[r] || 0, adj };
      }
      return best;
    }
    function draw() {
      box.replaceChildren();
      const list = classes[state.cls];
      const va = new Map(list.map((p) => [p.id, valuedAs(p)]));
      const base = (p) => 0.6 * p.overall + 0.4 * p.potential;
      const shifted = (p) => base(p) + state.shifts[p.group] + va.get(p.id).adj;
      // scarcity: how many of the group are in the top 64 by shifted value, against the group's share
      const pre = list.slice().sort((a, b) => shifted(b) - shifted(a));
      const top64 = {};
      pre.slice(0, 64).forEach((p) => (top64[p.group] = (top64[p.group] || 0) + 1));
      const sumShares = Object.values(model.groupShares).reduce((a, b) => a + b, 0) || 1;
      const scarcity = (g) => {
        const exp = (64 * (model.groupShares[g] || 0)) / sumShares;
        return exp > 0 ? Math.max(-0.5, Math.min(0.8, (exp - (top64[g] || 0)) / exp)) * model.scarcityPoints : 0;
      };
      const final = (p) => shifted(p) + scarcity(p.group);
      const ranked = list.slice().sort((a, b) => final(b) - final(a));
      const noShift = list.slice().sort((a, b) => base(b) - base(a));
      const rankNoShift = new Map(noShift.map((p, i) => [p.id, i + 1]));
      const posRank = {};
      const pr = new Map();
      ranked.forEach((p) => { posRank[p.group] = (posRank[p.group] || 0) + 1; pr.set(p.id, p.group + posRank[p.group]); });
      box.append(h("h3", null, "Big board — every position together"));
      box.append(h("div", { class: "controls" },
        control("Class", select(keys.map((k) => ({ value: k, label: k })), state.cls, (v) => { state.cls = v; draw(); })),
        control("Show", select([{ value: "100", label: "top 100" }, { value: "256", label: "top 256" }], String(state.show), (v) => { state.show = Number(v); draw(); }))));
      // live shift inputs: one row per group (group shift, then each role's shift on top)
      const num = (value, set) => h("input", { type: "number", step: "0.5", value: String(value), style: "width:4.2em", onchange: (e) => { set(Number(e.target.value) || 0); draw(); } });
      box.append(h("p", { class: "note" }, "Shifts (edit to re-rank; data values shown first). Group shift, then each role's shift added to it:"));
      for (const g of groups) {
        const roles = Object.keys(state.roles[g] || {});
        box.append(h("div", { class: "controls" },
          h("label", { class: "control" }, h("span", { class: "swatch", style: `--a:${colour(g)};--b:${colour(g)}` }), h("b", null, g + " "), num(state.shifts[g], (v) => (state.shifts[g] = v))),
          ...roles.map((r) => h("label", { class: "control" }, r + " ", num(state.roles[g][r], (v) => (state.roles[g][r] = v))))));
      }
      const changedG = Object.fromEntries(groups.filter((g) => state.shifts[g] !== model.shifts[g]).map((g) => [g, state.shifts[g]]));
      const changedR = {};
      for (const g of groups)
        for (const r of Object.keys(state.roles[g] || {}))
          if (state.roles[g][r] !== ((modelRoles[g] || {})[r] || 0)) (changedR[g] = changedR[g] || {})[r] = state.roles[g][r];
      const snippet = {};
      if (Object.keys(changedG).length) snippet.draftValueShift = changedG;
      if (Object.keys(changedR).length) snippet.roleDraftShift = changedR;
      box.append(h("pre", { class: "note" }, Object.keys(snippet).length ? "positions.json edits (per group): " + JSON.stringify(snippet) : "No edits yet."));
      // position mix strip
      const cuts = [10, 32, 64, 100];
      box.append(UI.table([{ label: "Group", get: (g) => g }, ...cuts.map((c) => ({ label: "Top " + c, get: (g) => ranked.slice(0, c).filter((p) => p.group === g).length, num: true }))], groups));
      box.append(UI.table([
        { label: "Rank", get: (p) => ranked.indexOf(p) + 1, num: true },
        { label: "Prospect", get: (p) => h("span", null, h("span", { class: "swatch", style: `--a:${colour(p.group)};--b:${colour(p.group)}` }), p.name) },
        { label: "Group / best role", get: (p) => `${p.group} / ${p.role}` }, { label: "Ovr", get: (p) => p.overall, num: true }, { label: "Pot", get: (p) => p.potential, num: true },
        { label: "Base", get: (p) => base(p).toFixed(1), num: true }, { label: "Group shift", get: (p) => state.shifts[p.group], num: true },
        { label: "Valued as", get: (p) => va.get(p.id).role }, { label: "Role shift", get: (p) => va.get(p.id).shift, num: true },
        { label: "Scarcity", get: (p) => scarcity(p.group).toFixed(1), num: true }, { label: "Final", get: (p) => final(p).toFixed(1), num: true },
        { label: "Rank without shift", get: (p) => rankNoShift.get(p.id), num: true }, { label: "Pos rank", get: (p) => pr.get(p.id) },
        { label: "What the scout says (average scout, 60 %)", get: (p) => (p.scoutLines || []).join(" · ") },
        { label: "Band", get: (p) => p.potentialBandWidth ?? "", num: true }, { label: "Hard read", get: (p) => p.readReason || "" }], ranked.slice(0, state.show)));
    }
    draw();
  }

  // ---------------------------------------------------------------- Draft value tuning (MG18D)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["draftvalue", "Draft value"]);
  VIEWS.draftvalue = (view, args) => {
    intro(view, "Draft value tuning", "Is each position valued right on the boards? Value = 0.6 × overall + 0.4 × potential + the group's shift + his best role's adjustment (the role shift, less 0.6 × how much weaker he is in that role). Move a group's shift and see where its best prospects would land.");
    if (!DATA.players) { view.append(h("p", { class: "error" }, "Needs players.json.")); return; }
    const P = DATA.players;
    const cls = P.players.filter((p) => p.status === "draft_prospect");
    const groups = Object.keys(P.groups);
    const g = groups.includes(args[0]) ? args[0] : groups[0];
    const base = P.groups[g].draftValueShift || 0;
    const delta = Number(args[1] || 0);
    const pot = (p) => p.hidden.potential;
    const adj = (p) => (p.draftRole ? p.draftRole.adj : 0);
    const val = (p, shift) => 0.6 * p.overall + 0.4 * pot(p) + shift + adj(p);
    const shiftOf = (q) => (q.group === g ? base + delta : P.groups[q.group].draftValueShift || 0);
    const rankOf = (p) => 1 + cls.filter((q) => q !== p && val(q, shiftOf(q)) > val(p, shiftOf(p))).length;
    view.append(h("div", { class: "controls" },
      control("Group", select(groups.map((x) => ({ value: x, label: `${P.groups[x].label} (shift ${P.groups[x].draftValueShift})` })), g, (v) => (location.hash = `draftvalue/${v}/0`))),
      control("Try shift", select([-4, -3, -2, -1, 0, 1, 2, 3, 4].map((d) => ({ value: String(d), label: `${base + d >= 0 ? "+" : ""}${base + d}${d === 0 ? " (now)" : ""}` })), String(delta), (v) => (location.hash = `draftvalue/${g}/${v}`)))));
    const mine = cls.filter((p) => p.group === g).sort((a, b) => val(b, base) - val(a, base));
    const examples = mine.slice(0, 6).concat(mine.length > 12 ? [mine[Math.floor(mine.length / 2)]] : []);
    view.append(wide(`${P.groups[g].label}: examples at shift ${base + delta} (league shift now ${base})`, UI.table([
      { label: "Prospect", get: (p) => h("a", { href: "#player/" + p.id }, p.name) }, { label: "Role", get: (p) => p.bestRole },
      { label: "Valued as (role shift)", get: (p) => (p.draftRole ? `${p.draftRole.role} (${p.draftRole.shift - (P.groups[p.group].draftValueShift || 0)})` : "") },
      { label: "Overall", get: (p) => p.overall, num: true }, { label: "Potential", get: (p) => pot(p), num: true },
      { label: "Base value", get: (p) => (0.6 * p.overall + 0.4 * pot(p)).toFixed(1), num: true },
      { label: "Value", get: (p) => val(p, shiftOf(p)).toFixed(1), num: true }, { label: "Class rank", get: (p) => rankOf(p), num: true }], examples)));
    // where each group's best sits in the class top 64
    const top = cls.slice().sort((a, b) => val(b, shiftOf(b)) - val(a, shiftOf(a))).slice(0, 64);
    const counts = groups.map((x) => ({ label: x, value: top.filter((p) => p.group === x).length }));
    view.append(card("Top 64 of the class by group (with the tried shift)", Charts.bar(counts, { labelW: 60, width: 460, rowH: 16 })));
    bigBoard(view);
  };
  // ---------------------------------------------------------------- Scouting (#36: jobs, queues, three tracks)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["scouting", "Scouting"]);
  VIEWS.scouting = (view) => {
    intro(view, "Scouting", "What each team knows about the coming class and how it found out: three tracks (football, character, medical), the jobs its scouts are on, their queues, this week's results and the searches the staff recommend. Every number here is the team's own knowledge, never the truth.");
    if (!need(view, "franchise-draft")) return;
    const S = DATA["franchise-draft"].scouting;
    if (!S) { view.append(card("Scouting", h("div", {}, "No scouting data in this run."))); return; }
    const cov = Object.entries(S.coverage).map(([t, c]) => ({ t, ...c }));
    view.append(wide("Coverage of the coming class (football %: deep 75+, fundamental 50-75, light 25-50, floor under 25; #36 targets by draft day ~50 / 120 / 140 / 75)", UI.table([
      { label: "Team", get: (r) => teamName(r.t) }, { label: "Deep", get: (r) => r.deep, num: true }, { label: "Fundamental", get: (r) => r.fundamental, num: true },
      { label: "Light", get: (r) => r.light, num: true }, { label: "Floor", get: (r) => r.floor, num: true },
      { label: "Character 50+", get: (r) => r.character50, num: true }, { label: "Medical 50+", get: (r) => r.medical50, num: true },
      { label: "Interviews", get: (r) => r.interviews, num: true }, { label: "Visits", get: (r) => r.visits, num: true }], cov)));
    // Answers 3: the director's standing plan (jobs you make go ahead of it); Answers 1: the scouts the budget funds
    if (S.plan) {
      const P = S.plan;
      view.append(card(`${teamName(S.team)}: the director's standing plan${P.edited ? " (edited)" : ""}${P.on ? "" : " (off)"}`, h("div", {},
        UI.table([{ label: "Tier", get: (t) => t.name }, { label: "Board places", get: (t) => `${t.from}-${t.to}` }, { label: "Aim (football %)", get: (t) => t.aimPct, num: true },
          { label: "Focus", get: (t) => t.focus }, { label: "Slots in the mix", get: (t) => t.mix, num: true }], P.tiers),
        h("p", { class: "note" }, `A sweep one week in ${P.sweepEvery || "never"} (board ${P.sweepRanks[0]}-${P.sweepRanks[1]}, ${P.sweepFocus}). The budget funds ${P.fundedCollege} college scouts and ${P.fundedPro} pro scouts. Jobs you make yourself go ahead of the plan in a scout's queue.`))));
    }
    view.append(card(`${teamName(S.team)}: scouts (players a week, queue, ETA)`, UI.table([
      { label: "Scout", get: (s) => s.name }, { label: "Role", get: (s) => s.role }, { label: "A week", get: (s) => s.capacity, num: true },
      { label: "Gain", get: (s) => s.gain, num: true }, { label: "Queued", get: (s) => s.queued, num: true }, { label: "ETA (weeks)", get: (s) => s.etaWeeks, num: true },
      { label: "Overloaded", get: (s) => (s.overloadWeeks >= 3 ? `${s.overloadWeeks} weeks` : "") }, { label: "Expertise", get: (s) => (s.expertise || []).join(", ") }], S.scouts)));
    const open = S.jobs.filter((j) => !j.finished);
    view.append(wide(`${teamName(S.team)}: jobs (${open.length} open of ${S.jobs.length})`, UI.table([
      { label: "Job", get: (j) => j.label }, { label: "Type", get: (j) => j.type.replace("_", " ") }, { label: "Focus", get: (j) => j.focus },
      { label: "Scout", get: (j) => j.scout }, { label: "Progress", get: (j) => `${j.done} of ${j.total}` }, { label: "", get: (j) => (j.finished ? "done" : j.automatic ? "auto" : "") }], S.jobs.slice(-40).reverse())));
    if (S.recommended.length) view.append(card("The staff recommend", UI.table([{ label: "Search", get: (r) => r.reason }], S.recommended)));
    view.append(wide(`This week's scouting report (${S.report.length} lines; interviews ${S.interviewsUsed}, visits ${S.visitsUsed}, pro days ${S.proDaysAttended})`, UI.table([
      { label: "Player", get: (l) => (l.player ? h("a", { href: "#player/" + l.player }, person(l.player).name) : "(team or sweep)") },
      { label: "Job", get: (l) => l.job }, { label: "Football", get: (l) => l.football, num: true }, { label: "Character", get: (l) => l.character, num: true },
      { label: "Medical", get: (l) => l.medical, num: true }, { label: "New", get: (l) => l.unlocked.join("; ") }], S.report.slice(0, 60))));
    const c = S.prospectColumns, ix = (k) => c.indexOf(k);
    const rows = S.prospects.slice().sort((a, b) => (a[ix("consensusRank")] || 999) - (b[ix("consensusRank")] || 999));
    view.append(wide(`${teamName(S.team)}: what it knows on the class (Scouted: football · character · medical, and the next unlock on each)`, UI.table([
      { label: "Rank", get: (r) => r[ix("consensusRank")] || "", num: true }, { label: "Prospect", get: (r) => h("a", { href: "#player/" + r[0] }, r[1]) },
      { label: "Pos", get: (r) => r[ix("group")] }, { label: "Football %", get: (r) => r[ix("football")], num: true }, { label: "Next", get: (r) => r[ix("footballNext")] },
      { label: "Character %", get: (r) => r[ix("character")], num: true }, { label: "Next", get: (r) => r[ix("characterNext")] },
      { label: "Medical %", get: (r) => r[ix("medical")], num: true }, { label: "Next", get: (r) => r[ix("medicalNext")] },
      { label: "Notes found", get: (r) => r[ix("notes")].join("; ") }], rows.slice(0, 150))));
    // Answers 5: the draft board's "will he declare" (underclassmen, before the declare date)
    const LK = S.likelihood;
    if (LK) view.append(card(`Underclassmen: will he declare? (${teamName(LK.team)}'s read)`, LK.declare.length ? UI.table([
      { label: "Public rank", get: (r) => r.publicRank, num: true }, { label: "Prospect", get: (r) => r.name }, { label: "Pos", get: (r) => r.pos },
      { label: "Will he declare", get: (r) => r.declare.word }, { label: "Meter", get: (r) => meterBlocks(r.declare.meter) }, { label: "Why", get: (r) => r.declare.why }], LK.declare)
      : h("p", { class: "note" }, "None now: the declare date has passed (the words return with the next class's underclassmen).")));
  };
  function meterBlocks(n) { return n > 0 ? "■".repeat(n) + "□".repeat(4 - n) : "?"; }
  function offerCols(own) {
    const first = own.find((r) => r.offers.length);
    return (first ? first.offers : []).map((o, i) => ({ label: `Offer at ${o.offerPctOfAsk} % of ask`, get: (r) => (r.offers[i] ? r.offers[i].word : "—") }));
  }
  // ---------------------------------------------------------------- Free agency day by day (MG21)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["freeagency", "Free agency"]);
  VIEWS.freeagency = (view, args) => {
    intro(view, "Free agency", "Does the market move like a real one? Stars sign in the first days, the rest as prices fall. Each signing shows who else was in the running.");
    if (!need(view, "franchise-fa")) return;
    const A = DATA["franchise-fa"];
    const c = A.signingColumns, ix = (k) => c.indexOf(k);
    const years = [...new Set(A.signings.map((s) => Number(s[0].slice(0, 4))))].sort();
    if (!years.length) { view.append(h("p", null, "No free agency yet in this run.")); return; }
    const year = years.includes(Number(args[0])) ? Number(args[0]) : years[years.length - 1];
    const start = new Date(`${year}-03-11T00:00:00Z`);
    const dayOf = (iso) => Math.round((new Date(iso + "T00:00:00Z") - start) / 86400000);
    const list = A.signings.filter((s) => Number(s[0].slice(0, 4)) === year);
    const days = [...new Set(list.map((s) => Math.min(40, dayOf(s[0]))))].sort((a, b) => a - b);
    const day = args[1] != null && args[1] !== "" ? Number(args[1]) : null;
    view.append(h("div", { class: "controls" },
      control("League year", select(years.map((y) => ({ value: String(y), label: String(y) })), String(year), (v) => (location.hash = "freeagency/" + v))),
      control("Day", select([{ value: "", label: "every day" }, ...days.map((d) => ({ value: String(d), label: d < 0 ? `window (${d})` : `day ${d}${d === 40 ? "+" : ""}` }))],
        day == null ? "" : String(day), (v) => (location.hash = `freeagency/${year}/${v}`)))));
    const counts = days.map((d) => ({ label: d < 0 ? "w" + d : String(d), value: list.filter((s) => Math.min(40, dayOf(s[0])) === d).length }));
    view.append(card(`Signings per day, ${year}`, Charts.bar(counts, { labelW: 40, width: 460, rowH: 12 })));
    const shown = (day == null ? list : list.filter((s) => Math.min(40, dayOf(s[0])) === day)).slice().sort((a, b) => b[ix("apy")] - a[ix("apy")]);
    view.append(wide(`${day == null ? "All signings" : "Day " + day} (${shown.length})`, UI.table([
      { label: "Player", get: (s) => person(s[ix("playerId")]).name }, { label: "Pos", get: (s) => person(s[ix("playerId")]).position },
      { label: "Ovr", get: (s) => person(s[ix("playerId")]).overall, num: true }, { label: "From", get: (s) => s[ix("lastTeam")] || "—" },
      { label: "To", get: (s) => teamName(s[ix("team")]) }, { label: "Day", get: (s) => dayOf(s[0]), num: true },
      { label: "APY", get: (s) => "$" + (s[ix("apy")] / 1e6).toFixed(2) + "M", sort: (s) => s[ix("apy")], num: true }, { label: "Years", get: (s) => s[ix("years")], num: true },
      { label: "How", get: (s) => s[ix("how")] }, { label: "Also in the running", get: (s) => s[ix("considering")].join(", ") || "—" }], shown.slice(0, 300))));
    // Answers 5: likelihood words (the player page and the contract screen read the same values)
    const LK = DATA["franchise-draft"] && DATA["franchise-draft"].scouting && DATA["franchise-draft"].scouting.likelihood;
    if (LK) {
      view.append(wide(`${teamName(LK.team)}: your players whose deals end within a year — risk of leaving (contract screen: by the offer, as a share of his ask)`, UI.table([
        { label: "Player", get: (r) => r.name }, { label: "Pos", get: (r) => r.pos }, { label: "Age", get: (r) => r.age, num: true }, { label: "Years left", get: (r) => r.yearsLeft, num: true },
        { label: "Risk of leaving", get: (r) => r.leave.word }, { label: "Meter", get: (r) => meterBlocks(r.leave.meter) }, { label: "Why", get: (r) => r.leave.why },
        { label: "Ask", get: (r) => (r.ask == null ? "won't talk" : "$" + (r.ask / 1e6).toFixed(2) + "M"), sort: (r) => r.ask || 0, num: true },
        ...offerCols(LK.own)], LK.own)));
      view.append(wide(`Around the league: chance of reaching the market (players in the last year of their deals, ${teamName(LK.team)}'s read)`, UI.table([
        { label: "Player", get: (r) => r.name }, { label: "Team", get: (r) => teamName(r.team) }, { label: "Pos", get: (r) => r.pos }, { label: "Age", get: (r) => r.age, num: true },
        { label: "Ovr (read)", get: (r) => r.overallRead, num: true }, { label: "Reaches the market", get: (r) => r.market.word }, { label: "Meter", get: (r) => meterBlocks(r.market.meter) },
        { label: "Why", get: (r) => r.market.why }], LK.market)));
    }
    view.append(card("Offer sheets", UI.table([
      { label: "Date", get: (s) => s.date }, { label: "Player", get: (s) => person(s.playerId).name }, { label: "Old", get: (s) => s.oldTeam },
      { label: "New", get: (s) => s.newTeam }, { label: "APY", get: (s) => "$" + (s.apy / 1e6).toFixed(2) + "M", num: true }, { label: "Tender", get: (s) => s.tender },
      { label: "Outcome", get: (s) => (!s.decided ? "pending" : s.matched ? "matched" : "not matched") }], A.offerSheets)));
  };
  // ---------------------------------------------------------------- Schemes and game plans (MG24)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["gameplan", "Game plan"]);
  VIEWS.gameplan = (view, args) => {
    intro(view, "Schemes and game plans", "Does each team play its own way? Coordinators bring the schemes (which packages and roles they use, and a stock playbook); each week they plan against the opponent's weaker unit, and repeated tendencies get read.");
    if (!need(view, "franchise-schemes")) return;
    const X = DATA["franchise-schemes"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team];
    const sch = (id) => X.schemes.find((s) => s.id === id) || { label: id, playbook: [], packages: {}, tendencies: {} };
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "gameplan/" + v)))));
    const o = sch(T.offence), d = sch(T.defence), c = sch(T.coverage);
    view.append(card(`${teamName(team)} — schemes`, UI.kv([
      ["Offence", `${o.label} (pass ${Math.round((o.tendencies.passRate || 0) * 100)} %, play action ${Math.round((o.tendencies.playAction || 0) * 100)} %)`],
      ["Defence", `${d.label} (blitz ${Math.round((d.tendencies.blitzRate || 0) * 100)} %)`],
      ["Coverage", `${c.label} (man ${Math.round((c.manRate || 0) * 100)} %)`],
      ["How readable now", `${Math.round(T.predictability * 100)} % predictable over the last games`],
      ...(T.family ? [["Defensive family", ((X.families || []).find((f) => f.id === T.family) || { label: T.family }).label]] : []),
      ...(T.knowledge ? [["Team scheme knowledge", `offence ${T.knowledge.offenceWord} (${T.knowledge.offence}) · defence ${T.knowledge.defenceWord} (${T.knowledge.defence})`]] : [])])));
    if (T.staffKnowledge && T.staffKnowledge.length) {
      const kc = X.staffKnowledgeColumns, ki = (k) => kc.indexOf(k);
      view.append(card("Staff knowledge of our schemes (1–20; #3)", UI.table([
        { label: "Coach", get: (r) => r[ki("name")] }, { label: "Role", get: (r) => r[ki("role")] },
        { label: "Offence", get: (r) => r[ki("offence")], num: true }, { label: "Defence", get: (r) => r[ki("defence")], num: true }], T.staffKnowledge)));
    }
    const grid = h("div", { class: "grid" });
    view.append(grid);
    for (const s of [o, d]) {
      grid.append(card(`${s.label} playbook`, UI.table([
        { label: "Play", get: (p) => p[0] }, { label: "Concept", get: (p) => p[1] }, { label: "Kind", get: (p) => p[2] },
        { label: "Package", get: (p) => p[3] }, { label: "Situations", get: (p) => p[4].join(", ") }], s.playbook)));
    }
    grid.append(card("Snap share by role (scheme)", Charts.bar(Object.entries(T.roleSnaps).sort((a, b) => b[1] - a[1]).map(([r, v]) => ({ label: r, value: Math.round(v * 100) })), { labelW: 110, width: 460, rowH: 14 })));
    const pc = X.planColumns, pi = (k) => pc.indexOf(k);
    const plans = T.plans.slice().reverse();
    if (plans.length) {
      const last = T.plans.slice(-17);
      view.append(card("Pass rate and blitz rate week by week (last 17 games): steady lines are easy to read", Charts.line([
        { name: "Pass %", points: last.map((p, i) => [i + 1, p[pi("passPct")]]), color: "var(--c1)", dots: true },
        { name: "Blitz %", points: last.map((p, i) => [i + 1, p[pi("blitzPct")]]), color: "var(--c2)", dots: true }], { yMin: 0, xFmt: (x) => String(x) })));
    }
    view.append(wide(`Weekly game plans (${plans.length})`, UI.table([
      { label: "Season", get: (p) => p[pi("season")] }, { label: "Wk", get: (p) => p[pi("week")], num: true }, { label: "Opponent", get: (p) => p[pi("opponent")] },
      { label: "Pass %", get: (p) => p[pi("passPct")], num: true }, { label: "Tilt %", get: (p) => p[pi("tiltPct")], num: true },
      { label: "Their pass D − run D", get: (p) => p[pi("target")], num: true }, { label: "Blitz %", get: (p) => p[pi("blitzPct")], num: true },
      { label: "Man %", get: (p) => p[pi("manPct")], num: true }, { label: "They read us %", get: (p) => p[pi("readOfUsPct")], num: true },
      { label: "Edge", get: (p) => p[pi("edge")], num: true }, { label: "Featured", get: (p) => p[pi("featured")].map((id) => person(id).name).join(", ") }], plans.slice(0, 40))));
    const fc = X.fitColumns, fi = (k) => fc.indexOf(k);
    const fit = T.fit.slice().sort((a, b) => (a[fi("fit")] - a[fi("overall")]) - (b[fi("fit")] - b[fi("overall")]));
    view.append(card("Worst scheme fits on the roster (fit vs overall)", UI.table([
      { label: "Player", get: (r) => h("a", { href: "#player/" + r[0] }, person(r[0]).name) }, { label: "Pos", get: (r) => person(r[0]).position },
      { label: "Overall", get: (r) => r[fi("overall")], num: true }, { label: "Scheme fit", get: (r) => r[fi("fit")], num: true },
      ...(fi("schemeWord") >= 0 ? [{ label: "Knows our scheme", get: (r) => (r[fi("schemeWord")] ? `${r[fi("schemeWord")]} (${r[fi("scheme")]})` : "") }] : [])], fit.slice(0, 12))));
    if (fi("scheme") >= 0) {
      const learning = T.fit.filter((r) => r[fi("schemeWord")] && r[fi("scheme")] < 9).sort((a, b) => a[fi("scheme")] - b[fi("scheme")]);
      view.append(card(`Still learning our scheme (below Competent: ${learning.length})`, UI.table([
        { label: "Player", get: (r) => h("a", { href: "#player/" + r[0] }, person(r[0]).name) }, { label: "Pos", get: (r) => person(r[0]).position },
        { label: "Knows it", get: (r) => `${r[fi("schemeWord")]} (${r[fi("scheme")]})` }], learning.slice(0, 20))));
    }
  };
  // ---------------------------------------------------------------- Practice week (MG25, #22, #32)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["practice", "Practice"]);
  VIEWS.practice = (view, args) => {
    intro(view, "Practice week", "Does the week shape the team? Three blocks a day: two sessions (a level - full pads, shells, helmets, walkthrough, classroom, weights, recovery - and a focus) and extra work. Reps follow practice groups and the rep plan; tired players get less from a session; every player gets a weekly practice grade. Fatigue, wear and rust show as words.");
    if (!need(view, "franchise-practice")) return;
    const X = DATA["franchise-practice"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team];
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "practice/" + v)))));
    view.append(card("Limits", h("div", { style: "font-weight:600" }, T.limitsLine)));
    const c = X.playerColumns, ci = (k) => c.indexOf(k);
    const count = (k, word) => T.players.filter((r) => r[ci(k)] === word).length;
    view.append(card(`${teamName(team)} — this season`, UI.kv([
      ["Padded practices", `${T.fullPadsUsed} of ${X.limits.seasonFullPads} (weeks 1-${X.limits.earlyWeeks}: ${T.fullPadsEarly} of ${X.limits.earlyWeeksFullPads}; double weeks ${T.doubleWeeksUsed} of ${X.limits.doubleFullPadsWeeks})`],
      ["Camp programme", label(T.campProgramme)], ["Reported to camp out of shape", String(T.outOfShapeCamp)],
      ["Install edge next game", String(T.installEdge)], ["Starters' rust (strength points)", String(T.rustPenalty)],
      ["Fatigue now", ["Rested", "Normal", "Tired", "Exhausted"].map((x) => `${x} ${count("fatigue", x)}`).join(" · ")],
      ["Wear now", ["Fresh", "Some wear", "Worn", "Heavily worn", "Beaten up"].map((x) => `${x} ${count("wear", x)}`).join(" · ")],
      ["Rust now", ["Sharp", "A little rusty", "Rusty", "Very rusty"].map((x) => `${x} ${count("rust", x)}`).join(" · ")]])));
    const weeks = T.weeks.slice().reverse();
    const dayNames = ["Mon", "Tue", "Wed", "Thu", "Fri", "Sat", "Sun"];
    const chip = (b) => {
      if (b === "off") return "—";
      if (b === "extra") return "Extra work";
      if (b === "game") return "GAME";
      if (b === "post_game") return "Post-game";
      if (b === "travel") return "Travel";
      const [lv, fo] = b.split(":");
      return `${X.levels[lv] || lv}${fo && fo !== "standard" ? " · " + (X.focuses[fo] || fo) : ""}`;
    };
    if (weeks.length) {
      const w0 = weeks[0];
      view.append(card(`${w0.week === 0 ? "Camp" : "Week " + w0.week} plan (${label(w0.kind)}, rep plan ${X.repPlans[w0.repPlan] || w0.repPlan})`, UI.table([
        { label: "Day", get: (d) => dayNames[w0.days.indexOf(d)] || "" },
        { label: "Block 1", get: (d) => chip(d[0]) }, { label: "Block 2", get: (d) => chip(d[1]) }, { label: "Block 3", get: (d) => chip(d[2]) }], w0.days)));
      const season = T.weeks.filter((w) => w.week > 0);
      view.append(card("Fatigue, wear and rust through the season (team means, %)", Charts.line([
        { name: "Fatigue", points: season.map((w) => [w.week, w.meanFatigue * 100]), color: "var(--c1)", dots: true },
        { name: "Wear", points: season.map((w) => [w.week, w.meanWear * 100]), color: "var(--c3)", dots: true },
        { name: "Rust", points: season.map((w) => [w.week, w.meanRust * 100]), color: "var(--c2)", dots: true }], { yMin: 0, xFmt: (x) => String(x) })));
    }
    view.append(wide("Every week (week 0 = camp)", UI.table([
      { label: "Week", get: (w) => w.week, num: true }, { label: "Preset", get: (w) => label(w.kind) }, { label: "Rep plan", get: (w) => X.repPlans[w.repPlan] || w.repPlan },
      { label: "Pads", get: (w) => w.fullPads, num: true }, { label: "Longest day (min)", get: (w) => w.maxFieldMinutes, num: true },
      { label: "Install", get: (w) => w.install, num: true }, { label: "Injuries", get: (w) => w.injuries, num: true },
      { label: "Full / Ltd / DNP (rest)", get: (w) => `${w.full} / ${w.limited} / ${w.dnp} (${w.rested})` },
      { label: "Stayed after", get: (w) => (w.extraDays ? `${w.extraStayed} of ${w.extraDays}` : "") },
      { label: "Grade", get: (w) => w.meanGrade, num: true },
      { label: "Fatigue %", get: (w) => Math.round(w.meanFatigue * 100), num: true }, { label: "Wear %", get: (w) => Math.round(w.meanWear * 100), num: true },
      { label: "Rust %", get: (w) => Math.round(w.meanRust * 100), num: true }], weeks)));
    // 04 A4 coaching duties: the staff chart (who holds each duty, load per coach) and the game-day coaching record
    if (T.staffChart) {
      const SC = T.staffChart;
      view.append(card("Staff chart: coaches' load (capacity about 10)", UI.table([
        { label: "Coach", get: (c) => c.name }, { label: "Role", get: (c) => c.role },
        { label: "Load", get: (c) => `${c.load} of ${c.capacity}`, num: true }, { label: "", get: (c) => c.loadWord },
        { label: "Working at", get: (c) => `${c.effectivenessPct} %`, num: true },
        { label: "Duties", get: (c) => c.duties.map((id) => (SC.duties.find((d) => d.id === id) || {}).label || id).join(", ") }], SC.coaches)));
      view.append(wide("Duties (effective rating 1-20 after the stretch; shared duties average their coaches)", UI.table([
        { label: "Duty", get: (d) => d.label }, { label: "Load", get: (d) => d.load, num: true },
        { label: "Held by", get: (d) => (d.holders.length ? d.holders.map((x) => x.name).join(", ") : d.coveredBy ? "nobody — covered at 75 %" : "nobody") },
        { label: "Rating", get: (d) => (d.rating < 0 ? "—" : d.rating), num: true }], SC.duties)));
      const C = SC.coaching;
      view.append(card("Game day: what the staff hands the sim", UI.kv([
        ["Offence called by", C.hcCallsOffence ? "the head coach" : "the offensive coordinator"], ["Defence called by", C.hcCallsDefence ? "the head coach" : "the defensive coordinator"],
        ["Play-calling (off / def)", `${C.offCaller.playCalling} / ${C.defCaller.playCalling}`], ["Callers' scheme knowledge", `${C.schemeOff} / ${C.schemeDef}`],
        ["Game plan (off / def)", `${C.planOff} / ${C.planDef}`],
        ["Situational plan (off / def)", `${C.situationalOff < 0 ? "nobody (plan holder at 75 %)" : C.situationalOff} / ${C.situationalDef < 0 ? "nobody (plan holder at 75 %)" : C.situationalDef}`],
        ["Head coach: game management", C.hcGameManagement], ["Influence (HC / off / def)", `${C.influenceHc} / ${C.influenceOff} / ${C.influenceDef}`],
        ["Working at (HC / OC / DC)", `${Math.round(C.effectHc * 100)} / ${Math.round(C.effectOc * 100)} / ${Math.round(C.effectDc * 100)} %`]])));
    }
    // #28 practice reports: who reads each side, the Friday notes, the latest full evaluations
    if (T.reports) {
      const D = T.reports.duty;
      const dutyLine = (side) => {
        const d = D[side];
        if (!d) return "—";
        const who = d.holders.length ? d.holders.map((x) => `${x.name} (${x.role}; load ${x.load} of ${x.capacity}, ${x.effectivenessPct} %)`).join(", ") : `uncovered — ${d.reader} covers at 75 %`;
        return `${who} · reads like ${d.judging}${d.evaluator ? " · Evaluator" : ""}`;
      };
      view.append(card("Practice reports (who reads your players)", UI.kv([["Offence", dutyLine("offence")], ["Defence", dutyLine("defence")]])));
      const notes = T.reports.notes.slice().sort((a, b) => (b.notable - a.notable) || (b.grade - a.grade));
      const blocks = (n) => "■".repeat(n) + "□".repeat(4 - n);
      view.append(wide(`Friday stop: ${T.reports.week === 0 ? "camp" : "week " + T.reports.week} notes (${notes.filter((n) => n.notable).length} notable of ${notes.length})`, UI.table([
        { label: "", get: (n) => (n.notable ? "●" : "") },
        { label: "Player", get: (n) => h("a", { href: "#player/" + n.player }, person(n.player).name) }, { label: "Pos", get: (n) => person(n.player).position },
        { label: "Grade (shown)", get: (n) => n.grade, num: true }, { label: "Sure", get: (n) => blocks(n.meter) },
        { label: "Practised", get: (n) => n.participation }, { label: "Note", get: (n) => n.note }, { label: "New", get: (n) => n.news.join("; ") }], notes)));
      const ev = Object.entries(T.reports.evaluations);
      if (ev.length) view.append(wide(`Full evaluations (latest: ${ev[0][1].kind.replace("_", " ")}, ${ev[0][1].date})`, UI.table([
        { label: "Player", get: (e) => h("a", { href: "#player/" + e[0] }, person(e[0]).name) }, { label: "Pos", get: (e) => person(e[0]).position },
        { label: "Verdict", get: (e) => e[1].verdict },
        { label: "Ath / Tech / Mental / Pot", get: (e) => ["athleticism", "technique", "mental", "potential"].map((k) => e[1].letters[k]).join(" / ") },
        { label: "Strengths", get: (e) => e[1].strengths.join(", ") }, { label: "Weaknesses", get: (e) => e[1].weaknesses.join(", ") },
        { label: "Fit", get: (e) => e[1].roleFit }, { label: "Outlook", get: (e) => e[1].outlook }, { label: "Room", get: (e) => e[1].comparison }], ev)));
    }
    // #19 joint practices in camp
    if (T.joint) view.append(card(`Joint practices this camp (${T.joint.length} of ${X.jointLimits.partnersMax}; host at most ${X.jointLimits.hostMax}; within the ${label(X.jointLimits.maxTravelTier)} tier)`,
      T.joint.length ? UI.table([
        { label: "Partner", get: (b) => teamName(b.partner) }, { label: "", get: (b) => (b.host ? "Host" : "Visit") },
        { label: "Camp days", get: (b) => b.campDays.join(", ") }, { label: "Scuffles", get: (b) => b.scuffles, num: true }, { label: "Brawls", get: (b) => b.brawls, num: true },
        { label: "Injuries", get: (b) => b.injuries, num: true }, { label: "Their players scouted better", get: (b) => b.scouted, num: true }], T.joint)
        : h("div", {}, "None booked: the head coach didn't book a partner.")));
    if (T.development && X.developmentColumns) {
      const dc = X.developmentColumns, di = (k) => dc.indexOf(k);
      view.append(wide("Development: how each player is coming along (sources by sign only; the truth about his rolls only in hindsight, after his fourth season)", UI.table([
        { label: "Player", get: (r) => h("a", { href: "#player/" + r[0] }, person(r[0]).name) }, { label: "Pos", get: (r) => person(r[0]).position },
        { label: "Development", get: (r) => r[di("label")] }, { label: "This season", get: (r) => r[di("sources")] || "" },
        { label: "Owed (injury)", get: (r) => (r[di("owedPoints")] > 0 ? r[di("owedPoints")] : ""), num: true },
        { label: "In hindsight", get: (r) => r[di("hindsight")] || "" }], T.development)));
    }
    const trained = T.players.filter((r) => r[ci("trainFocus")] || r[ci("retrainRole")]);
    view.append(card(`Individual training (${trained.length})`, UI.table([
      { label: "Player", get: (r) => h("a", { href: "#player/" + r[0] }, person(r[0]).name) }, { label: "Pos", get: (r) => person(r[0]).position },
      { label: "Focus", get: (r) => (r[ci("retrainRole")] ? "Retrain → " + r[ci("retrainRole")] : label(r[ci("trainFocus")])) },
      { label: "Quality %", get: (r) => r[ci("trainingQualityPct")], num: true },
      { label: "Stays after", get: (r) => (r[ci("extraDays")] ? `${r[ci("extraStayed")]} of ${r[ci("extraDays")]} days` : `~${Math.round(r[ci("extraBenefitPct")])} %`) }], trained)));
    const rows = T.players.slice().sort((a, b) => (b[ci("grade")] ?? -1) - (a[ci("grade")] ?? -1));
    view.append(wide("Roster: state, practice group, grade and the offseason programme", UI.table([
      { label: "Player", get: (r) => person(r[0]).name }, { label: "Pos", get: (r) => person(r[0]).position },
      { label: "Group", get: (r) => label(r[ci("group")]) }, { label: "Grade (true)", get: (r) => r[ci("grade")] ?? "—", num: true },
      { label: "Shown", get: (r) => r[ci("shownGrade")] ?? "—", num: true },
      { label: "Fatigue", get: (r) => r[ci("fatigue")] }, { label: "Wear", get: (r) => r[ci("wear")] }, { label: "Rust", get: (r) => r[ci("rust")] },
      { label: "Days Full / Ltd / DNP", get: (r) => `${r[ci("daysFull")]} / ${r[ci("daysLimited")]} / ${r[ci("daysDnp")]}` },
      { label: "Practice quality %", get: (r) => r[ci("practiceQualityPct")], num: true },
      { label: "Out of shape", get: (r) => (r[ci("outOfShape")] === "out" ? "Out of shape" : r[ci("outOfShape")] === "little" ? "A little" : "") },
      { label: "Offseason focus", get: (r) => label(r[ci("offseasonFocus")] || "") }, { label: "Adherence %", get: (r) => r[ci("adherencePct")], num: true }], rows)));
  };
  // ---------------------------------------------------------------- Health: injury report, wear, seasonal bands (MG26)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["injuries", "Injury report"]);
  VIEWS.injuries = (view, args) => {
    intro(view, "Injury report", "#94: after each practice the doctor reports every hurt player's participation and designation (Out / Doubtful / Questionable), honest for every team and published league-wide. A designation is a chance: the game-day roll decides. The team sees a recovery range, not the truth, and its own players through a seasonal band that hides regression early on.");
    if (!need(view, "franchise-health")) return;
    const X = DATA["franchise-health"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team];
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "injuries/" + v)))));
    const reps = T.reports.slice().reverse();
    const r0 = reps[0];
    if (r0) view.append(card(`The doctor's Injuries section (week ${r0.week}; honest, published league-wide)`, UI.table([
      { label: "Player", get: (l) => h("a", { href: "#player/" + l[0] }, person(l[0]).name) }, { label: "Pos", get: (l) => person(l[0]).position },
      { label: "Injury", get: (l) => (l[9] ? label(l[9]) : label(l[1])) }, { label: "Tier", get: (l) => l[10] || "" },
      { label: "Call", get: (l) => (l[11] === "limited" ? "Play, limited snaps" : l[11] ? label(l[11]) : "") },
      { label: "Wed", get: (l) => `${l[6] || ""} · ${l[3]}` }, { label: "Thu", get: (l) => `${l[7] || ""} · ${l[4]}` }, { label: "Fri", get: (l) => `${l[8] || ""} · ${l[5]}` },
      { label: "Designation", get: (l) => h("b", null, l[2]) }, { label: "Timeline", get: (l) => l[14] || "" }, { label: "Note", get: (l) => l[13] || "" },
      { label: "Played Sunday", get: (l) => (l[15] ? "yes" : "") }], r0.lines)));
    view.append(wide("Every report this season", UI.table([
      { label: "Week", get: (r) => r.week, num: true }, { label: "Listed", get: (r) => r.lines.length, num: true },
      { label: "Out", get: (r) => r.lines.filter((l) => l[2] === "Out").length, num: true },
      { label: "Doubtful (played)", get: (r) => { const d = r.lines.filter((l) => l[2] === "Doubtful"); return `${d.length} (${d.filter((l) => l[15]).length})`; } },
      { label: "Questionable (played)", get: (r) => { const q = r.lines.filter((l) => l[2] === "Questionable"); return `${q.length} (${q.filter((l) => l[15]).length})`; } }], reps)));
    const c = X.playerColumns, ci = (k) => c.indexOf(k);
    const hurt = T.players.filter((p) => p[ci("gamesOut")] > 0);
    view.append(card(`Hurt now (${hurt.length}): the truth vs the range the team sees`, UI.table([
      { label: "Player", get: (p) => person(p[0]).name }, { label: "Injury", get: (p) => p[ci("injuryType")] || label(p[ci("bodyPart")]) },
      { label: "Tier", get: (p) => p[ci("tier")] || "" }, { label: "True games out", get: (p) => p[ci("gamesOut")], num: true },
      { label: "Team sees", get: (p) => `${p[ci("rangeLo")]}–${p[ci("rangeHi")]}` },
      { label: "Playing through", get: (p) => (p[ci("playingThrough")] ? (p[ci("hurtLimited")] ? "yes, limited snaps" : "yes") : "") },
      { label: "His wish", get: (p) => (p[ci("hurtWish")] === "wants_to_play" ? "wants to play" : p[ci("hurtWish")] === "would_rather_sit" ? "would rather sit" : "") }], hurt)));
    const rows = T.players.slice().sort((a, b) => b[ci("bandHalfWidth")] - a[ci("bandHalfWidth")]);
    view.append(wide("Roster: wear and the seasonal band (what the team sees of its own player's overall)", UI.table([
      { label: "Player", get: (p) => person(p[0]).name }, { label: "Pos", get: (p) => person(p[0]).position },
      { label: "Wear %", get: (p) => p[ci("wearPct")], num: true }, { label: "Overall (true)", get: (p) => p[ci("overall")], num: true },
      { label: "Last year", get: (p) => p[ci("prevOverall")] ?? "", num: true },
      { label: "Seen", get: (p) => (p[ci("bandHalfWidth")] > 0 ? `${p[ci("bandCentre")]} ± ${p[ci("bandHalfWidth")]}` : `${p[ci("bandCentre")]} (exact)`) }], rows)));
  };
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["coaches", "Coaches & facilities"]);
  VIEWS.coaches = (view, args) => {
    intro(view, "Coaches and facilities", "Every coach carries six tendencies (#95): Aggression and Patience (the players' own), Run or pass, Tempo, Trick plays and Coaching style, 1-20, choices not quality; a GM's Aggression is his philosophy's scale. Most coaches also have a special trait (QB whisperer, Technician, Teacher, ...) that shapes development, practice, game plans and the locker room; five facilities, levels 1-5, are bought, built and kept up");
    if (!need(view, "franchise-health")) return;
    const X = DATA["franchise-health"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team];
    const tl = (id) => (X.traitDefs.find((t) => t.id === id) || { label: id }).label;
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "coaches/" + v)))));
    const tend = (key) => ({ label: ((T.coaches[0] || { tendencies: [] }).tendencies.find((x) => x.key === key) || { label: key }).label,
      get: (s) => { const x = (s.tendencies || []).find((y) => y.key === key); return x ? `${x.word} (${x.value})` : ""; },
      title: (s) => { const x = (s.tendencies || []).find((y) => y.key === key); return x ? `${x.low} ↔ ${x.high}` : ""; } });
    view.append(card(`${teamName(team)} — coaches' tendencies and traits`, UI.table([
      { label: "Coach", get: (s) => s.name }, { label: "Role", get: (s) => s.role },
      { label: "Age", get: (s) => s.age ?? "" },
      { label: "Reputation", get: (s) => s.reputation || "" },
      { label: "Pay ($M)", get: (s) => s.salaryM ?? "" }, { label: "Through", get: (s) => s.contractEnd || "" },
      { label: "Morale", get: (s) => (s.morale || "") + (s.leaving ? " (leaving)" : ""),
        title: (s) => (s.moraleWhy || []).map((x) => `${x.sign} ${x.cause}`).join("
") },
      { label: "Career", get: (s) => (s.career || []).slice(-3).map((j) => `${j.role} ${j.team || j.place} ${j.from}-${j.to || "now"}`).join("; ") },
      ...["aggression", "patience", "run_pass", "tempo", "trick_plays", "coaching_style"].map(tend),
      { label: "Traits", get: (s) => s.traits.map(tl).join(", ") }], T.coaches)));
    view.append(card(`${teamName(team)} — facilities`, UI.table([
      { label: "Facility", get: (e) => X.facilityTypes[e[0]].label }, { label: "Level", get: (e) => e[1].level, num: true },
      { label: "Condition %", get: (e) => e[1].condition, num: true }, { label: "Building", get: (e) => (e[1].building ? `to ${e[1].building} (ready ${e[1].ready})` : "") },
      { label: "Spent this year ($M)", get: (e) => e[1].spentM, num: true }, { label: "Effect", get: (e) => X.facilityTypes[e[0]].effect }], Object.entries(T.facilities))));
    const counts = {};
    for (const t of Object.values(X.teams)) for (const s of t.coaches) for (const tr of s.traits) counts[tr] = (counts[tr] || 0) + 1;
    view.append(card("Traits across the league", Charts.bar(Object.entries(counts).sort((a, b) => b[1] - a[1]).map(([k, v]) => ({ label: tl(k), value: v })), { labelW: 130, width: 460, rowH: 16 })));
  };
  // ---------------------------------------------------------------- Morale (MG27)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["morale", "Morale"]);
  VIEWS.morale = (view, args) => {
    intro(view, "Morale", "How does each player feel, and why? Every reason is dated and fades; the user sees its sign and the coaches' estimate of its size (which can be wrong). Five levels from Happy to Checked out change his key ratings on the field.");
    if (!need(view, "franchise-locker")) return;
    const X = DATA["franchise-locker"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team];
    const c = X.playerColumns, ci = (k) => c.indexOf(k);
    const lv = (id) => (X.levels.find((l) => l.id === id) || { label: id }).label;
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "morale/" + v + (args[1] ? "/" + args[1] : ""))))));
    const counts = X.levels.map((l) => ({ label: l.label, value: T.players.filter((p) => p[ci("level")] === l.id).length }));
    view.append(card(`${teamName(team)} — morale levels (the truth); starters' effect on the result ${T.moraleStrength}`, Charts.bar(counts, { labelW: 100, width: 460, rowH: 18 })));
    const rows = T.players.slice().sort((a, b) => a[ci("score")] - b[ci("score")]);
    view.append(wide("Players (worst first): true level vs the coaches' read", UI.table([
      { label: "Player", get: (p) => h("a", { href: `#morale/${team}/${p[0]}` }, person(p[0]).name) }, { label: "Pos", get: (p) => person(p[0]).position },
      { label: "Level (truth)", get: (p) => lv(p[ci("level")]) }, { label: "Coaches read", get: (p) => lv(p[ci("coachLevel")]) },
      { label: "Score", get: (p) => p[ci("score")], num: true }, { label: "Rating change", get: (p) => p[ci("ratingDelta")], num: true },
      { label: "Loaf %", get: (p) => p[ci("loafPct")], num: true }, { label: "Reasons", get: (p) => p[ci("reasons")].length, num: true }], rows)));
    const pick = T.players.find((p) => p[0] === args[1]) || rows[0];
    if (pick) {
      const rc = X.reasonColumns, ri = (k) => rc.indexOf(k);
      view.append(card(`${person(pick[0]).name} — reasons (what the user sees, then the truth)`, UI.table([
        { label: "Reason", get: (r) => X.reasonLabels[r[ri("kind")]] || r[ri("kind")] }, { label: "Sign", get: (r) => r[ri("sign")] },
        { label: "Coaches' estimate", get: (r) => r[ri("coachEstimate")], num: true }, { label: "True size now", get: (r) => r[ri("trueSize")], num: true },
        { label: "Since", get: (r) => r[ri("date")] }, { label: "Cause", get: (r) => r[ri("cause")] }], pick[ci("reasons")])));
    }
  };
  // ---------------------------------------------------------------- Locker room map (MG28)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["lockerroom", "Locker room"]);
  VIEWS.lockerroom = (view, args) => {
    intro(view, "Locker room", "Who runs the room? Hierarchy tiers, one social group per player around its leader, captains, team chemistry with its pairings, the players' buy-in to the GM and head coach, and the atmosphere.");
    if (!need(view, "franchise-locker")) return;
    const X = DATA["franchise-locker"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team], R = T.room;
    if (!R) { view.append(h("p", null, "No locker-room data.")); return; }
    const c = X.playerColumns, ci = (k) => c.indexOf(k);
    const lvl = new Map(T.players.map((p) => [p[0], p[ci("level")]]));
    const colourOf = { happy: "var(--good)", content: "var(--c1)", unsettled: "var(--warn)", unhappy: "var(--bad)", checked_out: "var(--bad)" };
    const tierMark = { leader: "★ ", highly: "◆ ", influential: "• ", other: "" };
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "lockerroom/" + v)))));
    view.append(card(`${teamName(team)} — the room`, UI.kv([
      ["Atmosphere", R.atmosphere], ["Buy-in (players back the GM and head coach)", `${R.buyIn} / 100`], ["Team chemistry", `${R.chemistry} / 100${R.bonded ? " (team bonding this year)" : ""}`],
      ["QB–receiver duo", R.duo.qb ? `${person(R.duo.qb).name} – ${person(R.duo.wr).name}, ${R.duo.seasons} season(s) together` : "—"],
      ["O-line together", `${R.olGames} game(s) with the same five`], ["Chemistry in the result", String(R.chemistryStrength)],
      ["Captains", R.captains.map((id) => person(id).name).join(", ")],
      ["Trade requests", R.tradeRequests.length ? R.tradeRequests.map((id) => person(id).name).join(", ") : "none"]])));
    const chip = (id) => h("div", { style: `margin:2px 0;border-left:4px solid ${colourOf[lvl.get(id)] || "var(--unknown)"};padding-left:6px` },
      (tierMark[R.tiers[id]] || "") + person(id).name + " · " + person(id).position + (R.captains.includes(id) ? " (C)" : ""));
    const grid = h("div", { class: "grid" });
    view.append(h("p", { class: "note" }, "★ team leader · ◆ highly influential · • influential; the bar shows morale (green happy … red unhappy)."));
    view.append(grid);
    R.groups.forEach((g, i) => grid.append(card(`Group ${i + 1}: ${person(g.leader).name}'s (${g.members.length})`, h("div", null, ...g.members.map(chip)))));
    grid.append(card(`Loners (${R.loners.length})`, h("div", null, ...R.loners.map(chip))));
  };
  // ---------------------------------------------------------------- Club: approval, identity, rivalries, discipline (MG29)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["club", "Club"]);
  VIEWS.club = (view, args) => {
    intro(view, "Club", "How is the club seen and what is it becoming? Approval from five groups (a label and a trend, never a number in the game), an identity earned over years, the head coach's camp tone, discipline, exit interviews and rivalries.");
    if (!need(view, "franchise-club")) return;
    const X = DATA["franchise-club"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team];
    const arrow = { up: "↑", down: "↓", steady: "→" };
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "club/" + v)))));
    view.append(card(`${teamName(team)} — approval`, UI.table([
      { label: "Group", get: (e) => label(e[0]) }, { label: "Approval", get: (e) => `${e[1].label} ${arrow[e[1].trend] || ""}` },
      { label: "(model value)", get: (e) => e[1].value, num: true }], ["owner", "staff", "players", "fans", "media"].filter((g) => T.approval[g]).map((g) => [g, T.approval[g]]))));
    const idl = (id) => (X.identityDefs.find((d) => d.id === id) || { label: id }).label;
    view.append(card(`Identity: ${T.identityLabel ? `${T.identityLabel} (${T.identityStrength})` : "none yet"} · camp tone: ${label(T.campTone || "")}`,
      Charts.bar(Object.entries(T.identity).sort((a, b) => b[1] - a[1]).map(([k, v]) => ({ label: idl(k), value: v })), { labelW: 170, width: 520, rowH: 16 })));
    const grid = h("div", { class: "grid" });
    view.append(grid);
    grid.append(card(`Discipline (${T.incidentsThisSeason} incidents this season)`, UI.table([
      { label: "Date", get: (d) => d[0] }, { label: "Kind", get: (d) => label(d[1]) }, { label: "Player", get: (d) => person(d[2]).name }, { label: "Detail", get: (d) => d[3] }],
      T.discipline.slice().reverse().slice(0, 25))));
    grid.append(card("Exit interviews", UI.table([
      { label: "Date", get: (d) => d[0] }, { label: "Player", get: (d) => person(d[1]).name }, { label: "Said", get: (d) => d[2] }], T.exitInterviews.slice().reverse().slice(0, 25))));
    const mine = X.rivalries.filter((r) => r[0] === team || r[1] === team).sort((a, b) => b[2] - a[2]);
    view.append(card(`Rivalries — ${teamName(team)}`, Charts.bar(mine.map((r) => ({ label: teamName(r[0] === team ? r[1] : r[0]), value: r[2] })), { labelW: 170, width: 520, rowH: 16 })));
    const top = X.rivalries.slice().sort((a, b) => b[2] - a[2]).slice(0, 12);
    view.append(card("The league's fiercest rivalries", UI.table([
      { label: "Teams", get: (r) => `${teamName(r[0])} – ${teamName(r[1])}` }, { label: "Intensity", get: (r) => r[2], num: true }], top)));
  };
  // ---------------------------------------------------------------- Storyteller and news (MG30)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["story", "Storyteller"]);
  VIEWS.story = (view, args) => {
    intro(view, "Storyteller and news", "Do the stories come from what actually happened? Every event names its cause; major ones are spaced by the pacing slider and may come with a decision card. Press conferences only at big moments; the news feed and weekly recaps come from the same state.");
    if (!need(view, "franchise-story")) return;
    const X = DATA["franchise-story"];
    const team = args[0] && (args[0] === "all" || DATA.idx.team.get(args[0])) ? args[0] : "all";
    view.append(h("div", { class: "controls" }, control("Team", select([{ value: "all", label: "Whole league" }, ...teamOptions()], team, (v) => (location.hash = "story/" + v)))));
    view.append(h("p", { class: "note" }, `Settings: personality ${X.settings.personality}, pacing ${X.settings.pacing} of 5. Core cast: ${X.cast.map((id) => person(id).name).join(", ")}.`));
    const c = X.eventColumns, ci = (k) => c.indexOf(k);
    const events = X.events.filter((e) => team === "all" || e[ci("team")] === team).slice().reverse();
    view.append(wide(`Events (${events.length})`, UI.table([
      { label: "Date", get: (e) => e[ci("date")] }, { label: "Team", get: (e) => e[ci("team")] },
      { label: "Event", get: (e) => (X.eventLabels[e[ci("kind")]] || e[ci("kind")]) + (e[ci("major")] ? " ●" : "") },
      { label: "Who", get: (e) => e[ci("people")].map((id) => person(id).name).join(", ") }, { label: "Cause", get: (e) => e[ci("cause")] },
      { label: "Decision", get: (e) => (e[ci("card")] ? label(e[ci("choice")]) : "") }], events.slice(0, 120))));
    const pcs = X.pressConferences.filter((p) => team === "all" || p.team === team).slice().reverse();
    const grid = h("div", { class: "grid" });
    view.append(grid);
    grid.append(card(`Press conferences (${pcs.length})`, UI.table([
      { label: "Date", get: (p) => p.date }, { label: "Team", get: (p) => p.team }, { label: "Moment", get: (p) => p.moment },
      { label: "Tone", get: (p) => label(p.tone) }, { label: "Questions", get: (p) => p.questions.join(" / ") }], pcs.slice(0, 40))));
    const recaps = X.recaps.slice().reverse();
    grid.append(card("Weekly recaps", h("div", null, ...recaps.slice(0, 8).map((r) => h("div", { style: "margin-bottom:6px" }, h("b", null, `${r.season} week ${r.week}`), h("div", { class: "note" }, r.lines.join(" · ")))))));
    const news = X.news.filter((n) => team === "all" || n[1] === team).slice().reverse();
    view.append(wide(`News feed (${news.length})`, UI.table([
      { label: "Date", get: (n) => n[0] }, { label: "Kind", get: (n) => label(n[2]) }, { label: "Headline", get: (n) => n[4] }], news.slice(0, 150))));
  };
  // ---------------------------------------------------------------- League health over the run (MG23 soak)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["health", "League health"]);
  VIEWS.health = (view, args) => {
    intro(view, "League health", "Does the league stay believable for years? One snapshot per season at week 1: ages, rosters, cap, churn, retirements and free-agent prices; sanity checks against the targets; and whether every day stayed legal.");
    if (!need(view, "franchise-soak")) return;
    const X = DATA["franchise-soak"];
    const S = X.seasons;
    const inv = X.invariants;
    view.append(h("p", { class: inv.daysWithViolation ? "error" : "note" }, `Daily legality: ${inv.daysChecked} days checked, ${inv.daysWithViolation} with a roster or cap violation.`));
    const verdictCell = (c) => h("span", { style: c.verdict === "ok" ? "" : c.verdict === "FAIL" ? "color:var(--bad);font-weight:600" : "color:var(--warn)" }, c.verdict);
    view.append(wide("Sanity checks (the last 5 seasons, with trends)", UI.table([
      { label: "Area", get: (c) => c.group }, { label: "Check", get: (c) => c.check }, { label: "Value", get: (c) => c.value, num: true },
      { label: "Target", get: (c) => c.target }, { label: "Verdict", get: verdictCell }], X.checks)));
    if (!S.length) return;
    const pts = (f) => S.map((s) => [s.season, f(s)]);
    view.append(card("Mean age at week 1 (league and starters; target band 26.2–26.9)", Charts.line([
      { name: "League", points: pts((s) => s.age.mean), color: "var(--c1)", dots: true },
      { name: "Starters", points: pts((s) => s.age.startersMean), color: "var(--c2)", dots: true }],
      { refLines: [{ y: 26.2, label: "26.2", color: "var(--good)" }, { y: 26.9, label: "26.9", color: "var(--good)" }, { y: 27.3, label: "fail 27.3" }], xFmt: (x) => String(x) })));
    view.append(card("Share of rostered players aged 30+, 33+, 35+ (%)", Charts.line([
      { name: "30+", points: pts((s) => s.age.share30), color: "var(--c1)", dots: true },
      { name: "33+", points: pts((s) => s.age.share33), color: "var(--c2)", dots: true },
      { name: "35+", points: pts((s) => s.age.share35), color: "var(--c3)", dots: true }], { yMin: 0, refLines: [{ y: 19, label: "30+ target top 19 %", color: "var(--good)" }], xFmt: (x) => String(x) })));
    view.append(wide("Season by season", UI.table([
      { label: "Season", get: (s) => s.season }, { label: "Mean age", get: (s) => s.age.mean, num: true }, { label: "Starters", get: (s) => s.age.startersMean, num: true },
      { label: "30+ %", get: (s) => s.age.share30, num: true }, { label: "40+", get: (s) => s.age.n40, num: true }, { label: "Oldest", get: (s) => s.age.oldest, num: true },
      { label: "Rookies / team", get: (s) => s.age.rookiesPerTeam, num: true }, { label: "Mean ovr", get: (s) => s.meanOverall, num: true }, { label: "90+", get: (s) => s.n90, num: true },
      { label: "Cap use %", get: (s) => s.cap.usePctMean, num: true }, { label: "Dead %", get: (s) => s.cap.deadPctMean, num: true }, { label: "Over cap", get: (s) => s.cap.overCap, num: true },
      { label: "Signings", get: (s) => s.churn.sign, num: true }, { label: "Trades", get: (s) => s.churn.trades, num: true },
      { label: "Holdouts", get: (s) => s.churn.holdout + s.churn.hold_in, num: true }, { label: "Injuries", get: (s) => s.churn.injury, num: true },
      { label: "Retired", get: (s) => s.retired.n, num: true }, { label: "Median retire age", get: (s) => s.retired.medianAge, num: true }], S)));
    const rc = X.retirementColumns, ri = (k) => rc.indexOf(k);
    const played = X.retirements.filter((r) => r[ri("careerSeasons")] > 0);
    if (played.length) {
      view.append(card(`Retirement age of everyone who played (${played.length})`, Charts.histogram(played.map((r) => r[ri("age")]), { min: 21, max: 45, bins: 24 })));
      view.append(card("Career length of retired players (seasons with a game)", Charts.histogram(played.map((r) => r[ri("careerSeasons")]), { min: 0, max: 20, bins: 20 })));
    }
    const season = S.some((s) => String(s.season) === args[0]) ? Number(args[0]) : S[S.length - 1].season;
    const snap = S.find((s) => s.season === season);
    view.append(h("div", { class: "controls" }, control("Snapshot", select(S.map((s) => ({ value: String(s.season), label: String(s.season) })), String(season), (v) => (location.hash = "health/" + v)))));
    view.append(card(`Mean age by group, ${season}`, Charts.bar(Object.entries(snap.age.byGroup).map(([g, a]) => ({ label: g, value: a })), { labelW: 60, width: 460, rowH: 16 })));
    view.append(card(`Free-agent prices by position, the year to ${season} (APY as % of the cap)`, UI.table([
      { label: "Position", get: (e) => e[0] }, { label: "Signings", get: (e) => e[1].n, num: true },
      { label: "Top-5 mean %", get: (e) => e[1].top5Pct, num: true }, { label: "Median %", get: (e) => e[1].medianPct, num: true }],
      Object.entries(snap.faPrices).sort((a, b) => b[1].top5Pct - a[1].top5Pct))));
  };
  // ---------------------------------------------------------------- Talent flow (MG24T)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["talentflow", "Talent flow"]);
  VIEWS.talentflow = (view) => {
    intro(view, "Talent flow", "Where does the league's talent come from and go? Each season the change in mean rostered overall, split into the development of the players who stayed (natural growth, invested growth, soft-ceiling overshoot, decline, the cliff, everything else), the rookies and others who came in, and the players who retired or left.");
    if (!need(view, "franchise-soak")) return;
    const S = DATA["franchise-soak"].seasons.filter((s) => s.talentFlow && s.talentFlow.perPlayer);
    if (!S.length) { view.append(h("p", null, "Needs two or more seasons.")); return; }
    const parts = [["natural", "Natural growth"], ["invested", "Invested growth"], ["softCeiling", "Soft-ceiling overshoot"], ["decline", "Decline"], ["cliff", "Cliff"],
      ["stayersOther", "Stayers: other (injuries, in-season)"], ["rookiesIn", "Rookies in"], ["othersIn", "Others in"], ["retiredOut", "Retired out"], ["othersOut", "Others out"], ["sizeEffect", "Roster size"]];
    view.append(card("Mean rostered overall at week 1", Charts.line([{ name: "Mean overall", points: DATA["franchise-soak"].seasons.map((s) => [s.season, s.meanOverall]), color: "var(--c1)", dots: true }], { xFmt: (x) => String(x) })));
    view.append(wide("Change in mean overall, by source (points per rostered player)", UI.table([
      { label: "Season", get: (s) => s.season }, { label: "Change", get: (s) => s.talentFlow.meanChange, num: true },
      ...parts.map(([k, l]) => ({ label: l, get: (s) => s.talentFlow.perPlayer[k], num: true })),
      { label: "Above potential (n, mean by)", get: (s) => `${s.talentFlow.abovePotential.n} (${s.talentFlow.abovePotential.meanBy})` }], S)));
    const last = S.slice(-5);
    const avg = (k) => last.reduce((a, s) => a + s.talentFlow.perPlayer[k], 0) / last.length;
    view.append(card("Last 5 seasons, average per season", Charts.bar(parts.map(([k, l]) => ({ label: l, value: Math.round(avg(k) * 100) / 100 })), { labelW: 220, width: 560, rowH: 16 })));
    view.append(wide("Who came and went (counts and mean overall)", UI.table([
      { label: "Season", get: (s) => s.season }, { label: "Stayed", get: (s) => s.talentFlow.counts.stayed, num: true }, { label: "Stayers' change", get: (s) => s.talentFlow.means.stayersChange, num: true },
      { label: "Rookies in", get: (s) => `${s.talentFlow.counts.rookiesIn} (${s.talentFlow.means.rookiesIn})` },
      { label: "Others in", get: (s) => `${s.talentFlow.counts.othersIn} (${s.talentFlow.means.othersIn})` },
      { label: "Retired out", get: (s) => `${s.talentFlow.counts.retiredOut} (${s.talentFlow.means.retiredOut})` },
      { label: "Others out", get: (s) => `${s.talentFlow.counts.othersOut} (${s.talentFlow.means.othersOut})` }], S)));
  };
  // ---------------------------------------------------------------- Market: FA prices, veterans, trades by kind, class tiers (MG24M)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["market", "Market"]);
  VIEWS.market = (view, args) => {
    intro(view, "Market", "Free-agent prices by position over the last five seasons (APY as % of the cap) against the market model's own value; stars reaching free agency; when veterans 30+ sign; trades by kind; and each team's view of the coming classes by tier, against the truth.");
    if (!need(view, "franchise-soak")) return;
    const M = DATA["franchise-soak"].market || {};
    const S = DATA["franchise-soak"].seasons;
    const L = M.lastSeasons || {};
    const rows = Object.entries(L).sort((a, b) => b[1].top5Pct - a[1].top5Pct);
    view.append(wide(`Free-agent prices, seasons ${(M.seasons || []).join("–")} (APY as % of the cap)`, UI.table([
      { label: "Position", get: (e) => e[0] }, { label: "Signings", get: (e) => e[1].n, num: true },
      { label: "Top 5", get: (e) => e[1].top5Pct, num: true }, { label: "Top 10", get: (e) => e[1].top10Pct, num: true },
      { label: "Median", get: (e) => e[1].medianPct, num: true }, { label: "90th pct", get: (e) => e[1].p90Pct, num: true },
      { label: "Model value (top-5 overall, age 27)", get: (e) => e[1].modelTop5Pct, num: true },
      { label: "Top-5 overall / age", get: (e) => `${e[1].top5Overall} / ${e[1].top5Age}` }], rows)));
    const per = M.perSeason || {};
    const seasons = Object.keys(per).sort();
    const groups = [...new Set(seasons.flatMap((s) => Object.keys(per[s])))].sort();
    if (seasons.length) view.append(wide("Top-5 mean by season (% of the cap) — swings show here", UI.table([
      { label: "Position", get: (g) => g }, ...seasons.map((s) => ({ label: s, get: (g) => (per[s][g] ? per[s][g].top5Pct : ""), num: true }))], groups)));
    const stars = M.stars85 || {};
    const grid = h("div", { class: "grid" });
    view.append(grid);
    grid.append(card("Stars (85+): reached free agency vs tagged / extended", UI.table([
      { label: "Season", get: (e) => e[0] }, { label: "Reached FA", get: (e) => e[1].reachedFa, num: true },
      { label: "29 or under", get: (e) => e[1].aged29OrUnder ?? "", num: true }, { label: "Agreed early", get: (e) => e[1].agreedEarly ?? "", num: true },
      { label: "Re-signed", get: (e) => e[1].reSigned ?? "", num: true }, { label: "Moved", get: (e) => e[1].moved ?? "", num: true },
      { label: "Unsigned", get: (e) => e[1].unsigned ?? "", num: true },
      { label: "Tagged", get: (e) => e[1].tagged, num: true }, { label: "Extended (prev. 12 months)", get: (e) => e[1].extendedLastYear, num: true }], Object.entries(stars))));
    const vets = M.veterans30 || {};
    const phases = ["fa_week1", "fa_rest", "camp", "cutdown", "weeks1_4", "later", "never"];
    grid.append(card("Veterans 30+ on the market: when they signed (and their opening anchor)", UI.table([
      { label: "Season", get: (e) => e[0] }, { label: "Veterans", get: (e) => e[1].n, num: true }, { label: "Anchored", get: (e) => e[1].anchored ?? "", num: true }, { label: "Anchor % of market (anchored)", get: (e) => e[1].anchorMeanPct, num: true },
      ...phases.map((p) => ({ label: label(p), get: (e) => e[1].phases[p] || 0, num: true }))], Object.entries(vets))));
    view.append(wide("Trades by kind, per season", UI.table([
      { label: "Season", get: (s) => s.season }, { label: "Player trades", get: (s) => s.churn.playerTrades ?? "", num: true },
      { label: "of which deadline deals", get: (s) => s.churn.deadlineDeals ?? "", num: true }, { label: "Cap dumps", get: (s) => s.churn.capDumps ?? "", num: true },
      { label: "Pick trades", get: (s) => s.churn.pickTrades ?? "", num: true }, { label: "Holdouts", get: (s) => s.churn.holdout, num: true },
      { label: "Hold-ins", get: (s) => s.churn.hold_in, num: true }, { label: "Early core extensions", get: (s) => s.churn.core_extension ?? "", num: true }], S)));
    if (DATA["franchise-draft"] && DATA["franchise-draft"].classTiersNow) {
      const D = DATA["franchise-draft"];
      const team = args[0] && DATA.idx.team.get(args[0]) ? args[0] : DATA.league.teams[0].id;
      view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "market/" + v)))));
      const tierRows = [];
      for (const [y, yj] of Object.entries(D.classTiersNow))
        for (const [tier, t] of Object.entries(yj.tiers)) tierRows.push({ year: y, tier, truth: t.truth, pub: t.public, mine: t.teams[team], miss: yj.missPct[team] });
      for (const [y, h0] of Object.entries(D.classTiersAtDraft || {}))
        for (const [tier, t] of Object.entries(h0)) tierRows.push({ year: y + " (draft day)", tier, truth: t.truth, pub: t.public, mine: t.teams[team], miss: "" });
      const mark = (r) => (r.mine === r.truth ? "right" : r.mine ? "one step off" : "no view");
      view.append(wide(`Class quality by tier — ${teamName(team)}'s view vs the truth`, UI.table([
        { label: "Class", get: (r) => r.year }, { label: "Tier", get: (r) => ({ r1: "Round 1", r23: "Rounds 2–3", r47: "Rounds 4–7" })[r.tier] || r.tier },
        { label: "Truth", get: (r) => r.truth }, { label: "Our view", get: (r) => r.mine || "—" }, { label: "Read", get: mark },
        { label: "Pundits", get: (r) => r.pub || "—" }, { label: "Miss chance %", get: (r) => r.miss, num: true }], tierRows.reverse())));
      if (DATA["franchise-trades"]) {
        const mine = DATA["franchise-trades"].trades.filter((t) => (t.from === team || t.to === team) && t.pickValues && t.pickValues.length);
        view.append(wide(`Pick values in ${teamName(team)}'s trades (chart points as each side saw them)`, UI.table([
          { label: "Date", get: (t) => t.date }, { label: "Kind", get: (t) => t.kind }, { label: "With", get: (t) => (t.from === team ? t.to : t.from) },
          { label: "Picks: id (from's value / to's value)", get: (t) => t.pickValues.map((p) => `${p[0]} (${p[1]} / ${p[2]})`).join(", ") }], mine.slice().reverse())));
      }
    }
  };
  // ---------------------------------------------------------------- Trades (MG22)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["trades", "Trades"]);
  VIEWS.trades = (view, args) => {
    intro(view, "Trades", "Are trades believable? Each one with what both sides gave and got, valued in pick-chart points the way each team saw it; and each team's head pro scout report.");
    if (!need(view, "franchise-trades")) return;
    const X = DATA["franchise-trades"];
    const team = args[0] && DATA.idx.team.get(args[0]) ? args[0] : DATA.league.teams[0].id;
    view.append(h("div", { class: "controls" }, control("Pro scout report for", select(teamOptions(), team, (v) => (location.hash = "trades/" + v)))));
    const asset = (ps, picks) => [...ps.map((id) => `${person(id).name} (${person(id).position})`), ...picks].join(", ") || "—";
    view.append(wide(`Every trade (${X.trades.length})`, UI.table([
      { label: "Date", get: (t) => t.date }, { label: "Kind", get: (t) => label(t.kind || "player") }, { label: "Caller", get: (t) => t.from }, { label: "Caller gets", get: (t) => asset(t.toPlayers, t.toPicks) },
      { label: "Partner", get: (t) => t.to }, { label: "Partner gets", get: (t) => asset(t.fromPlayers, t.fromPicks) },
      { label: "Caller give / get", get: (t) => `${Math.round(t.fromGive)} / ${Math.round(t.fromGet)}` },
      { label: "Partner give / get", get: (t) => `${Math.round(t.toGive)} / ${Math.round(t.toGet)}` }], X.trades.slice().reverse())));
    const lines = X.scoutReports[team] || [];
    view.append(wide(`Head pro scout report — ${teamName(team)}`, UI.table([
      { label: "Kind", get: (l) => label(l[0]) }, { label: "Team", get: (l) => l[1] }, { label: "Note", get: (l) => l[3] },
      { label: "Est. cost", get: (l) => (l[4] ? Math.round(l[4]) : ""), num: true }], lines)));
  };
  // ---------------------------------------------------------------- Owner (MG31)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["owner", "Owner"]);
  VIEWS.owner = (view, args) => {
    intro(view, "Owner", "Who do you answer to? Each owner has a personality on five scales (read through a fog that clears over seasons), tiered goals and a multi-year vision, and a standing shown as a label with a trend. Low standing brings an emergency meeting; a spell at Very low, or a bad review, gets the GM fired.");
    if (!need(view, "franchise-owner")) return;
    const X = DATA["franchise-owner"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team];
    const arrow = { up: "↑", down: "↓", steady: "→" };
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "owner/" + v)))));
    view.append(card(`${teamName(team)} — owner standing: ${T.standingLabel} ${arrow[T.trend]} (GM season ${T.gmSeasons + 1})`, UI.table([
      { label: "Scale", get: (e) => `${X.scaleLabels[e[0]][0]} ↔ ${X.scaleLabels[e[0]][1]}` },
      { label: "GM's read", get: (e) => T.seen[e[0]], num: true }, { label: "Truth", get: (e) => e[1], num: true }], Object.entries(T.scales))));
    const vstat = (v) => (v.met === 1 ? "met" : v.met === 0 ? "missed" : v.mode === "count" ? `open (${v.progress} of ${v.need} so far)` : v.mode === "every" && v.progress ? `open (${v.progress} season(s) kept)` : "open");
    view.append(card(`Vision: ${T.vision.label}`, UI.kv([["Set", String(T.vision.since)], ["Deadline", String(T.vision.deadline)], ["How seasons count", label(T.vision.mode || "")], ["Status", vstat(T.vision)]])));
    view.append(card("Goals this season", UI.table([
      { label: "Tier", get: (g) => label(g.tier) }, { label: "Goal", get: (g) => g.label },
      { label: "Result", get: (g) => (g.met === 1 ? "met" : g.met === 0 ? "missed" : "open") }], T.goals)));
    const vrows = Object.entries(X.teams).map(([id, t]) => ({ id, t }));
    view.append(wide("Visions across the league", UI.table([
      { label: "Team", get: (r) => teamName(r.id) }, { label: "Vision", get: (r) => r.t.vision.label }, { label: "Set", get: (r) => r.t.vision.since, num: true },
      { label: "Deadline", get: (r) => r.t.vision.deadline, num: true }, { label: "Status", get: (r) => vstat(r.t.vision) },
      { label: "GM season", get: (r) => r.t.gmSeasons + 1, num: true }, { label: "Standing", get: (r) => r.t.standingLabel }], vrows)));
    view.append(wide("Reviews, meetings, talks", UI.table([
      { label: "Date", get: (l) => l[0] }, { label: "What", get: (l) => label(l[1]) }, { label: "Detail", get: (l) => l[2] }], T.log.slice().reverse())));
    view.append(wide(`Firings across the league (${X.firings.length})`, UI.table([
      { label: "Season", get: (f) => f[0] }, { label: "Date", get: (f) => f[1] }, { label: "Team", get: (f) => teamName(f[2]) },
      { label: "Role", get: (f) => f[3] }, { label: "Why", get: (f) => f[4] }], X.firings.slice().reverse())));
  };
  // ---------------------------------------------------------------- Business (MG32)
  TABS.splice(TABS.findIndex((t) => t[0] === "charts"), 0, ["business", "Business"]);
  VIEWS.business = (view, args) => {
    intro(view, "Business", "Where does the money come from, and where does it go? Revenue (TV shared equally; tickets from a demand model; premium seats; concessions; merchandise; playoff gates) makes the budget, less the owner's share. The owner sets a minimum and a maximum per area. Seven fan types make up fan confidence; the home crowd's atmosphere adds to home field.");
    if (!need(view, "franchise-business")) return;
    const X = DATA["franchise-business"];
    const team = args[0] && X.teams[args[0]] ? args[0] : DATA.league.teams[0].id;
    const T = X.teams[team];
    view.append(h("div", { class: "controls" }, control("Team", select(teamOptions(), team, (v) => (location.hash = "business/" + v)))));
    // league table
    const rows = Object.entries(X.teams).map(([id, t]) => ({ id, t, last: t.history.length ? t.history[t.history.length - 1] : t.books }));
    rows.sort((a, b) => b.last.revenue - a.last.revenue);
    view.append(wide(`League: last closed season (business layer: ${X.layer})`, UI.table([
      { label: "Team", get: (r) => teamName(r.id) }, { label: "Revenue $M", get: (r) => r.last.revenue, num: true }, { label: "Tickets", get: (r) => r.last.tickets, num: true },
      { label: "Merch", get: (r) => r.last.merch, num: true }, { label: "Player cash", get: (r) => r.last.playerCash, num: true }, { label: "Result $M", get: (r) => r.last.result, num: true },
      { label: "Fill %", get: (r) => r.last.fill, num: true }, { label: "Fans (dev value)", get: (r) => r.last.confidence, num: true }, { label: "Home-field advantage (dev value)", get: (r) => r.last.atmosphere, num: true }], rows)));
    const BV = (T.budget && T.budget.view) || { areas: [] };
    view.append(card(`${teamName(team)} — budget $${T.totalBudget}M (owner keeps ${T.ownerShare}%; priority: ${label(T.priority)})${BV.letter ? " — " + BV.letter : ""}`, UI.table([
      { label: "Area", get: (a) => a.label }, { label: "$M", get: (a) => a.money, num: true }, { label: "Floor", get: (a) => a.floor, num: true },
      { label: "Ceiling", get: (a) => a.ceiling, num: true }, { label: "Committed", get: (a) => a.committed, num: true }, { label: "Free", get: (a) => a.free, num: true }], BV.areas || [])));
    view.append(card(`Fan base ${T.fanBaseK}K — Fans: ${T.fansWord || T.confidence} · Home-field advantage: ${T.homeFieldWord || T.atmosphere} (#24 words; dev values ${T.confidence} / ${T.atmosphere})`, UI.table([
      { label: "Type", get: (e) => label(e[0]) }, { label: "Share %", get: (e) => e[1], num: true }, { label: "Satisfaction", get: (e) => T.satisfaction[e[0]], num: true }], Object.entries(T.mix))));
    view.append(card("Ticket demand curve (price vs the market reference)", UI.table([
      { label: "Price ×", get: (c) => c[0].toFixed(1) }, { label: "Fill %", get: (c) => c[1], num: true }, { label: "Gate $M", get: (c) => c[2], num: true }], T.curve)));
    view.append(card("Business staff", UI.table([
      { label: "Role", get: (s) => s.role }, { label: "Name", get: (s) => s.name }, { label: "Fit", get: (s) => s.fit, num: true },
      { label: "Trait", get: (s) => s.trait.label || "" }, { label: "Strength", get: (s) => s.trait.strength || "" }, { label: "Drawback", get: (s) => s.trait.drawback || "" }], T.staff)));
    view.append(wide("Seasons", UI.table([
      { label: "Season", get: (k) => k.season }, { label: "Revenue", get: (k) => k.revenue, num: true }, { label: "TV", get: (k) => k.tv, num: true },
      { label: "Tickets", get: (k) => k.tickets, num: true }, { label: "Suites", get: (k) => k.suites, num: true }, { label: "Concessions", get: (k) => k.concessions, num: true },
      { label: "Merch", get: (k) => k.merch, num: true }, { label: "Playoffs", get: (k) => k.playoffs, num: true }, { label: "Player cash", get: (k) => k.playerCash, num: true },
      { label: "Operations", get: (k) => k.operations, num: true }, { label: "Result", get: (k) => k.result, num: true }, { label: "Fill %", get: (k) => k.fill, num: true }], T.history.slice().reverse())));
    view.append(wide("Home gates this season", UI.table([
      { label: "Date", get: (g) => g[0] }, { label: "Opponent", get: (g) => teamName(g[1]) }, { label: "Playoff", get: (g) => (g[2] ? "yes" : "") },
      { label: "Price ×", get: (g) => g[3], num: true }, { label: "Attendance", get: (g) => g[4], num: true }, { label: "Capacity", get: (g) => g[5], num: true },
      { label: "Gate $M", get: (g) => g[6], num: true }, { label: "Atmosphere", get: (g) => g[7], num: true }], T.gates)));
  };
})();
