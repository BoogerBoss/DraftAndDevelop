"""Film a short stretch of the game for review: frames, the animation log, and a contact sheet.

    py unreal/Football/Scripts/film.py OUT_DIR [--frames 150] [--res 960x540] [--sheet 8] [--timeout 300] -- <game args>

Runs the game (-game, a fixed 30 fps step: frame k is k/30 s of play, the same every run), saves frame_0000.png...,
then quits as soon as the last frame is written. The log goes to OUT_DIR/film.log and the animation actions it played
("Football action: ...", by frame) are printed. --sheet N lays N evenly spaced frames out as OUT_DIR/sheet.png
(Blender, headless); --sheet 0 skips it; the clip itself is OUT_DIR/film.gif (real speed; --slow 2 = half speed); --around TEXT spans it from 0.5 s before to 1.5 s after the first action
whose text holds TEXT (Move_Catch, Move_DiveTackle, Move_Hurdle...).

The quick way to a moment is a drill mode, not a full game: the event comes up seconds after the snap.
  a catch:        -FootballMode=pass -FootballEleven -FootballWatch -FootballCloseCam -FootballPlay=0 -FootballThrowTo=0 -FootballThrowAt=2.4
  tackles/dives:  -FootballMode=tackle -FootballWatch           (its camera is already close; -FootballTacklersLow: everyone goes low)
  a full game:    -FootballWatch -FootballCloseCam   (slow to reach a given play: prefer a drill)
  one moment of a game: --fps 60 --frames 150 -- -FootballWatch -FootballCloseCam -FootballGifAround=<engine frame>
                  (the frame from an earlier --fps 60 film's action list; the game runs flat out to it, then films 2.5 s)

It refuses to start while another UnrealEditor is running (two at once share the GPU and memory), and kills only its own.
"""
import argparse, os, re, shutil, subprocess, sys, time

UE = next((p for p in (r"D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe", r"E:\Unreal Engine\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe")
           if os.path.exists(p)), r"D:\UE_5.8\Engine\Binaries\Win64\UnrealEditor.exe")  # the engine moved to D: (2026-12-09)
PROJECT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "Football.uproject"))
BLENDER = r"E:\Blender\blender.exe"
DEBUGVIEW = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "..", "build", "all", "tools", "debugview", "Release", "debugview.exe"))

SHEET = r'''
import bpy, sys, numpy as np
a = sys.argv[sys.argv.index("--") + 1:]
out, cols, files = a[0], int(a[1]), a[2:]
tiles = []
for f in files:
    im = bpy.data.images.load(f); W, H = im.size
    if W > 640: im.scale(640, int(H * 640 / W)); W, H = im.size
    tiles.append(np.array(im.pixels[:], dtype=np.float32).reshape(H, W, 4))
while len(tiles) % cols: tiles.append(np.ones_like(tiles[0]))
rows = [np.concatenate(tiles[i:i + cols], axis=1) for i in range(0, len(tiles), cols)]
g = np.concatenate(rows[::-1], axis=0)
o = bpy.data.images.new("sheet", g.shape[1], g.shape[0], alpha=True); o.pixels = g.ravel()
o.filepath_raw = out; o.file_format = "PNG"; o.save()
'''


def unreal_running():
    r = subprocess.run(["tasklist", "/FI", "IMAGENAME eq UnrealEditor.exe", "/NH"], capture_output=True, text=True)
    return "UnrealEditor.exe" in r.stdout


def main():
    argv = sys.argv[1:]
    extra = argv[argv.index("--") + 1:] if "--" in argv else []
    own = argv[:argv.index("--")] if "--" in argv else argv
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--frames", type=int, default=150)
    ap.add_argument("--res", default="960x540")
    ap.add_argument("--sheet", type=int, default=8)
    ap.add_argument("--timeout", type=int, default=300)
    ap.add_argument("--fps", type=int, default=30, help="the fixed step (60 to land on frames found in a -UseFixedTimeStep -FPS=60 log)")
    ap.add_argument("--slow", type=float, default=1.0, help="the GIF's slow motion (2 = half speed)")
    ap.add_argument("--remake", action="store_true", help="don't run the game: remake the list, sheet and GIF from OUT_DIR's frames")
    ap.add_argument("--around", default="", help="centre the sheet on the first action whose text holds this (e.g. Move_Catch)")
    a = ap.parse_args(own)

    if a.remake: return report(a, os.path.abspath(a.out))
    if unreal_running():
        sys.exit("film: another UnrealEditor is running - wait for it (or close it) first")
    out = os.path.abspath(a.out)
    os.makedirs(out, exist_ok=True)
    for f in os.listdir(out):
        if re.fullmatch(r"frame_\d+\.png|sheet\.png|film\.log|film\.gif", f): os.remove(os.path.join(out, f))
    rx, ry = a.res.split("x")
    log = os.path.join(out, "film.log")
    cmd = [UE, PROJECT, "-game", "-windowed", f"-ResX={rx}", f"-ResY={ry}", "-benchmark", f"-fps={a.fps}", "-nosound", "-unattended",
           "-LogCmds=LogTemp Verbose", f"-ABSLOG={log}", "-ExecCmds=r.MotionBlurQuality 0", f"-FootballGifDir={out}", f"-FootballGifFrames={a.frames}"] + extra
    t0 = time.time()
    p = subprocess.Popen(cmd)
    last = None
    while p.poll() is None and time.time() - t0 < a.timeout:
        frames = sorted(f for f in os.listdir(out) if f.startswith("frame_"))
        if len(frames) >= a.frames:
            last = os.path.join(out, frames[-1])
            time.sleep(1.5)   # let the last PNG finish writing
            break
        time.sleep(1)
    if p.poll() is None:
        p.kill()
        p.wait()
    frames = sorted(f for f in os.listdir(out) if f.startswith("frame_"))
    print(f"film: {len(frames)} frames in {time.time() - t0:.0f} s -> {out}" + ("" if last or p.returncode == 0 else " (timed out)"))
    report(a, out)


