"""The jersey review set (jersey v2): the same stills and frame times before and after a change.

    py unreal/Football/Scripts/jersey_set.py <out dir> [--shots] [--lineup] [--stats] [--only NAME,...] [--passes 2] [-- extra game args]

--shots: game stills at 1600x900 (<out>/<name>.png), mostly the close camera on the ball. --lineup: the uniform lineup
(Scripts/shot_uniforms.py: two teams, every body, front / back / side / close / heads / the lineman; <out>/uniforms_*.png).
--stats: frame times at 1920x1080 (VSync off, 25 s after a 5 s settle, `-FootballFrameStats`), each run --passes times,
written to <out>/frame-times.txt. No flag: all three.
This checkout's game (the project next to this script). One game at a time: waits while another UnrealEditor or a
compile is busy (frame times: a test run or tuner too), and kills only the game it started. --no-wait: stills and the
lineup go ahead while another session's game runs (frame times always wait).
"""
import os, subprocess, sys, time

UE = r"D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"
HERE = os.path.dirname(os.path.abspath(__file__))
PROJ = os.path.normpath(os.path.join(HERE, "..", "Football.uproject"))
REPO = os.path.normpath(os.path.join(HERE, "..", "..", ".."))
NY = ["-FootballHome=NY", "-FootballAway=BOS"]
BOS = ["-FootballHome=BOS", "-FootballAway=NY"]
CHI = ["-FootballHome=CHI", "-FootballAway=NY"]
ATL = ["-FootballHome=ATL", "-FootballAway=NO"]
CLOSE = ["-FootballCloseCam"]

# name, seconds into the game, game args
SHOTS = [
    ("close_NY_day_a", 30, NY + CLOSE),
    ("close_NY_day_b", 45, NY + CLOSE),
    ("close_ATL_day", 38, ATL + CLOSE),
    ("close_BOS_night", 30, BOS + CLOSE + ["-FootballLight=night"]),
    ("game_NY_day", 30, NY),
    ("kick_NY_day", 6, NY),
    ("side_NY_day", 6, NY + ["-FootballCrowdCam=side"]),
    ("rain_NY_day", 60, NY + CLOSE + ["-FootballWeather=rain"]),
    ("snow_CHI_day", 60, CHI + CLOSE + ["-FootballWeather=snow"]),
    ("late_NY_day", 150, NY + CLOSE + ["-FootballSpeed=8"]),
    # the pass drill's close camera (low, 16 ft off the ball): the closest live look at the uniforms
    ("drill_a", 4, ["-FootballMode=pass", "-FootballEleven"] + CLOSE),
    ("drill_b", 7, ["-FootballMode=pass", "-FootballEleven"] + CLOSE),
    ("drill_c", 12, ["-FootballMode=pass", "-FootballEleven"] + CLOSE),
]
STATS = [
    ("NY_day", NY),
    ("NY_day_close", NY + CLOSE),
    ("BOS_night", BOS + ["-FootballLight=night"]),
]
BUSY_GAME = ("UnrealEditor.exe", "UnrealEditor-Cmd.exe", "cl.exe", "link.exe", "ShaderCompileWorker")
BUSY = BUSY_GAME + ("tune.exe", "footballsim_tests", "footballmgmt_tests", "proto_cli")


def wait_quiet(busy=BUSY):
    t0 = time.time()
    while time.time() - t0 < 1800:
        r = subprocess.run(["tasklist", "/NH"], capture_output=True, text=True).stdout
        if not any(n in r for n in busy):
            return
        time.sleep(5)


def run(cmd, log, done, limit=300):
    if log and os.path.exists(log):
        os.remove(log)
    p = subprocess.Popen(cmd)
    t0 = time.time()
    result = None
    while time.time() - t0 < limit and p.poll() is None and result is None:
        time.sleep(2)
        result = done()
    if p.poll() is None:
        p.kill()
        p.wait()
    return result if result is not None else done()


