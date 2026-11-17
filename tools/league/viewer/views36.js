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
    const pkgId = args[1] && f.packages.some((p) => p.id === args[1]) ? args[1] : f.packages[0].id;
    view.append(h("div", { class: "controls" },
      control("Team", select(teamOptions(), team, (v) => (location.hash = "depth/" + v + "/" + pkgId))),
      control("Package", select(f.packages.map((p) => ({ value: p.id, label: p.label + (p.side === "special" ? "" : ` (${Math.round(p.share * 100)} %)`) })), pkgId, (v) => (location.hash = "depth/" + team + "/" + v)))));
    const t = f.teams.find((x) => x.id === team);
    const pk = f.packages.find((p) => p.id === pkgId);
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
})();
