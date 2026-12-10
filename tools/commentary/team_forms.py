"""Team names by their place in the sentence (review 2026-12-08, 4a, phase 1).

Every "the {team}" / "The {team}" in data/commentary/*.json becomes a position token that says exactly what it said
before ("the Forge"), so the booth can later choose a form by position (city, nickname, pronoun):

  {off.s}  subject, the verb agrees with a plural ("the Forge have")      -> nickname / "they"
  {off.v}  subject, the verb is the same either way ("the Forge will")    -> nickname / city / "they"
  {off.o}  object, after a preposition or a verb ("against the Forge")    -> nickname / city / "them"
  {off.t}  a tag or a fragment ("Advantage, the Forge.")                  -> nickname / city
  {off.a}  attributive ("the Forge quarterback")                          -> nickname / city
  {off.p}  possessive ("the Forge's")                                     -> nickname / city / "their"
  {off.d}  a call's tag, no article ("Touchdown {off.d}!")                -> nickname / city / left out

A capital first letter ({Off.s}) starts the sentence ("The Forge", "They"). Anything the script can't place stays
"the {off}" (always the nickname) and goes on the review list.

  py tools/commentary/team_forms.py            # dry run: counts and the review list
  py tools/commentary/team_forms.py --write    # rewrite the files
"""
import json
import re
import sys
from collections import Counter
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LINES = ROOT / "data" / "commentary"

TEAMS = ("home away trailer other leader team flagged trailer_before top_team tl_team tl_other stakes_out stakes_in "
         "receiving payoff_team off more_yards mom_team mom_other leader_before kicking key_team key_other iv_team "
         "iv_other inj_team inj_other hot_team fewer_yards fav dog def cold_team caller").split()

# the word after the team
NOUNS = set("""quarterback line defense front defender defenders offense safeties safety secondary linebackers linebacker
blocker blockers rusher rushers protection coverage sideline rookie rookies receiver receivers kicker offensive edge
blocking veterans trainers rotation pursuit medical linemen lineman corners corner coaches coach backups backfield
special film ground timeout side list plan points drive drives fans crowd bench staff locker season record defensive
punter returner huddle o-line d-line running passing tight backs wideouts players player starters starter""".split())
SAFE_VERBS = set("""will can could would should may might must had won took came got made went sent picked lost gave
played wanted needed knew kept rallied showed did ran held jumped called brought walked saw deferred bit stopped stayed
stood spun spent split spread punched recovered rotated rushed scored sat climbed changed crossed covered blitzed
backed blocked finished filled flew expected missed trusted turned threw opened answered""".split())
PLURAL_VERBS = set("""are have haven don aren were start take get lead come keep go need win head give stop want lose hold
recover stay know trail sit cover bring face finish move load live let fall pull say sniff spend stretch rotate replace
roll send share see score earn add begin break burn chase clinch close control count decide decline disguise do follow
leave lean rank return touch try turn use""".split())
ADVERBS = set("still already never just only also again now really".split())
OBJ_NEXT = set("""and at to in on today with over behind ahead inside against since without before again once twice yet if
up this there out off a the it their one twenty forty ten so but this all""".split())
PREPS = set("""against for to by from with of over past behind than on at into about like between beat beats beaten gave
give gives keep keeps kept held hold holds stop stops stopped put puts let lets help helps hurt hurts cost costs leave
leaves left make makes made take takes took send sent tell tells give face faces faced facing played play plays
playing meet meets met trail trails trailed lead leads led favors favor upset upsets visit visits visiting host hosts
hosting beating have has had leaves leave toward towards versus vs. vs among behind past through after before around like under""".split())
BOUNDARY_WORDS = set("and but so when if because that while as until unless whether how why where then now after before "
                     "since once though although or think bet guess hope sure means mean feel believe say says know knows knew".split())

TAG = re.compile(r"\b([Tt]ouchdown|[Ff]irst down) \{(off|def)\}")
TOKEN = re.compile(r"\b([Tt])he \{(" + "|".join(TEAMS) + r")\}")


