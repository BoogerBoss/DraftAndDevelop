"""Commentary lines <-> a spreadsheet (#110; Rob 2026-11-29: edit the lines in Excel).

    py tools/commentary/lines_csv.py export   writes data/commentary/lines.csv: one row per line
    py tools/commentary/lines_csv.py import   reads it back into the JSON files

Columns: file, id, event, speaker, when, line, settings. Edit the `line` text freely; add a row with an existing
file/id to add a variant; delete a row to drop one; a row with a new id makes a new rule (fill event, speaker,
when; `when` and `settings` are JSON as they appear in the files). Run footballcall_tests afterwards: it checks
every rule. Only files whose content changed are rewritten (one rule a line, each rule's keys in the file's order),
so an export and import with no edits changes nothing.

    py tools/commentary/lines_csv.py selftest   checks that on a scratch copy (exit 1 if not)
"""
import csv
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DATA = os.path.normpath(os.path.join(HERE, "..", "..", "data", "commentary"))
CSV = os.path.join(DATA, "lines.csv")
CORE = ("id", "event", "speaker", "when", "lines")


def export():
    rows = []
    for name in sorted(os.listdir(DATA)):
        if not name.endswith(".json") or name == "check_exceptions.json":  # (the loader's exceptions, no lines)
            continue
        with open(os.path.join(DATA, name), encoding="utf-8") as f:
            data = json.load(f)
        for rule in data["rules"]:
            settings = {k: v for k, v in rule.items() if k not in CORE}
            for line in rule.get("lines", []):
                rows.append({"file": name, "id": rule["id"], "event": rule.get("event", ""), "speaker": rule.get("speaker", "pbp"),
                             "when": json.dumps(rule.get("when", {})), "line": line,
                             "settings": json.dumps(settings) if settings else ""})
    # utf-8-sig so Excel opens it as UTF-8
    with open(CSV, "w", encoding="utf-8-sig", newline="") as f:
        w = csv.DictWriter(f, fieldnames=["file", "id", "event", "speaker", "when", "line", "settings"])
        w.writeheader()
        w.writerows(rows)
    print(f"wrote {len(rows)} lines to {CSV}")


def import_():
    with open(CSV, encoding="utf-8-sig", newline="") as f:
        rows = list(csv.DictReader(f))
    files = {}  # file -> ordered rules
    for r in rows:
        if not r.get("id") or not r.get("file"):
            continue
        rules = files.setdefault(r["file"], {})
        rule = rules.get(r["id"])
        if rule is None:
            rule = {"id": r["id"], "event": r["event"], "speaker": r["speaker"] or "pbp"}
            rule["when"] = json.loads(r["when"]) if r["when"].strip() else {}
            if r.get("settings", "").strip():
                rule.update(json.loads(r["settings"]))
            rule["lines"] = []
            rules[r["id"]] = rule
        if r["line"].strip():
            rule["lines"].append(r["line"])
    written = 0
    for name, rules in files.items():
        path = os.path.join(DATA, name)
        orig = {}
        if os.path.exists(path):
            with open(path, encoding="utf-8") as f:
                orig = json.load(f)
        before = {r["id"]: r for r in orig.get("rules", [])}
        out_rules = []
        for rule in rules.values():
            old = before.get(rule["id"])
            if not rule["when"] and not (old and "when" in old):
                del rule["when"]  # (the file had no "when": export wrote {} for it)
            # the file's own key order where the rule was there before; "lines" last for a new rule
            order = list(old) if old else [k for k in rule if k != "lines"] + ["lines"]
            out_rules.append({k: rule[k] for k in order if k in rule} | {k: v for k, v in rule.items() if k not in order})
        out = dict(orig) | {"rules": out_rules}
        if out == orig:
            continue  # unchanged: the file stays as it is, byte for byte (a round trip changes nothing)
        with open(path, "w", encoding="utf-8") as f:
            f.write("{")
            for k, v in out.items():  # other keys first (a file's families), as they were
                if k != "rules":
                    f.write(json.dumps(k) + ": " + json.dumps(v, ensure_ascii=False) + ",\n ")
            f.write('"rules": [\n')
            f.write(",\n".join("  " + json.dumps(r, ensure_ascii=False) for r in out["rules"]))
            f.write("\n]}\n")
        written += 1
    print(f"read {sum(len(r) for r in files.values())} rules; rewrote {written} of {len(files)} files (the rest unchanged)")


def selftest():
    """The round trip on a scratch copy: no edits changes no byte; one edited line changes that rule's line only."""
    import filecmp
    import shutil
    import tempfile
    global DATA, CSV
    real = DATA
    with tempfile.TemporaryDirectory() as tmp:
        DATA = os.path.join(tmp, "commentary")
        CSV = os.path.join(DATA, "lines.csv")
        shutil.copytree(real, DATA)
        export()
        import_()
        os.remove(CSV)
        names = [n for n in os.listdir(real) if n.endswith(".json")]
        same = [n for n in names if filecmp.cmp(os.path.join(real, n), os.path.join(DATA, n), shallow=False)]
        ok = len(same) == len(names)
        print(f"round trip, no edits: {len(same)} of {len(names)} files byte-identical")
        export()
        with open(CSV, encoding="utf-8-sig", newline="") as f:
            rows = list(csv.DictReader(f))
        rows[0]["line"] += " (edited)"
        with open(CSV, "w", encoding="utf-8-sig", newline="") as f:
            w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
            w.writeheader()
            w.writerows(rows)
        import_()
        changed = [n for n in names if not filecmp.cmp(os.path.join(real, n), os.path.join(DATA, n), shallow=False)]
        a = json.load(open(os.path.join(real, rows[0]["file"]), encoding="utf-8"))
        b = json.load(open(os.path.join(DATA, rows[0]["file"]), encoding="utf-8"))
        for r in a["rules"]:
            if r["id"] == rows[0]["id"]:
                r["lines"][0] += " (edited)"
        one = changed == [rows[0]["file"]] and a == b
        print(f"one line edited: files changed {changed}; content as expected: {a == b}")
    DATA = real
    return ok and one


if __name__ == "__main__":
    if len(sys.argv) != 2 or sys.argv[1] not in ("export", "import", "selftest"):
        print(__doc__)
        sys.exit(1)
    if sys.argv[1] == "selftest":
        sys.exit(0 if selftest() else 1)
    export() if sys.argv[1] == "export" else import_()
