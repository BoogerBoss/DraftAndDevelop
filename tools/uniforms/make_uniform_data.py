# One-off: writes data/uniforms/<slot>.json for the 32 teams (jersey v2 step 4). Invented looks (Rob 2026-12-13).
import json, os, sys
OUT = sys.argv[1]
os.makedirs(OUT, exist_ok=True)
P, S, W, K = "primary", "secondary", "white", "black"

def kit(jersey, numbers, outline, pants, socks, sleeves, sleeveCol, sleeveCol2=None, collar=None, pantsStripe="none",
        sockStripe="none", nameplate="none", shell=P, mask=S, hstripe="single", hstripeCol=None, logo=True, finish="gloss"):
    return {"jersey": jersey, "numbers": numbers, "outline": outline, "pants": pants, "pantsStripe": pantsStripe,
            "socks": socks, "sockStripe": sockStripe,
            "sleeves": {"style": sleeves, "colour": sleeveCol, "colour2": sleeveCol2 or sleeveCol},
            "collar": collar or numbers, "nameplate": nameplate,
            "helmet": {"shell": shell, "facemask": mask, "stripe": hstripe, "stripeColour": hstripeCol or mask, "logo": logo, "finish": finish}}

T = {}
# slot: (font, note, home, away, alternate)
T["NY"] = ("modern", "charcoal and amber, the lit windows as an amber outline",
    kit(P, S, W, "#C9CCCF", P, "double", S, W, pantsStripe=S, sockStripe=S, hstripe="double", hstripeCol=S),
    kit(W, P, S, P, P, "double", P, S, pantsStripe=S, sockStripe=S, hstripe="double", hstripeCol=S),
    kit(K, S, "none", K, K, "none", S, collar=S, shell=K, mask=S, hstripe="none", finish="matte"))
T["BOS"] = ("serif", "brick red and cream, colonial piping",
    kit(P, S, "none", S, P, "triple", S, collar=S, pantsStripe=P, sockStripe=S, mask="#9A9EA2", hstripe="single", hstripeCol=S),
    kit(S, P, "none", P, S, "triple", P, collar=P, pantsStripe=S, sockStripe=P, mask="#9A9EA2", hstripe="single", hstripeCol=S),
    kit("#5A1F17", S, P, S, "#5A1F17", "single", S, mask=S, shell="#5A1F17", hstripe="none"))
T["PHI"] = ("serif", "Continental blue and buff, a throwback cut",
    kit(P, S, W, S, P, "double", S, W, pantsStripe=P, sockStripe=S, hstripe="double", hstripeCol=S),
    kit(W, P, S, S, P, "double", P, S, pantsStripe=P, sockStripe=S, hstripe="double", hstripeCol=S),
    kit(S, P, "none", P, S, "single", P, shell=S, mask=P, hstripe="single", hstripeCol=P))
T["TOR"] = ("block", "forest green, the voyageurs' red sash across the sleeves",
    kit(P, W, S, W, P, "sash", S, collar=S, pantsStripe=S, sockStripe=S, mask=W, hstripe="wide", hstripeCol=S),
    kit(W, P, S, P, P, "sash", S, collar=P, pantsStripe=S, sockStripe=S, mask=W, hstripe="wide", hstripeCol=S),
    kit(S, W, P, W, S, "sash", P, shell=S, mask=W, hstripe="wide", hstripeCol=P))
T["DC"] = ("block", "red, navy and white, stars on the shoulder",
    kit(P, W, S, W, P, "tv", W, collar=S, pantsStripe=S, sockStripe=W, shell=W, mask=S, hstripe="double", hstripeCol=P),
    kit(W, P, S, S, S, "tv", P, collar=S, pantsStripe=P, sockStripe=P, shell=W, mask=S, hstripe="double", hstripeCol=P),
    kit(S, W, P, S, S, "single", P, shell=S, mask=P, hstripe="single", hstripeCol=P))
T["BAL"] = ("serif", "deep purple and brass, a sailor's double piping",
    kit(P, S, W, W, P, "double", S, collar=S, pantsStripe=P, sockStripe=S, mask=S, hstripe="single", hstripeCol=S),
    kit(W, P, S, P, P, "double", P, S, pantsStripe=S, sockStripe=S, mask=S, hstripe="single", hstripeCol=S),
    kit(K, S, P, K, K, "single", S, shell=K, mask=S, hstripe="none", finish="matte"))
