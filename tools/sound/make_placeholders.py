"""Placeholder sounds for the 3D game (roadmap step 5): simple synthesised stand-ins, so the game isn't silent until
Rob's real sounds (Fab) drop in. Each is named PH_<cue>.wav; Scripts/import_sounds.py imports them as
/Game/Audio/Placeholder/PH_*. Deterministic (seeded); pure Python (no numpy).

  py tools/sound/make_placeholders.py [out_dir]     (default art/sounds/placeholder)
"""
import math
import os
import random
import struct
import sys
import wave

RATE = 22050
rng = random.Random(2026)


def write(path, samples, rate=RATE):
    peak = max(1e-6, max(abs(s) for s in samples))
    scale = 0.89 / peak
    with wave.open(path, "wb") as w:
        w.setnchannels(1)
        w.setsampwidth(2)
        w.setframerate(rate)
        w.writeframes(b"".join(struct.pack("<h", int(max(-1, min(1, s * scale)) * 32767)) for s in samples))


def env(i, n, attack=0.005, release=0.05):
    t = i / RATE
    total = n / RATE
    a = min(1.0, t / attack) if attack > 0 else 1.0
    r = min(1.0, (total - t) / release) if release > 0 else 1.0
    return max(0.0, min(a, r))


def lowpass(x, k):
    y, out = 0.0, []
    for s in x:
        y += k * (s - y)
        out.append(y)
    return out


def noise(n):
    return [rng.uniform(-1, 1) for _ in range(n)]


def whistle(dur=0.9, f=3150.0):
    # A referee's pea whistle: a high tone with a fast warble (the pea) and a little breath.
    n = int(dur * RATE)
    out, ph = [], 0.0
    br = lowpass(noise(n), 0.3)
    for i in range(n):
        t = i / RATE
        warble = 1 + 0.035 * math.sin(2 * math.pi * 28 * t)
        ph += 2 * math.pi * f * warble / RATE
        s = 0.8 * math.sin(ph) + 0.25 * math.sin(2 * ph) + 0.12 * br[i]
        out.append(s * env(i, n, 0.02, 0.12))
    return out


def thud(dur=0.25, f0=95.0, crack=0.4, heavy=False):
    # Pads: a low body thump with a plastic crack on top (louder and lower for a big hit).
    n = int(dur * RATE)
    nz = noise(n)
    hi = [nz[i] - (nz[i - 1] if i else 0) for i in range(n)]
    out, ph = [], 0.0
    for i in range(n):
        t = i / RATE
        f = f0 * (1 + 1.5 * math.exp(-t * 40))
        ph += 2 * math.pi * f / RATE
        body = math.sin(ph) * math.exp(-t * (14 if heavy else 22))
        click = hi[i] * math.exp(-t * (70 if heavy else 110)) * crack
        out.append(body + click + 0.25 * nz[i] * math.exp(-t * 30))
    return out


def catch(dur=0.14):
    # The ball into hands: a short slap.
    n = int(dur * RATE)
    nz = lowpass(noise(n), 0.5)
    return [nz[i] * math.exp(-i / RATE * 45) + 0.4 * math.sin(2 * math.pi * 210 * i / RATE) * math.exp(-i / RATE * 60) for i in range(n)]


def kick(dur=0.3):
    # Foot on the ball: a hollow boom.
    n = int(dur * RATE)
    nz = noise(n)
    out, ph = [], 0.0
    for i in range(n):
        t = i / RATE
        ph += 2 * math.pi * (160 * (1 + 2 * math.exp(-t * 60))) / RATE
        out.append(math.sin(ph) * math.exp(-t * 18) + 0.5 * nz[i] * math.exp(-t * 90))
    return out


def snap(dur=0.12):
    n = int(dur * RATE)
    nz = lowpass(noise(n), 0.6)
    return [nz[i] * math.exp(-i / RATE * 50) for i in range(n)]


def voice(word_dur, f0, formants, gap_noise=0.0):
    # A crude voiced syllable ("hut", "set"): a buzzing pitch through two formant resonators, noise at the start.
    n = int(word_dur * RATE)
    out = []
    ph = 0.0
    # two-pole resonators per formant
    states = [[0.0, 0.0] for _ in formants]
    for i in range(n):
        t = i / RATE
        ph += 2 * math.pi * f0 * (1 - 0.15 * t / word_dur) / RATE
        src = (ph / math.pi % 2) - 1  # a saw
        src += gap_noise * rng.uniform(-1, 1) * math.exp(-t * 40)
        y = 0.0
        for k, (fc, bw) in enumerate(formants):
            r = math.exp(-math.pi * bw / RATE)
            c = 2 * r * math.cos(2 * math.pi * fc / RATE)
            s1, s2 = states[k]
            v = src + c * s1 - r * r * s2
            states[k] = [v, s1]
            y += v * (1 - r)
        out.append(y * env(i, n, 0.01, 0.05))
    return out


