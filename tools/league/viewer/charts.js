// Chart helpers (V4). Each function returns an <svg class="chart"> element drawn with inline SVG,
// with axis labels and hover titles. No library. Colours are CSS variables so light / dark both work.
"use strict";

const Charts = (() => {
  const NS = "http://www.w3.org/2000/svg";

  function s(tag, attrs, ...kids) {
    const el = document.createElementNS(NS, tag);
    for (const [k, v] of Object.entries(attrs || {})) if (v != null) el.setAttribute(k, v);
    for (const kid of kids.flat()) if (kid != null) el.append(kid instanceof Node ? kid : document.createTextNode(String(kid)));
    return el;
  }
  const title = (text) => (text ? s("title", null, text) : null);
  const svg = (w, hgt, label) => s("svg", { class: "chart", viewBox: `0 0 ${w} ${hgt}`, width: w, height: hgt, role: "img", "aria-label": label || "chart" });
  const scale = (d0, d1, r0, r1) => (v) => (d1 === d0 ? (r0 + r1) / 2 : r0 + ((v - d0) / (d1 - d0)) * (r1 - r0));
  const fmt = (v) => (Math.abs(v) >= 1000 ? v.toLocaleString("en-US") : Number.isInteger(v) ? String(v) : v.toFixed(1));

  // "Nice" tick values between min and max.
  function ticks(min, max, count = 5) {
    if (max === min) return [min];
    const raw = (max - min) / count;
    const mag = Math.pow(10, Math.floor(Math.log10(raw)));
    const step = [1, 2, 2.5, 5, 10].map((m) => m * mag).find((x) => x >= raw) || raw;
    const out = [];
    for (let v = Math.ceil(min / step) * step; v <= max + 1e-9; v += step) out.push(Math.round(v * 1e6) / 1e6);
    return out;
  }

  // Axes for an x/y plot area; returns a <g>.
  function axes(x, y, xt, yt, box, xLabel, yLabel, xFmt = fmt) {
    const g = s("g", { class: "axis" });
    for (const t of yt) {
      g.append(s("line", { class: "gridline", x1: box.l, x2: box.r, y1: y(t), y2: y(t) }));
      g.append(s("text", { x: box.l - 6, y: y(t) + 4, "text-anchor": "end", class: "muted" }, fmt(t)));
    }
    for (const t of xt) g.append(s("text", { x: x(t), y: box.b + 14, "text-anchor": "middle", class: "muted" }, xFmt(t)));
    g.append(s("line", { x1: box.l, x2: box.r, y1: box.b, y2: box.b }));
    if (xLabel) g.append(s("text", { x: (box.l + box.r) / 2, y: box.b + 30, "text-anchor": "middle" }, xLabel));
    if (yLabel) g.append(s("text", { x: 12, y: (box.t + box.b) / 2, "text-anchor": "middle", transform: `rotate(-90 12 ${(box.t + box.b) / 2})` }, yLabel));
    return g;
  }

  // Horizontal bars: items [{label, value, color?, title?}]
  function bar(items, o = {}) {
    const labelW = o.labelW ?? 150, rowH = o.rowH ?? 20, w = o.width ?? 520, top = 4, bottom = o.xLabel ? 34 : 20;
    const hgt = top + items.length * rowH + bottom;
    const max = o.max ?? Math.max(...items.map((d) => d.value), 0);
    const min = o.min ?? 0;
    const x = scale(min, max, labelW, w - 40);
    const el = svg(w, hgt, o.label);
    const box = { l: labelW, r: w - 40, t: top, b: top + items.length * rowH };
    for (const t of ticks(min, max, 5)) {
      el.append(s("line", { class: "gridline", x1: x(t), x2: x(t), y1: box.t, y2: box.b }));
      el.append(s("text", { x: x(t), y: box.b + 14, "text-anchor": "middle", class: "muted" }, fmt(t)));
    }
    items.forEach((d, i) => {
      const yy = top + i * rowH;
      el.append(s("text", { x: labelW - 6, y: yy + rowH * 0.68, "text-anchor": "end" }, d.label));
      el.append(s("rect", { x: x(min), y: yy + 3, width: Math.max(1, x(d.value) - x(min)), height: rowH - 6, rx: 2, fill: d.color || o.color || "var(--c1)" }, title(d.title || `${d.label}: ${fmt(d.value)}`)));
      el.append(s("text", { x: x(d.value) + 4, y: yy + rowH * 0.68, class: "muted" }, (o.valueFmt || fmt)(d.value)));
    });
    if (o.xLabel) el.append(s("text", { x: (box.l + box.r) / 2, y: hgt - 4, "text-anchor": "middle" }, o.xLabel));
    return el;
  }

  // Histogram of numbers. markers: [{x, label, color}] vertical reference lines (e.g. guardrails).
  function histogram(values, o = {}) {
    const w = o.width ?? 520, hgt = o.height ?? 240, bins = o.bins ?? 20;
    const min = o.min ?? Math.min(...values), max = o.max ?? Math.max(...values);
    const width = (max - min) / bins || 1;
    const counts = new Array(bins).fill(0);
    for (const v of values) counts[Math.min(bins - 1, Math.max(0, Math.floor((v - min) / width)))]++;
    const box = { l: 44, r: w - 10, t: 10, b: hgt - (o.xLabel ? 40 : 24) };
    const x = scale(min, max, box.l, box.r);
    const ymax = Math.max(...counts, 1);
    const y = scale(0, ymax, box.b, box.t);
    const el = svg(w, hgt, o.label);
    el.append(axes(x, y, ticks(min, max, 6), ticks(0, ymax, 4), box, o.xLabel, o.yLabel || "count"));
    counts.forEach((c, i) => {
      const x0 = x(min + i * width), x1 = x(min + (i + 1) * width);
      el.append(s("rect", { x: x0 + 0.5, y: y(c), width: Math.max(0.5, x1 - x0 - 1), height: box.b - y(c), fill: o.color || "var(--c1)" },
        title(`${fmt(min + i * width)}–${fmt(min + (i + 1) * width)}: ${c}`)));
    });
    for (const m of o.markers || []) {
      el.append(s("line", { x1: x(m.x), x2: x(m.x), y1: box.t, y2: box.b, stroke: m.color || "var(--bad)", "stroke-width": 1.5, "stroke-dasharray": "4 3" }, title(m.label)));
      el.append(s("text", { x: x(m.x) + 4, y: box.t + 10 }, m.label));
    }
    return el;
  }

  // Lines: series [{name, points: [[x, y]], color?, width?, dash?, band?: [[x, lo, hi]]}]
  // refLines: [{y, label}] horizontal reference lines.
  function line(series, o = {}) {
    const w = o.width ?? 560, hgt = o.height ?? 300;
    const all = series.flatMap((d) => d.points.concat((d.band || []).flatMap(([bx, lo, hi]) => [[bx, lo], [bx, hi]])));
    const xs = all.map((p) => p[0]), ys = all.map((p) => p[1]).concat((o.refLines || []).map((r) => r.y));
    const xMin = o.xMin ?? Math.min(...xs), xMax = o.xMax ?? Math.max(...xs);
    const yMin = o.yMin ?? Math.floor(Math.min(...ys)), yMax = o.yMax ?? Math.ceil(Math.max(...ys));
    const box = { l: 44, r: w - (o.rightPad ?? 12), t: 10, b: hgt - (o.xLabel ? 40 : 24) };
    const x = scale(xMin, xMax, box.l, box.r), y = scale(yMin, yMax, box.b, box.t);
    const el = svg(w, hgt, o.label);
    el.append(axes(x, y, ticks(xMin, xMax, Math.min(10, xMax - xMin || 1)), ticks(yMin, yMax, 5), box, o.xLabel, o.yLabel, o.xFmt));
    for (const r of o.refLines || []) {
      el.append(s("line", { x1: box.l, x2: box.r, y1: y(r.y), y2: y(r.y), stroke: r.color || "var(--bad)", "stroke-dasharray": "4 3" }));
      el.append(s("text", { x: box.r - 4, y: y(r.y) - 4, "text-anchor": "end" }, r.label));
    }
    for (const d of series) {
      if (d.band && d.band.length) {
        const up = d.band.map(([bx, , hi]) => `${x(bx)},${y(hi)}`), down = d.band.slice().reverse().map(([bx, lo]) => `${x(bx)},${y(lo)}`);
        el.append(s("polygon", { points: up.concat(down).join(" "), fill: d.color || "var(--c1)", opacity: 0.15 }));
      }
    }
    for (const d of series) {
      const pts = d.points.map(([px, py]) => `${x(px)},${y(py)}`).join(" ");
      el.append(s("polyline", { points: pts, fill: "none", stroke: d.color || "var(--c1)", "stroke-width": d.width ?? 1.5, "stroke-dasharray": d.dash, opacity: d.opacity ?? 1, "stroke-linejoin": "round" }, title(d.name)));
      if (d.dots) for (const [px, py] of d.points) el.append(s("circle", { cx: x(px), cy: y(py), r: 2.5, fill: d.color || "var(--c1)" }, title(`${d.name}: ${fmt(px)} → ${fmt(py)}`)));
    }
    return el;
  }

  // Range bars with an optional marker — the fog view's building block.
  // items: [{label, lo, hi, marker?, color?, text?, title?}]; lo/hi null = unknown ("???").
  function band(items, o = {}) {
    const labelW = o.labelW ?? 150, rowH = o.rowH ?? 20, w = o.width ?? 560, textW = o.textW ?? 70;
    const min = o.min ?? 0, max = o.max ?? 99;
    const box = { l: labelW, r: w - textW, t: 4, b: 4 + items.length * rowH };
    const hgt = box.b + 22;
    const x = scale(min, max, box.l, box.r);
    const el = svg(w, hgt, o.label);
    for (const t of ticks(min, max, 5)) {
      el.append(s("line", { class: "gridline", x1: x(t), x2: x(t), y1: box.t, y2: box.b }));
      el.append(s("text", { x: x(t), y: box.b + 14, "text-anchor": "middle", class: "muted" }, fmt(t)));
    }
    items.forEach((d, i) => {
      const yy = box.t + i * rowH, mid = yy + rowH / 2;
      el.append(s("text", { x: labelW - 6, y: mid + 4, "text-anchor": "end" }, d.label));
      if (d.lo == null || d.hi == null) {
        el.append(s("line", { x1: x(min), x2: x(max), y1: mid, y2: mid, stroke: "var(--unknown)", "stroke-dasharray": "2 4" }, title(d.title || `${d.label}: unknown`)));
        el.append(s("text", { x: box.r + 6, y: mid + 4, class: "muted" }, d.text ?? "???"));
      } else {
        el.append(s("rect", { x: x(d.lo), y: yy + 4, width: Math.max(3, x(d.hi) - x(d.lo)), height: rowH - 8, rx: 3, fill: d.color || "var(--c1)", opacity: 0.45 },
          title(d.title || `${d.label}: ${d.lo}–${d.hi}`)));
        el.append(s("text", { x: box.r + 6, y: mid + 4 }, d.text ?? `${d.lo}–${d.hi}`));
      }
      if (d.marker != null) {
        const outside = !o.neutralMarker && d.lo != null && (d.marker < d.lo || d.marker > d.hi);
        el.append(s("circle", { cx: x(d.marker), cy: mid, r: 4, fill: outside ? "var(--bad)" : "var(--fg)", stroke: "var(--panel)", "stroke-width": 1.5 },
          title(`${d.label}: true ${d.marker}${outside ? " (outside the band)" : ""}`)));
      }
    });
    return el;
  }

  // Grid of cells: rows/cols are label arrays; cell(ri, ci) -> {fill, text, title} or null.
  function heatGrid(rows, cols, cell, o = {}) {
    const labelW = o.labelW ?? 110, cw = o.cellW ?? 30, ch = o.cellH ?? 20, top = o.headH ?? 20;
    const w = labelW + cols.length * cw + 2, hgt = top + rows.length * ch + 2;
    const el = svg(w, hgt, o.label);
    cols.forEach((c, ci) => el.append(s("text", { x: labelW + ci * cw + cw / 2, y: 14, "text-anchor": "middle", class: "muted" }, c)));
    rows.forEach((r, ri) => {
      const yy = top + ri * ch;
      el.append(s("text", { x: labelW - 6, y: yy + ch * 0.7, "text-anchor": "end" }, r));
      cols.forEach((_, ci) => {
        const c = cell(ri, ci);
        if (!c) return;
        el.append(s("rect", { x: labelW + ci * cw + 1, y: yy + 1, width: cw - 2, height: ch - 2, rx: 2, fill: c.fill || "var(--grid)", stroke: c.stroke, "stroke-width": c.stroke ? 2 : null }, title(c.title)));
        if (c.text) el.append(s("text", { x: labelW + ci * cw + cw / 2, y: yy + ch * 0.7, "text-anchor": "middle", style: c.textColor ? `fill:${c.textColor}` : null }, c.text));
      });
    });
    return el;
  }

  // Equirectangular map of points (no base map). points: [{id, lat, lon, label, color, title}]
  // links: [[idA, idB, {color, dash}]]. Splits into regions when there is a large empty gap in
  // longitude (e.g. North America and Europe) so neither half is squashed.
  function mapPoints(points, o = {}) {
    const w = o.width ?? 900, hgt = o.height ?? 420, pad = 30;
    const lons = points.map((p) => p.lon).sort((a, b) => a - b);
    let gapAt = -1, gap = 0;
    for (let i = 1; i < lons.length; i++) if (lons[i] - lons[i - 1] > gap) { gap = lons[i] - lons[i - 1]; gapAt = i; }
    const split = o.split !== false && gap > 40;
    const groups = split ? [lons.slice(0, gapAt), lons.slice(gapAt)] : [lons];
    const ranges = groups.map((g) => [g[0] - 3, g[g.length - 1] + 3]);
    const spans = ranges.map(([a, b]) => b - a);
    const gutter = split ? 40 : 0;
    const totalSpan = spans.reduce((a, b) => a + b, 0);
    const avail = w - 2 * pad - gutter * (ranges.length - 1);
    let offset = pad;
    const panels = ranges.map(([a, b], i) => { const pw = (spans[i] / totalSpan) * avail; const p = { a, b, x0: offset, x1: offset + pw }; offset += pw + gutter; return p; });
    const lats = points.map((p) => p.lat);
    const latMin = Math.min(...lats) - 3, latMax = Math.max(...lats) + 3;
    const y = scale(latMin, latMax, hgt - pad, pad);
    const proj = (p) => { const pn = panels.find((q) => p.lon >= q.a && p.lon <= q.b) || panels[0]; return [scale(pn.a, pn.b, pn.x0, pn.x1)(p.lon), y(p.lat)]; };
    const el = svg(w, hgt, o.label || "map");
    for (const pn of panels) {
      el.append(s("rect", { x: pn.x0, y: pad, width: pn.x1 - pn.x0, height: hgt - 2 * pad, fill: "none", stroke: "var(--line)", rx: 6 }));
      for (let lat = Math.ceil(latMin / 10) * 10; lat <= latMax; lat += 10) el.append(s("line", { class: "gridline", x1: pn.x0, x2: pn.x1, y1: y(lat), y2: y(lat) }));
      const lx = scale(pn.a, pn.b, pn.x0, pn.x1);
      for (let lon = Math.ceil(pn.a / 10) * 10; lon <= pn.b; lon += 10) {
        el.append(s("line", { class: "gridline", x1: lx(lon), x2: lx(lon), y1: pad, y2: hgt - pad }));
        el.append(s("text", { x: lx(lon), y: hgt - pad + 14, "text-anchor": "middle", class: "muted" }, `${Math.abs(lon)}°${lon < 0 ? "W" : "E"}`));
      }
      if (split) el.append(s("text", { x: (pn.x0 + pn.x1) / 2, y: pad - 10, "text-anchor": "middle", class: "muted" }, pn.b < -30 ? "North America" : "Europe"));
    }
    const byId = new Map(points.map((p) => [p.id, p]));
    for (const [a, b, st] of o.links || []) {
      const pa = byId.get(a), pb = byId.get(b);
      if (!pa || !pb) continue;
      const [x1, y1] = proj(pa), [x2, y2] = proj(pb);
      el.append(s("line", { x1, y1, x2, y2, stroke: (st && st.color) || "var(--muted)", "stroke-dasharray": (st && st.dash) || "3 3", opacity: 0.7 }, title(st && st.title)));
    }
    for (const p of points) {
      const [px, py] = proj(p);
      el.append(s("circle", { cx: px, cy: py, r: o.r ?? 6, fill: p.color || "var(--c1)", stroke: "var(--panel)", "stroke-width": 1.5 }, title(p.title || p.label)));
      if (p.label) el.append(s("text", { x: px + 8, y: py + 4 }, p.label));
    }
    return el;
  }

  // HTML legend: [{label, color}]
  function legend(items) {
    const div = document.createElement("div");
    div.className = "legend";
    for (const it of items) { const sp = document.createElement("span"); sp.style.setProperty("--sw", it.color); sp.textContent = it.label; div.append(sp); }
    return div;
  }

  return { bar, histogram, line, band, heatGrid, mapPoints, legend, ticks, scale };
})();