T["PIT"] = ("block", "black with molten-orange numbers",
    kit(P, S, W, S, P, "triple", S, W, pantsStripe=P, sockStripe=S, shell=K, mask=S, hstripe="single", hstripeCol=S),
    kit(W, K, S, K, K, "triple", K, S, pantsStripe=S, sockStripe=S, shell=K, mask=S, hstripe="single", hstripeCol=S),
    kit(S, K, W, K, K, "none", K, shell=S, mask=K, hstripe="single", hstripeCol=K))
T["CLE"] = ("condensed", "iron grey and white, an ore-red accent",
    kit("#3A3D40", W, "#8A2A1E", "#3A3D40", "#3A3D40", "double", W, "#8A2A1E", pantsStripe=W, sockStripe=W, shell="#53565A", mask=W, hstripe="double", hstripeCol=W),
    kit(W, "#3A3D40", "#8A2A1E", "#3A3D40", "#3A3D40", "double", "#3A3D40", "#8A2A1E", pantsStripe=W, sockStripe=W, shell="#53565A", mask=W, hstripe="double", hstripeCol=W),
    kit("#8A2A1E", W, "#3A3D40", W, "#8A2A1E", "single", W, shell="#53565A", mask="#8A2A1E", hstripe="single", hstripeCol="#8A2A1E"))
T["MIA"] = ("modern", "teal at home (the dark set), sun-gold trim",
    kit(S, W, P, W, S, "tv", P, W, pantsStripe=S, sockStripe=P, shell=W, mask=S, hstripe="double", hstripeCol=P),
    kit(W, S, P, W, S, "tv", S, P, pantsStripe=S, sockStripe=P, shell=W, mask=S, hstripe="double", hstripeCol=P),
    kit(P, S, W, S, P, "none", S, shell=P, mask=S, hstripe="single", hstripeCol=S))
T["ATL"] = ("modern", "flame red with a copper fade on the sleeves",
    kit(P, W, S, K, P, "fade", S, K, pantsStripe=S, sockStripe=S, shell=K, mask=S, hstripe="single", hstripeCol=P),
    kit(W, P, S, K, K, "fade", P, S, pantsStripe=P, sockStripe=S, shell=K, mask=S, hstripe="single", hstripeCol=P),
    kit(K, P, S, K, K, "fade", P, S, shell=K, mask=P, hstripe="none", finish="matte"))