def report(a, out):
    frames = sorted(f for f in os.listdir(out) if re.fullmatch(r"frame_\d+\.png", f))
    log = os.path.join(out, "film.log")

    acts, gif, first = [], {}, None
    if os.path.exists(log):
        for line in open(log, encoding="utf-8", errors="ignore"):
            m = re.search(r"Football action: frame (\d+) (.*)", line)
            if m: acts.append((int(m.group(1)), m.group(2).strip()))
            m = re.search(r"Football gif frame (\d+) at (\d+)", line)
            if m: gif[int(m.group(2))] = int(m.group(1))
        # Which saved frame each action starts on (the capture logs its engine frame).
        first = min(gif) if gif else None
        # Only what was filmed when the capture skipped ahead (-FootballGifAround), else everything.
        shown = [(f, s) for f, s in acts if f in gif] if gif and max(gif) - min(gif) + 1 > len(gif) else acts
        print(f"film: {len(acts)} actions logged, {len(shown)} listed (engine frame -> saved frame number)")
        for f, s in shown[:80]:
            k = gif.get(f, f - first if first is not None else None)
            print(f"    {f:7d} -> {k if k is not None and 0 <= k < len(frames) else '-':>5}  {s}")

    centre = None
    if a.around and os.path.exists(log):
        for f, txt in acts:
            k = gif.get(f, f - first if first is not None else -1)
            if a.around in txt and 0 <= k < len(frames): centre = k; break
        print("film: around", a.around, "->", f"frame_{centre:04d}" if centre is not None else "not found")
    if a.sheet > 0 and frames:
        n = min(a.sheet, len(frames))
        lo, hi = (0, len(frames) - 1) if centre is None else (max(0, centre - 15), min(len(frames) - 1, centre + 45))
        pick = [frames[lo + round(i * (hi - lo) / max(1, n - 1))] for i in range(n)]
        script = os.path.join(out, "_sheet.py")
        open(script, "w").write(SHEET)
        sheet = os.path.join(out, "sheet.png")
        subprocess.run([BLENDER, "-b", "--factory-startup", "-P", script, "--", sheet, "4"] + [os.path.join(out, f) for f in pick],
                       capture_output=True, timeout=180)
        os.remove(script)
        print("film: sheet", sheet if os.path.exists(sheet) else "FAILED", "frames", ", ".join(f[6:-4] for f in pick))

    # The clip itself: an animated GIF (the debug view's --png2gif), from 1 s before the moment to 2 s after, or all of it.
    if frames and os.path.exists(DEBUGVIEW):
        lo, hi = (0, len(frames) - 1) if centre is None else (max(0, centre - a.fps), min(len(frames) - 1, centre + 2 * a.fps))
        step = max(1, a.fps // 30)                       # 60 fps films: every other frame
        tmp = os.path.join(out, "_gif")
        shutil.rmtree(tmp, ignore_errors=True); os.makedirs(tmp)
        for i, k in enumerate(range(lo, hi + 1, step)): shutil.copy(os.path.join(out, frames[k]), os.path.join(tmp, f"frame_{i:04d}.png"))
        clip = os.path.join(out, "film.gif")
        centis = max(2, round(100 * step / a.fps * a.slow))
        subprocess.run([DEBUGVIEW, "--png2gif", tmp, clip, str(centis), "0.6"], capture_output=True, timeout=300)
        shutil.rmtree(tmp, ignore_errors=True)
        print("film: clip", clip if os.path.exists(clip) else "FAILED", f"(frames {lo}-{hi}, {'real speed' if a.slow == 1 else f'{a.slow}x slower'})")


if __name__ == "__main__":
    main()
