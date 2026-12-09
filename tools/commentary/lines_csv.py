"""Commentary lines <-> a spreadsheet (#110; Rob 2026-11-29: edit the lines in Excel).

    py tools/commentary/lines_csv.py export   writes data/commentary/lines.csv: one row per line
    py tools/commentary/lines_csv.py import   reads it back into the JSON files

Columns: file, id, event, speaker, when, line, settings. Edit the `line` text freely; add a row with an existing
file/id to add a variant; delete a row to drop one; a row with a new id makes a new rule (fill event, speaker,
when; `when` and `settings` are JSON as they appear in the files). Run footballcall_tests afterwards: it checks
every rule.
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
            when = json.loads(r["when"]) if r["when"].strip() else {}
            if when:
                rule["when"] = when
            if r.get("settings", "").strip():
                rule.update(json.loads(r["settings"]))
            rule["lines"] = []
            rules[r["id"]] = rule
        if r["line"].strip():
            rule["lines"].append(r["line"])
    for name, rules in files.items():
        out = {"rules": [dict((k, v) for k, v in rule.items() if k != "lines") | {"lines": rule["lines"]} for rule in rules.values()]}
        with open(os.path.join(DATA, name), "w", encoding="utf-8") as f:
            f.write('{"rules": [\n')
            f.write(",\n".join("  " + json.dumps(r, ensure_ascii=False) for r in out["rules"]))
            f.write("\n]}\n")
    print(f"wrote {sum(len(r) for r in files.values())} rules to {len(files)} files")


if __name__ == "__main__":
    if len(sys.argv) != 2 or sys.argv[1] not in ("export", "import"):
        print(__doc__)
        sys.exit(1)
    export() if sys.argv[1] == "export" else import_()