T["CAR"] = ("serif", "emerald and copper, a horseshoe-shaped collar band",
    kit(P, W, S, W, P, "double", S, collar=S, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(W, P, S, P, P, "double", P, S, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(S, W, P, W, S, "single", P, shell=S, mask=P, hstripe="single", hstripeCol=P, finish="matte"))
T["NSH"] = ("serif", "denim blue and parchment, piping like a guitar's binding",
    kit(P, S, "none", S, P, "double", S, collar=S, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="double", hstripeCol=S),
    kit(S, P, "none", P, S, "double", P, collar=P, pantsStripe=S, sockStripe=P, shell=P, mask=S, hstripe="double", hstripeCol=S),
    kit(K, S, P, K, K, "single", S, shell=K, mask=S, hstripe="single", hstripeCol=S))
T["LON"] = ("serif", "royal blue and white, a thin red accent like a guardsman's",
    kit(P, W, "#C8102E", W, P, "triple", W, "#C8102E", pantsStripe=P, sockStripe=W, shell=P, mask=W, hstripe="double", hstripeCol=W),
    kit(W, P, "#C8102E", P, P, "triple", P, "#C8102E", pantsStripe=W, sockStripe=W, shell=P, mask=W, hstripe="double", hstripeCol=W),
    kit("#0F1E4A", W, P, "#0F1E4A", "#0F1E4A", "single", W, shell="#0F1E4A", mask=W, hstripe="single", hstripeCol=W))
T["MUN"] = ("condensed", "black and gold, a monk's habit plain front",
    kit(P, S, "none", S, P, "single", S, collar=S, pantsStripe=P, sockStripe=S, shell=K, mask=S, hstripe="single", hstripeCol=S),
    kit(W, K, S, K, K, "single", S, collar=K, pantsStripe=S, sockStripe=S, shell=K, mask=S, hstripe="single", hstripeCol=S),
    kit(S, K, "none", K, S, "none", K, shell=S, mask=K, hstripe="none"))
T["PAR"] = ("modern", "violet and silver, a silver shimmer on the shoulders",
    kit(P, S, W, S, P, "tv", S, collar=S, pantsStripe=P, sockStripe=S, shell=S, mask=P, hstripe="single", hstripeCol=P, finish="chrome"),
    kit(W, P, S, S, P, "tv", P, collar=P, pantsStripe=P, sockStripe=S, shell=S, mask=P, hstripe="single", hstripeCol=P, finish="chrome"),
    kit(K, S, P, K, K, "none", S, shell=K, mask=S, hstripe="none", finish="matte"))
T["MAD"] = ("serif", "royal crimson and gold, a crown-gold collar",
    kit(P, S, W, W, P, "double", S, collar=S, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="double", hstripeCol=S),
    kit(W, P, S, S, P, "double", P, S, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="double", hstripeCol=S),
    kit(S, P, "none", P, S, "single", P, shell=S, mask=P, hstripe="single", hstripeCol=P))
T["CHI"] = ("block", "steel blue and white, a whiteout swirl on the sleeve",
    kit(P, W, "#14213D", W, P, "triple", W, "#14213D", pantsStripe=P, sockStripe=W, shell=W, mask=P, hstripe="wide", hstripeCol=P),
    kit(W, P, "#14213D", P, P, "triple", P, "#14213D", pantsStripe=W, sockStripe=W, shell=W, mask=P, hstripe="wide", hstripeCol=P),
    kit("#14213D", W, P, W, "#14213D", "none", W, shell="#14213D", mask=W, hstripe="single", hstripeCol=P))
T["DET"] = ("condensed", "chrome helmets, a red grille stripe; red is the dark set",
    kit(S, W, K, P, S, "double", P, W, pantsStripe=S, sockStripe=P, shell=P, mask=K, hstripe="wide", hstripeCol=S, finish="chrome"),
    kit(W, S, K, P, S, "double", S, P, pantsStripe=S, sockStripe=P, shell=P, mask=K, hstripe="wide", hstripeCol=S, finish="chrome"),
    kit(K, P, S, K, K, "single", P, shell=K, mask=P, hstripe="wide", hstripeCol=S, finish="gloss"))
T["MIN"] = ("serif", "pine green and birch tan, a lumberjack's plaid-red accent",
    kit(P, S, W, S, P, "double", S, W, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(W, P, S, S, P, "double", P, S, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit("#8B2E2E", S, K, S, "#8B2E2E", "single", S, shell=P, mask=S, hstripe="none", finish="matte"))
T["CIN"] = ("serif", "royal purple and gold, a crown at the collar",
    kit(P, S, W, S, P, "triple", S, W, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="double", hstripeCol=S),
    kit(W, P, S, S, P, "triple", P, S, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="double", hstripeCol=S),
    kit(K, S, P, K, K, "single", S, shell=K, mask=S, hstripe="single", hstripeCol=S))
T["KC"] = ("condensed", "storm slate and sky blue, a funnel stripe on the sleeve",
    kit(P, S, W, W, P, "fade", S, W, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(W, P, S, P, P, "fade", P, S, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(S, P, W, P, S, "none", P, shell=S, mask=P, hstripe="single", hstripeCol=P))
T["STL"] = ("block", "navy and arrow red, the Arch's steel on the helmet",
    kit(P, W, S, "#B8BCC0", P, "double", S, W, pantsStripe=S, sockStripe=S, shell="#B8BCC0", mask=P, hstripe="double", hstripeCol=S),
    kit(W, P, S, "#B8BCC0", P, "double", P, S, pantsStripe=S, sockStripe=S, shell="#B8BCC0", mask=P, hstripe="double", hstripeCol=S),
    kit(S, W, P, W, S, "single", P, shell=S, mask=W, hstripe="single", hstripeCol=P))
T["DEN"] = ("serif", "earth brown at home (the dark set), gold-pan gold",
    kit(S, P, W, P, S, "double", P, W, pantsStripe=S, sockStripe=P, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(W, S, P, P, S, "double", S, P, pantsStripe=S, sockStripe=P, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(P, S, W, S, P, "single", S, shell=S, mask=P, hstripe="single", hstripeCol=P))
T["LV"] = ("modern", "black with neon-pink numbers and a glow outline",
    kit(P, S, W, P, P, "tv", S, collar=S, pantsStripe=S, sockStripe=S, shell=K, mask=S, hstripe="single", hstripeCol=S, finish="gloss"),
    kit(W, K, S, K, K, "tv", K, S, pantsStripe=S, sockStripe=S, shell=K, mask=S, hstripe="single", hstripeCol=S),
    kit("#3A3A3A", S, K, K, K, "none", S, shell="#3A3A3A", mask=S, hstripe="none", finish="matte"))
T["DAL"] = ("block", "midnight navy at home (the dark set), saddle tan pants",
    kit(S, W, P, P, S, "double", P, W, pantsStripe=S, sockStripe=P, shell=P, mask=S, hstripe="double", hstripeCol=S),
    kit(W, S, P, P, S, "double", S, P, pantsStripe=S, sockStripe=P, shell=P, mask=S, hstripe="double", hstripeCol=S),
    kit(P, S, W, W, S, "single", S, shell=W, mask=S, hstripe="single", hstripeCol=P))
T["HOU"] = ("modern", "oil black with a teal sheen",
    kit(P, S, W, S, P, "fade", S, W, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S, finish="chrome"),
    kit(W, P, S, P, P, "fade", P, S, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S, finish="chrome"),
    kit(S, P, W, P, S, "none", P, shell=S, mask=P, hstripe="single", hstripeCol=P))
T["NO"] = ("serif", "bayou purple and moss green, gator-scale piping",
    kit(P, W, S, S, P, "double", S, W, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(W, P, S, P, P, "double", P, S, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(S, W, P, K, S, "single", P, shell=S, mask=P, hstripe="none", finish="matte"))
T["MEX"] = ("condensed", "quetzal green with a red breast panel collar",
    kit(P, W, S, W, P, "triple", S, W, collar=S, pantsStripe=S, sockStripe=S, shell=P, mask=W, hstripe="double", hstripeCol=S),
    kit(W, P, S, P, P, "triple", P, S, collar=S, pantsStripe=S, sockStripe=S, shell=P, mask=W, hstripe="double", hstripeCol=S),
    kit(S, W, P, W, S, "single", P, shell=S, mask=W, hstripe="single", hstripeCol=P))
T["LA"] = ("modern", "midnight navy and comet cyan, a streak down the sleeve",
    kit(P, S, W, W, P, "fade", S, W, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(W, P, S, P, P, "fade", P, S, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(K, S, P, K, K, "none", S, shell=K, mask=S, hstripe="single", hstripeCol=S, finish="matte"))
T["BAY"] = ("condensed", "fog grey and bridge orange; orange is the dark set",
    kit(S, W, "#3A3D40", P, S, "double", W, "#3A3D40", pantsStripe=S, sockStripe=W, shell=P, mask=S, hstripe="wide", hstripeCol=S),
    kit(W, S, "#3A3D40", P, S, "double", S, "#3A3D40", pantsStripe=S, sockStripe=W, shell=P, mask=S, hstripe="wide", hstripeCol=S),
    kit("#3A3D40", S, P, P, "#3A3D40", "single", S, shell="#3A3D40", mask=S, hstripe="single", hstripeCol=S))
T["SEA"] = ("block", "evergreen and gold, a mountain-ridge collar",
    kit(P, S, W, S, P, "double", S, W, pantsStripe=P, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(W, P, S, P, P, "double", P, S, pantsStripe=S, sockStripe=S, shell=P, mask=S, hstripe="single", hstripeCol=S),
    kit(K, S, P, K, K, "single", S, shell=K, mask=S, hstripe="single", hstripeCol=S, finish="matte"))
T["VAN"] = ("condensed", "orca black and white, a white saddle patch on the shoulders",
    kit(P, W, "#3F7C9B", W, P, "tv", W, collar=W, pantsStripe=P, sockStripe=W, shell=K, mask=W, hstripe="single", hstripeCol=W),
    kit(W, K, "#3F7C9B", K, K, "tv", K, collar=K, pantsStripe=W, sockStripe=W, shell=K, mask=W, hstripe="single", hstripeCol=W),
    kit("#3F7C9B", W, K, K, "#3F7C9B", "none", W, shell=K, mask=W, hstripe="none", finish="matte"))

for slot, (font, note, home, away, alt) in T.items():
    path = os.path.join(OUT, slot + ".json")
    body = {"slot": slot, "font": font, "home": home, "away": away, "alternate": alt}
    txt = json.dumps(body, indent=2)
    # compact the small objects onto one line each
    import re
    txt = re.sub(r'\{\n\s+("style"[^}]*?)\n\s+\}', lambda m: "{" + re.sub(r"\s*\n\s*", " ", m.group(1)) + "}", txt)
    txt = re.sub(r'\{\n\s+("shell"[^}]*?)\n\s+\}', lambda m: "{" + re.sub(r"\s*\n\s*", " ", m.group(1)) + "}", txt)
    open(path, "w", encoding="utf-8").write(f"{{\n  // The {slot} uniforms (jersey v2 step 4, invented): {note}.\n  // Format: data/uniforms/README.md.\n" + txt[2:] + "\n")
print(len(T), "teams")