def cadence():
    # "Set ... hut!": two barked syllables with a pause.
    a = voice(0.22, 150, [(600, 120), (1700, 160)], gap_noise=0.8)
    pause = [0.0] * int(0.45 * RATE)
    b = voice(0.18, 175, [(700, 120), (1200, 160)], gap_noise=1.2)
    return a + pause + b


def crowd(dur=6.0, roar=False):
    # A crowd: filtered noise with slow swells and a babble of random voiced bursts; a roar is louder and brighter.
    n = int(dur * RATE)
    base = lowpass(noise(n), 0.25 if roar else 0.12)
    out = []
    for i in range(n):
        t = i / RATE
        swell = 0.75 + 0.25 * math.sin(2 * math.pi * 0.23 * t) * math.sin(2 * math.pi * 0.07 * t + 1)
        out.append(base[i] * swell)
    # babble
    for _ in range(int(dur * (40 if roar else 18))):
        start = rng.randrange(0, n - 4000)
        f = rng.uniform(140, 320)
        ln = rng.randrange(1500, 4000)
        amp = rng.uniform(0.05, 0.15) * (1.6 if roar else 1)
        ph = 0.0
        for j in range(ln):
            ph += 2 * math.pi * f / RATE
            out[start + j] += amp * math.sin(ph) * math.sin(math.pi * j / ln)
    if roar:
        for i in range(n):  # rises fast, holds, fades
            t = i / RATE
            out[i] *= min(1.0, t / 0.35) * min(1.0, (dur - t) / 1.5)
    else:
        # loopable: crossfade the ends
        fade = int(0.5 * RATE)
        for i in range(fade):
            w = i / fade
            out[i] = out[i] * w + out[n - fade + i] * (1 - w)
        out = out[: n - fade]
    return out


def tone(freqs, dur, decay=8.0):
    n = int(dur * RATE)
    return [sum(math.sin(2 * math.pi * f * i / RATE) for f in freqs) / len(freqs) * math.exp(-i / RATE * decay) * env(i, n, 0.004, 0.02) for i in range(n)]


def music(dur=16.0):
    # Menu music: a slow four-chord pad with a pulse - loopable.
    chords = [[220.0, 277.18, 329.63], [174.61, 220.0, 261.63], [261.63, 329.63, 392.0], [196.0, 246.94, 293.66]]
    n = int(dur * RATE)
    per = n // len(chords)
    out = [0.0] * n
    for c, ch in enumerate(chords):
        for i in range(per):
            t = i / RATE
            k = c * per + i
            pad = sum(math.sin(2 * math.pi * f * t) + 0.3 * math.sin(4 * math.pi * f * t) for f in ch) / 6
            pulse = 0.5 + 0.5 * math.sin(2 * math.pi * 2 * t) ** 8
            bass = 0.6 * math.sin(2 * math.pi * ch[0] / 2 * t) * pulse
            fade = min(1.0, i / 2000, (per - i) / 2000)
            out[k] = (0.6 * pad + bass) * fade
    return out


def main():
    out_dir = sys.argv[1] if len(sys.argv) > 1 else os.path.join("art", "sounds", "placeholder")
    os.makedirs(out_dir, exist_ok=True)
    sounds = {
        "PH_Whistle": whistle(),
        "PH_WhistleShort": whistle(0.45, 3300.0),
        "PH_Cadence": cadence(),
        "PH_Snap": snap(),
        "PH_Pads": thud(),
        "PH_PadsBig": thud(0.45, 70.0, 0.7, heavy=True),
        "PH_Catch": catch(),
        "PH_Kick": kick(),
        "PH_CrowdBed": crowd(),
        "PH_CrowdRoar": crowd(4.5, roar=True),
        "PH_UIMove": tone([880.0], 0.06, 40),
        "PH_UIConfirm": tone([660.0, 990.0], 0.16, 18),
        "PH_UIBack": tone([440.0, 330.0], 0.14, 20),
        "PH_MenuMusic": music(),
    }
    for name, s in sounds.items():
        path = os.path.join(out_dir, name + ".wav")
        write(path, s)
        print(f"{path}  {len(s) / RATE:.2f} s")


if __name__ == "__main__":
    main()
