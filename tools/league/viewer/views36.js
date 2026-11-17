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
})();