def game(args, log, done, limit=300):
    if not any(x.startswith("-FootballWeather=") for x in args):
        args = args + ["-FootballWeather=clear"]
    return run([UE, PROJ, "-game", "-windowed", "-nosound", "-unattended", f"-ABSLOG={log}", "-FootballWatch",
                "-FootballSeed=1"] + args, log, done, limit)


def main():
    a = sys.argv[1:]
    extra = a[a.index("--") + 1:] if "--" in a else []
    a = a[:a.index("--")] if "--" in a else a
    out = os.path.abspath(a[0])
    os.makedirs(out, exist_ok=True)
    only = set(a[a.index("--only") + 1].split(",")) if "--only" in a else None
    passes = int(a[a.index("--passes") + 1]) if "--passes" in a else 2
    shots, lineup, stats = "--shots" in a, "--lineup" in a, "--stats" in a
    if not (shots or lineup or stats):
        shots = lineup = stats = True
    if shots:
        for name, at, args in SHOTS:
            if only and name not in only:
                continue
            if "--no-wait" not in a:
                wait_quiet(BUSY_GAME)
            png = os.path.join(out, name + ".png")
            if os.path.exists(png):
                os.remove(png)
            ok = game(["-ResX=1600", "-ResY=900", f"-FootballShot={png}", f"-FootballShotTime={at}"] + args + extra,
                      os.path.join(out, name + ".log"),
                      lambda: os.path.exists(png) and os.path.getsize(png) > 0 and time.time() - os.path.getmtime(png) > 1 or None)
            print(name, "shot" if ok else "NO SHOT", flush=True)
    if lineup:
        if "--no-wait" not in a:
            wait_quiet(BUSY_GAME)
        env = dict(os.environ, UNIFORM_REPO=REPO.replace("\\", "/"), UNIFORM_OUT=out.replace("\\", "/"),
                   UNIFORM_HOME=os.environ.get("UNIFORM_HOME", "NY"), UNIFORM_AWAY=os.environ.get("UNIFORM_AWAY", "BOS"))
        script = os.path.join(HERE, "shot_uniforms.py").replace("\\", "/")
        names = ["front", "back", "side", "close", "heads", "ol", "masks", "detail", "detail_back", "poses", "wear"]
        pngs = [os.path.join(out, f"uniforms_{n}.png") for n in names]
        cmd = [UE, PROJ, f"-ExecCmds=py {script}", "-windowed", "-ResX=1280", "-ResY=720", "-unattended", "-nosound",
               "-ini:EditorSettings:[/Script/UnrealEd.EditorPerformanceSettings]:bThrottleCPUWhenNotForeground=False"]
        p = subprocess.Popen(cmd + extra, env=env)
        t0 = time.time()
        while time.time() - t0 < 900 and p.poll() is None:
            time.sleep(3)
        if p.poll() is None:
            p.kill()
            p.wait()
        print("lineup:", sum(os.path.exists(x) for x in pngs), "of", len(pngs), "shots", flush=True)
    if stats:
        lines = []
        for k in range(passes):
            for name, args in STATS:
                if only and name not in only:
                    continue
                wait_quiet()
                log = os.path.join(out, f"stats_{name}_{k + 1}.log")

                def read():
                    if not os.path.exists(log):
                        return None
                    for l in open(log, encoding="utf-8", errors="ignore"):
                        if "Football frame stats: " in l:
                            return l.strip().split("Football frame stats: ", 1)[1]
                    return None

                line = game(["-ResX=1920", "-ResY=1080", "-ExecCmds=r.VSync 0, t.MaxFPS 0", "-FootballFrameStats=25"] + args + extra, log, read)
                lines.append(f"{name:15s} pass {k + 1}: {line or 'NO RESULT'}")
                print(lines[-1], flush=True)
        with open(os.path.join(out, "frame-times.txt"), "w") as f:
            f.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
