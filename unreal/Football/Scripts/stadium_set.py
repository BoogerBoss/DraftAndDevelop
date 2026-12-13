"""The stadium review set (stadium v2): the same stills and frame times before and after a change.

    py unreal/Football/Scripts/stadium_set.py <out dir> [--shots] [--stats] [--only NAME,...] [--passes 2] [-- extra game args]

--shots: the stills below at 1600x900 (<out>/<name>.png). --stats: frame times at 1920x1080 (VSync off, 25 s after a 5 s settle,
`-FootballFrameStats`), each run --passes times, written to <out>/frame-times.txt. Neither flag: both.
One game at a time: waits while another UnrealEditor or a compile is busy (frame times: a test run or tuner too), and kills only the game it started.
--no-wait: stills go ahead while other games run (another session's; frame times always wait).
"""
import os, subprocess, sys, time

UE = r"D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe"
PROJ = r"D:\football\unreal\Football\Football.uproject"
BOS = ["-FootballHome=BOS", "-FootballAway=NY"]
NY = ["-FootballHome=NY", "-FootballAway=BOS"]
CHI = ["-FootballHome=CHI", "-FootballAway=NY"]

# name, seconds into the game, game args
SHOTS = [
    ("kick_NY_day", 6, NY),
    ("kick_BOS_night", 6, BOS + ["-FootballLight=night"]),
    ("kick_DET_dome", 6, ["-FootballHome=DET", "-FootballAway=CHI"]),
    ("play_ATL_day", 30, ["-FootballHome=ATL", "-FootballAway=NO"]),
    ("wide_NY_day", 6, NY + ["-FootballStadiumCam"]),
    ("wide_BOS_night", 6, BOS + ["-FootballLight=night", "-FootballStadiumCam"]),
    ("side_NY_day", 6, NY + ["-FootballCrowdCam=side"]),
    ("away_thin_day", 6, NY + ["-FootballCrowdCam=away", "-FootballCrowdFill=0.45"]),
    ("press_NY_day", 6, NY + ["-FootballCrowdCam=press"]),
    ("sky_BOS_day", 6, BOS + ["-FootballCrowdCam=sky"]),
    ("sky_BOS_night", 6, BOS + ["-FootballLight=night", "-FootballCrowdCam=sky"]),
    ("sky_NY_dusk", 6, NY + ["-FootballLight=dusk", "-FootballCrowdCam=sky"]),
    ("skyend_CHI_night", 6, CHI + ["-FootballLight=night", "-FootballCrowdCam=skyend"]),
    # (added in v2 step 2: not in the before set, the camera came with it)
    ("out_NY_day", 6, NY + ["-FootballCrowdCam=outside"]),
    ("out_BOS_night", 6, BOS + ["-FootballLight=night", "-FootballCrowdCam=outside"]),
    # (added in v2 step 5: the weather and the sunset game; every other shot is held to clear weather)
    ("rain_NY_day", 60, NY + ["-FootballWeather=rain"]),
    ("rain_BOS_night", 8, BOS + ["-FootballWeather=rain", "-FootballLight=night", "-FootballStadiumCam"]),
    ("snow_CHI_day", 25, CHI + ["-FootballWeather=snow"]),
    ("names_CHI", 25, CHI + ["-FootballCrowdCam=endzone"]),
    ("ring_NY", 25, ["-FootballHome=NY", "-FootballAway=BOS", "-FootballCrowdCam=ring"]),
    ("fog_BOS_dusk", 8, BOS + ["-FootballWeather=fog", "-FootballLight=dusk", "-FootballStadiumCam"]),
    ("sunset_NY_q1", 8, NY + ["-FootballLight=sunset", "-FootballSunsetAt=0.05", "-FootballStadiumCam"]),
    ("sunset_NY_q2", 8, NY + ["-FootballLight=sunset", "-FootballSunsetAt=0.3", "-FootballStadiumCam"]),
]
STATS = [
    ("plain_day", []),
    ("NY_day", NY),
    ("BOS_night", BOS + ["-FootballLight=night"]),
    ("BOS_night_wide", BOS + ["-FootballLight=night", "-FootballStadiumCam"]),
]
BUSY_GAME = ("UnrealEditor.exe", "cl.exe", "link.exe", "ShaderCompileWorker")  # stills wait for these
BUSY = BUSY_GAME + ("tune.exe", "footballsim_tests", "footballmgmt_tests", "proto_cli")  # frame times for these too


def wait_quiet(busy=BUSY):
    t0 = time.time()
    while time.time() - t0 < 1800:
        r = subprocess.run(["tasklist", "/NH"], capture_output=True, text=True).stdout
        if not any(n in r for n in busy):
            return
        time.sleep(5)


def run(args, log, done, limit=240):
    if os.path.exists(log):
        os.remove(log)
    if not any(x.startswith("-FootballWeather=") for x in args):
        args = args + ["-FootballWeather=clear"]  # (v2 step 5: weather rolls per game; the set compares like with like)
    p = subprocess.Popen([UE, PROJ, "-game", "-windowed", "-nosound", "-unattended", f"-ABSLOG={log}", "-FootballWatch", "-FootballSeed=1"] + args)
    t0 = time.time()
    result = None
    while time.time() - t0 < limit and p.poll() is None and result is None:
        time.sleep(2)
        result = done()
    if p.poll() is None:
        p.kill()
        p.wait()
    return result if result is not None else done()  # (it may have finished just as the game quit)


def main():
    a = sys.argv[1:]
    extra = a[a.index("--") + 1:] if "--" in a else []
    a = a[:a.index("--")] if "--" in a else a
    out = os.path.abspath(a[0])
    os.makedirs(out, exist_ok=True)
    only = set(a[a.index("--only") + 1].split(",")) if "--only" in a else None
    passes = int(a[a.index("--passes") + 1]) if "--passes" in a else 2
    shots, stats = "--shots" in a, "--stats" in a
    if not shots and not stats:
        shots = stats = True
    if shots:
        for name, at, args in SHOTS:
            if only and name not in only:
                continue
            if "--no-wait" not in a:  # (--no-wait: another session's games may run alongside; fine for stills, not frame times)
                wait_quiet(BUSY_GAME)
            png = os.path.join(out, name + ".png")
            if os.path.exists(png):
                os.remove(png)
            ok = run(["-ResX=1600", "-ResY=900", f"-FootballShot={png}", f"-FootballShotTime={at}"] + args + extra,
                     os.path.join(out, name + ".log"),
                     lambda: os.path.exists(png) and os.path.getsize(png) > 0 and time.time() - os.path.getmtime(png) > 1 or None)
            print(name, "shot" if ok else "NO SHOT", flush=True)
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

                line = run(["-ResX=1920", "-ResY=1080", "-ExecCmds=r.VSync 0, t.MaxFPS 0", "-FootballFrameStats=25"] + args + extra, log, read)
                lines.append(f"{name:15s} pass {k + 1}: {line or 'NO RESULT'}")
                print(lines[-1], flush=True)
        with open(os.path.join(out, "frame-times.txt"), "w") as f:
            f.write("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
