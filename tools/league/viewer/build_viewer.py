"""Build the self-contained report viewer: template + CSS + JS + every report JSON -> one index.html.

The data is embedded as <script type="application/json"> blocks because browsers block fetch() for
pages opened from disk (file://). The C++ report tool must do the same three marker replacements
(/*@@CSS@@*/, //@@JS@@, <!--@@DATA@@-->) when it writes docs/reports/index.html.

Usage:  py tools/league/viewer/build_viewer.py --json build/viewer-sample/json --out build/viewer-sample/index.html
"""
import argparse
import json
import os

HERE = os.path.dirname(os.path.abspath(__file__))
JS_FILES = ["charts.js", "viewer.js", "views.js", "views36.js"]  # order matters: viewer.js uses Charts, views.js uses both


def read(name):
    with open(os.path.join(HERE, name), encoding="utf-8") as f:
        return f.read()


def data_blocks(folder):
    blocks = []
    paths = []
    for root, _, files in os.walk(folder):
        for f in files:
            if f.endswith(".json"):
                paths.append(os.path.join(root, f))
    for path in sorted(paths, key=lambda p: os.path.relpath(p, folder).replace("\\", "/")):
        rel = os.path.relpath(path, folder).replace("\\", "/")[:-5]  # league, knowledge/NY, ...
        with open(path, encoding="utf-8") as f:
            doc = json.load(f)  # parse to be sure it is valid, then re-serialise compactly
        text = json.dumps(doc, ensure_ascii=False, separators=(",", ":"))
        text = text.replace("</", "<\\/").replace("<!--", "<\\u0021--")  # cannot close the script tag early
        blocks.append(f'<script type="application/json" id="data-{rel.replace("/", "-")}">{text}</script>')
    return "\n".join(blocks)


def build(json_dir, out):
    html = read("template.html")
    for marker, content in (("/*@@CSS@@*/", read("viewer.css")),
                            ("//@@JS@@", "\n".join(read(f) for f in JS_FILES)),
                            ("<!--@@DATA@@-->", data_blocks(json_dir))):
        if marker not in html:
            raise SystemExit(f"template is missing marker {marker}")
        html = html.replace(marker, content, 1)
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True)
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write(html)
    return len(html.encode("utf-8"))


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--json", required=True, help="folder with league.json, players.json, knowledge/…")
    ap.add_argument("--out", required=True, help="path of the index.html to write")
    a = ap.parse_args()
    size = build(a.json, a.out)
    print(f"wrote {a.out} ({size / 1e6:.1f} MB)")


if __name__ == "__main__":
    main()
