# The game's sounds (3D roadmap step 5)

`cues.json` is the sound table. The game reads it when a map starts (the editor reads the repo's `data/`, a packaged
game its staged `FootballData/`). Each row is one **cue**: a name the game asks for ("Whistle", "Pads"...) and how to play it.

| Field | Meaning |
|---|---|
| `cue` | The name the game plays. Don't rename these: the C++ asks for them by name. |
| `asset` | The Unreal sound to play, as an object path (`/Game/Folder/Name.Name`). Point it at a real sound and the game plays it next time it starts; no build needed. |
| `volume` | 0 to 2 (1 = as recorded). |
| `pitch` | Spread: each play picks a pitch in 1 ± this, so twenty tackles don't sound like one. |
| `range` | How far it carries, in yards. 0 = not placed on the field: heard the same everywhere (whistle, crowd, menus). |
| `bus` | Which Settings slider it follows: `effects`, `crowd`, `music` or `ui`. |
| `loop` | true for beds (the crowd, the menu music). |
| `when` | When the game plays it (notes for you; the game ignores it). |

Every cue the game plays is written to the log as `Sound cue: <name>` (with where on the field, in centimetres, for
placed ones), so a run's log tells you what was heard and when. A cue whose asset is missing logs
`Sound cue <name>: no asset at <path>` once and stays silent.

## Placeholders

The `PH_*` sounds in `Content/Audio/Placeholder` are made by `tools/sound/make_placeholders.py` (synthesised: a
whistle tone, noise bursts for pads, a filtered-noise crowd). They are there so every cue makes a noise. They are
not meant to sound good. Rebuild them with:

```
py tools/sound/make_placeholders.py
"E:\Unreal Engine\UE_5.8\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" "E:\football\unreal\Football\Football.uproject" -run=pythonscript -script="E:\football\unreal\Football\Scripts\import_sounds.py"
```

## Fab shopping list

Search Fab (fab.com, filter **Audio**) for these. You want: one-shots (not music beds) for the effects, WAV at
44.1 or 48 kHz, and a licence that covers a game (Fab's Standard licence does). One good sports or impacts pack
probably covers most of the effects rows. A separate stadium crowd pack covers the crowd.

| Cue | Search for | What to pick |
|---|---|---|
| Whistle | "referee whistle" | One short blast. A second, double or longer blast for WhistleFlag. |
| WhistleFlag | "referee whistle double" | A double blast. |
| Cadence | "quarterback cadence", "football hike call" | "Set... hut!" in a voice. |
| Snap | "football snap", "ball slap leather" | A short leather slap. |
| Pads | "football tackle impact", "body impact pads" | Medium thuds with plastic and pad rattle. |
| PadsBig | "big hit", "helmet collision" | A heavier crack. |
| Catch | "football catch", "ball catch leather" | A soft leather pop. |
| Kick | "football kick", "punt kick" | A boot on a ball. |
| Crowd | "stadium crowd ambience loop" | A long loop (30 s or more) of a big crowd murmuring. |
| Crowd_Roar | "stadium crowd cheer", "touchdown roar" | A big crowd roar of 3 to 6 seconds. |
| UI_Move / UI_Confirm / UI_Back | "UI click", "menu select" | Three short, quiet clicks from one UI pack so they match. |
| Music_Menu | "sports anthem", "stadium rock loop" | A loopable track for the main menu. |

## Putting a real sound in (manual: needs you in the editor)

1. Open the project in the editor (`Football.uproject`).
2. **Window > Fab** opens the Fab panel (sign in with your Epic account if it asks).
3. Find the pack, then **Add to Project**. It lands under `Content/` in a folder named after the pack.
4. In the **Content Browser**, open that folder, right-click the sound you want and choose **Copy Reference**.
5. Open `data/sounds/cues.json` in a text editor. Find the cue's row and paste over its `asset` value. Keep only the
   path between the quotes, for example
   `"/Game/StadiumSounds/Whistle/SW_Whistle_01.SW_Whistle_01"`.
6. Save. The next game you start plays it.
7. For a loop (Crowd, Music_Menu): double-click the sound in the Content Browser and tick **Looping**, then **Save**.

One sound a cue for now; the `pitch` spread keeps repeats from sounding identical. (Several takes a cue, picked at
random, is a small change if you want it.)

If you'd rather have WAV files than a Fab pack: put them in `art/sounds/fab/` and tell me. I'll extend
`import_sounds.py` to import that folder too.