def classify(text, m):
    """The form for one match, or None (review)."""
    before = text[: m.start()]
    after = text[m.end():]
    prev = re.search(r"([\w.']+)\W*$", before)
    prev_word = prev.group(1).lower() if prev else ""
    if re.search(r"[.!?:;,]\s*$", before):  # a new sentence or clause: the word before isn't its verb or preposition
        prev_word = ""
    at_start = before.strip() == "" or re.search(r"[.!?:;,\"(—-]\s*$", before) is not None or prev_word in BOUNDARY_WORDS
    if after.startswith("'s") or after.startswith("' "):
        return "p"
    w = re.match(r" ([A-Za-z'-]+)", after)
    if not w:  # punctuation or the end of the line
        if prev_word in PREPS:
            return "o"
        return "t"
    word = w.group(1).lower().split("'")[0]
    nxt = re.match(r" [A-Za-z'-]+ ([A-Za-z'-]+)", after)
    word2 = nxt.group(1).lower().split("'")[0] if nxt else ""
    if word in NOUNS:
        return "a"
    if prev_word in PREPS:
        return "o"
    if at_start and (after.startswith(", ") or word in ("at", "and", "or")):
        return "t"
    if at_start:
        if word in SAFE_VERBS:
            return "v"
        if word in PLURAL_VERBS:
            return "s"
        if word in ADVERBS and word2 in SAFE_VERBS:
            return "v"
        if word in ADVERBS and word2 in PLURAL_VERBS:
            return "s"
        return None
    if word in OBJ_NEXT and prev_word in PREPS:
        return "o"
    return None


def rewrite(text, counts, review, where):
    out = []
    last = 0
    for m in TOKEN.finditer(text):
        form = classify(text, m)
        out.append(text[last:m.start()])
        if form is None:
            out.append(m.group(0))
            review.append(f"{where}: {text[:m.start()]}[[{m.group(0)}]]{text[m.end():]}")
        else:
            base = m.group(2)
            name = base[0].upper() + base[1:] if m.group(1) == "T" else base
            out.append("{" + name + "." + form + "}")
            counts[form] += 1
        last = m.end()
    out.append(text[last:])
    return "".join(out)


def walk(node, counts, review, where):
    if isinstance(node, str):
        return rewrite(node, counts, review, where)
    if isinstance(node, list):
        return [walk(x, counts, review, where) for x in node]
    if isinstance(node, dict):
        rid = node.get("id", where)
        return {k: (v if k in ("id", "pattern", "event", "speaker", "slot", "topic") else walk(v, counts, review, rid))
                for k, v in node.items()}
    return node


def main():
    write = "--write" in sys.argv
    counts, review = Counter(), []
    for f in sorted(LINES.glob("*.json")):
        if f.name == "check_exceptions.json":  # (the loader's exceptions, no lines)
            continue
        raw = f.read_text(encoding="utf-8")
        j = json.loads(raw)
        new = walk(j, counts, review, f.name)
        counts["d"] += len(TAG.findall(raw))
        if write and new != j:
            # the files keep their one-rule-a-line layout: rewrite the matches in the raw text the same way
            text = TOKEN.sub(lambda m: _sub_raw(raw, m), raw)
            f.write_text(TAG.sub(lambda m: m.group(1) + " {" + m.group(2) + ".d}", text), encoding="utf-8")
    print("forms:", dict(sorted(counts.items())), "total", sum(counts.values()), "review", len(review))
    for r in review:
        print("  " + r)
    if "--report" in sys.argv:
        out = ROOT / "docs" / "reports" / "team-forms-review.txt"
        out.write_text("Team names the phase 1 script could not place (review 2026-12-08, 4a). Each stays \"the {team}\",\n"
                       "always the nickname, until it is placed by hand. [[ ]] marks the one in question.\n\n"
                       + f"Placed: {dict(sorted(counts.items()))}, total {sum(counts.values())}; to review: {len(review)}\n\n"
                       + "\n".join(review) + "\n", encoding="utf-8")
        print("wrote", out)


def _sub_raw(raw, m):
    # classify on the JSON string the match sits in (from its opening quote to its closing one)
    s = raw.rfind('"', 0, m.start())
    while s > 0 and raw[s - 1] == "\\":
        s = raw.rfind('"', 0, s - 1)
    e = m.end()
    while True:
        e = raw.find('"', e)
        if e < 0 or raw[e - 1] != "\\":
            break
        e += 1
    text = raw[s + 1:e]
    inner = TOKEN.finditer(text)
    for im in inner:
        if s + 1 + im.start() == m.start():
            form = classify(text, im)
            if form is None:
                return m.group(0)
            base = m.group(2)
            name = base[0].upper() + base[1:] if m.group(1) == "T" else base
            return "{" + name + "." + form + "}"
    return m.group(0)


if __name__ == "__main__":
    main()
